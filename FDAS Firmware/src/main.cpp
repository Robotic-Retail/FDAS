// FDAS controller: 3 conventional zones, 1 supervised sounder line, 24 V supply monitor.
// Board: RR-VMC-DB v4.1 (ATmega328PB), the same board as the LSP firmware.
// Hardware: FDAS Electronics/FDAS Electronics.kicad_sch and FDAS_pinmap_parts_firmware.md.
//
// TEST RIG ONLY. This is not a listed or approved fire alarm panel.
//
// Inputs (all through a 47k/10k divider, so every channel reads 0..24 V as 0..4.2 V):
//   Zone 1..3     HOPPER3/2/1_SIG = PC1 / PC0 / PE3 (ADC1 / ADC0 / ADC7)
//   Sounder B     I/O SIG C3      = PC3 (ADC3)
//   24 V supply   BA_PULSE        = PE2 (ADC6)
// Every reading is used as a ratio to the 24 V reading (permille), so supply drift and the
// 5 V ADC reference cancel out.
//
// Outputs (output shift register, see pinouts.h):
//   Relay 1   zone reset: load on NC, so energizing it cuts zone power
//   Relay 2   sounder Line A (+24 V through F2)
//   Relay 3   sounder Line B to GND
//
// Panel: buttons on the input shift register (COLn_LMT_SW) and LEDs on the motor-matrix row
// outputs, as on the LSP Floor Device. ROW9 sources the 24 V button common. The button and LED
// assignment below is a first draft: change PANEL_* to match the front-panel wiring.
//
// Behaviour:
//   * A zone alarm (debounced) latches. Sounders run while any zone is latched and not silenced.
//   * SILENCE stops the sounders. A new zone going into alarm sounds them again.
//   * RESET cuts zone power for RESET_OFF_MS (releases latched detectors), clears every latch and
//     the silence, and ignores the zones for RESET_LOCKOUT_MS while the detectors power up.
//   * TEST held: lamp test. TEST held for LEARN_HOLD_MS: learn the normal readings (commissioning).
//   * Faults follow the live (debounced) state and clear by themselves.

#include <Arduino.h>
#include <EEPROM.h>
#include <avr/wdt.h>
#include <ShiftRegister74HC595.h>
#include <RoxMux.h>

#include "pinouts.h"

// SETTINGS -----------------------------------------------------------

#define NUM_SHIFT_REGISTERS_OUTPUT  4
#define NUM_SHIFT_REGISTERS_INPUT   2

#define RELAY_ON_LEVEL              HIGH        // Same as the LSP Main Controller
#define RELAY_OFF_LEVEL             LOW
#define BUTTON_ACTIVE_LEVEL         HIGH        // LSP Floor Device: HIGH = pressed

#define NUM_ZONES                   3

// Timing
#define SAMPLE_INTERVAL_MS          50          // ADC scan period
#define ADC_SAMPLES                 16          // Averaged conversions per reading
#define ZONE_ALARM_CONFIRM_MS       1000        // An alarm reading must hold this long
#define ZONE_FAULT_CONFIRM_MS       3000        // An open / short reading must hold this long
#define ZONE_NORMAL_CONFIRM_MS      1000        // Back to normal after this long
#define SOUNDER_FAULT_CONFIRM_MS    3000
#define SUPPLY_FAULT_CONFIRM_MS     3000
#define RESET_OFF_MS                3000        // Zone power cut during a reset
#define RESET_LOCKOUT_MS            8000        // Zones ignored after power returns
#define SOUNDER_SEQ_MS              20          // Gap between Relay 3 and Relay 2 switching
#define SOUNDER_SETTLE_MS           300         // Line B settles before supervision resumes
#define BUTTON_DEBOUNCE_MS          30
#define LEARN_HOLD_MS               5000        // Hold TEST this long to learn the baselines
#define SLOW_BLINK_MS               500
#define FAST_BLINK_MS               125
#define STATUS_PRINT_MS             1000        // Verbose mode print period

// Thresholds, all ratios in permille (reading / 24 V reading x 1000). Nominal values for the
// schematic (680R feed, 4.7k EOL, 47k/10k divider): zone normal ~865, open ~988, call point or
// detector alarm ~350-500, short ~0. Sounder Line B: healthy ~713, open or F2 blown ~924,
// A-B short ~480, B to GND ~0. Confirm on the bench, then learn the real normals.
#define ZONE_NORMAL_DEFAULT         865
#define ZONE_OPEN_DELTA             60          // Above normal + this = open
#define ZONE_ALARM_DELTA            150         // Below normal - this = alarm
#define ZONE_SHORT_MAX              120         // Below this = short
#define ZONE_LEARN_MIN              750         // A learned zone normal must be inside this window
#define ZONE_LEARN_MAX              950

#define SND_NORMAL_DEFAULT          713
#define SND_OPEN_DELTA              100         // Above normal + this = open line or F2 blown
#define SND_SHORT_DELTA             120         // Below normal - this = Line A-B short
#define SND_GROUND_MAX              120         // Below this = Line B to GND (or Relay 3 stuck)
#define SND_LEARN_MIN               620
#define SND_LEARN_MAX               800

// 24 V monitor: volts = adc x 5 V / 1023 x 5.7 (47k/10k). Uses the 5 V rail as reference, so
// only coarse limits are checked.
#define SUPPLY_MV_PER_COUNT         27.86f      // 5000 mV / 1023 x 5.7
#define SUPPLY_MIN_MV               20000
#define SUPPLY_MAX_MV               29000
#define SUPPLY_MISSING_MV           8000        // Below this the ratios mean nothing: skip them

// PANEL (first draft, match it to the front-panel wiring) ------------------------------------

#define PANEL_BUTTON_COMMON_SR_PIN  ROW9_MOTOR_SR_PIN   // 24 V source for the button common

#define PANEL_BTN_SILENCE_SR_PIN    COL1_LMT_SW_SR_PIN
#define PANEL_BTN_RESET_SR_PIN      COL2_LMT_SW_SR_PIN
#define PANEL_BTN_TEST_SR_PIN       COL3_LMT_SW_SR_PIN

#define PANEL_LED_ZONE1_SR_PIN      ROW1_MOTOR_SR_PIN   // Steady = alarm, slow blink = fault
#define PANEL_LED_ZONE2_SR_PIN      ROW2_MOTOR_SR_PIN
#define PANEL_LED_ZONE3_SR_PIN      ROW3_MOTOR_SR_PIN
#define PANEL_LED_FAULT_SR_PIN      ROW4_MOTOR_SR_PIN   // Any fault
#define PANEL_LED_SOUNDER_SR_PIN    ROW5_MOTOR_SR_PIN   // Sounder line fault
#define PANEL_LED_SUPPLY_SR_PIN     ROW6_MOTOR_SR_PIN   // 24 V out of range, or F1 blown
#define PANEL_LED_SILENCED_SR_PIN   ROW7_MOTOR_SR_PIN   // Alarm present, sounders silenced
#define PANEL_LED_POWER_SR_PIN      ROW8_MOTOR_SR_PIN   // On; fast blink = baselines not learned

// HARDWARE ----------------------------------------------------------------

ShiftRegister74HC595<NUM_SHIFT_REGISTERS_OUTPUT> shiftRegOut(SHIFT_REGISTER_OUTPUT_SER_PIN, SHIFT_REGISTER_OUTPUT_SCLK_PIN, SHIFT_REGISTER_OUTPUT_RCLK_PIN);
Rox74HC165<NUM_SHIFT_REGISTERS_INPUT> shiftRegIn;

// ADC channels (ADMUX MUX bits). The pins come from pinouts.h.
#define ADC_CH_ZONE1                1           // PC1 = HOPPER3_SIG_PIN
#define ADC_CH_ZONE2                0           // PC0 = HOPPER2_SIG_PIN
#define ADC_CH_ZONE3                7           // PE3 = HOPPER1_SIG_PIN
#define ADC_CH_SOUNDER              3           // PC3
#define ADC_CH_SUPPLY               6           // PE2 = BILL_ACC_PULSE_SIG_PIN

const uint8_t analogPins[] = {HOPPER3_SIG_PIN, HOPPER2_SIG_PIN, HOPPER1_SIG_PIN, PIN_PC3, BILL_ACC_PULSE_SIG_PIN};
const uint8_t zoneAdcChannel[NUM_ZONES] = {ADC_CH_ZONE1, ADC_CH_ZONE2, ADC_CH_ZONE3};
const uint8_t zoneLedPin[NUM_ZONES] = {PANEL_LED_ZONE1_SR_PIN, PANEL_LED_ZONE2_SR_PIN, PANEL_LED_ZONE3_SR_PIN};

// One averaged reading of an ADC channel (AVcc reference). The first conversion after a channel
// change is thrown away: the 47k divider needs it to charge the sample capacitor.
uint16_t readAdc(uint8_t channel){
    ADMUX = _BV(REFS0) | (channel & 0x0F);
    ADCSRA |= _BV(ADSC);
    while (ADCSRA & _BV(ADSC)) {}
    uint32_t sum = 0;
    for (uint8_t i = 0; i < ADC_SAMPLES; i++) {
        ADCSRA |= _BV(ADSC);
        while (ADCSRA & _BV(ADSC)) {}
        sum += ADC;
    }
    return sum / ADC_SAMPLES;
}

uint16_t toPermille(uint16_t value, uint16_t supply){
    if (supply == 0) return 0;
    uint32_t r = (uint32_t)value * 1000UL / supply;
    return r > 1500 ? 1500 : (uint16_t)r;
}

// DEBOUNCED STATE -----------------------------------------------------------
// A new raw state becomes stable only after it has held for its confirm time.

struct Debounced {
    uint8_t raw;
    uint8_t stable;
    unsigned long sinceMs;
};

// Returns true when the stable state changed.
bool debounce(Debounced &d, uint8_t raw, unsigned long now, unsigned long confirmMs){
    if (raw != d.raw) {
        d.raw = raw;
        d.sinceMs = now;
        return false;
    }
    if (raw != d.stable && now - d.sinceMs >= confirmMs) {
        d.stable = raw;
        return true;
    }
    return false;
}

// LEARNED BASELINES (EEPROM) -----------------------------------------------------------

#define STORE_MAGIC                 0xFD
#define STORE_VERSION               1
#define STORE_ADDR                  0

struct Baselines {
    uint8_t magic;
    uint8_t version;
    uint16_t zoneNormal[NUM_ZONES];
    uint16_t sounderNormal;
    uint8_t checksum;
};

Baselines baselines;
bool baselinesLearned = false;

uint8_t baselineChecksum(const Baselines &b){
    const uint8_t *p = (const uint8_t *)&b;
    uint8_t sum = 0;
    for (uint8_t i = 0; i < offsetof(Baselines, checksum); i++) sum = (sum << 1 | sum >> 7) ^ p[i];
    return sum;
}

void useDefaultBaselines(){
    baselines.magic = STORE_MAGIC;
    baselines.version = STORE_VERSION;
    for (uint8_t i = 0; i < NUM_ZONES; i++) baselines.zoneNormal[i] = ZONE_NORMAL_DEFAULT;
    baselines.sounderNormal = SND_NORMAL_DEFAULT;
    baselinesLearned = false;
}

void loadBaselines(){
    EEPROM.get(STORE_ADDR, baselines);
    if (baselines.magic == STORE_MAGIC && baselines.version == STORE_VERSION && baselines.checksum == baselineChecksum(baselines)) {
        baselinesLearned = true;
    } else {
        useDefaultBaselines();
    }
}

void saveBaselines(){
    baselines.magic = STORE_MAGIC;
    baselines.version = STORE_VERSION;
    baselines.checksum = baselineChecksum(baselines);
    EEPROM.put(STORE_ADDR, baselines);
    baselinesLearned = true;
}

void eraseBaselines(){
    EEPROM.update(STORE_ADDR, 0xFF);
    useDefaultBaselines();
}

// MEASUREMENTS -----------------------------------------------------------

uint16_t zoneAdc[NUM_ZONES];
uint16_t sounderAdc;
uint16_t supplyAdc;
uint16_t zoneRatio[NUM_ZONES];         // permille of the 24 V reading
uint16_t sounderRatio;
unsigned long lastSampleMs = 0;

uint16_t supplyMillivolts(){
    return (uint16_t)(supplyAdc * SUPPLY_MV_PER_COUNT);
}

bool supplyPresent(){
    return supplyMillivolts() >= SUPPLY_MISSING_MV;
}

void sampleInputs(){
    supplyAdc = readAdc(ADC_CH_SUPPLY);
    for (uint8_t i = 0; i < NUM_ZONES; i++) {
        zoneAdc[i] = readAdc(zoneAdcChannel[i]);
        zoneRatio[i] = toPermille(zoneAdc[i], supplyAdc);
    }
    sounderAdc = readAdc(ADC_CH_SOUNDER);
    sounderRatio = toPermille(sounderAdc, supplyAdc);
}

// SUPPLY -----------------------------------------------------------

enum SupplyState : uint8_t { SUPPLY_OK, SUPPLY_LOW, SUPPLY_HIGH };
const char *const supplyNames[] = {"OK", "LOW", "HIGH"};
Debounced supply = {SUPPLY_OK, SUPPLY_OK, 0};

uint8_t classifySupply(){
    uint16_t mv = supplyMillivolts();
    if (mv < SUPPLY_MIN_MV) return SUPPLY_LOW;
    if (mv > SUPPLY_MAX_MV) return SUPPLY_HIGH;
    return SUPPLY_OK;
}

// ZONES -----------------------------------------------------------

enum ZoneState : uint8_t { ZONE_NORMAL, ZONE_ALARM, ZONE_OPEN, ZONE_SHORT };
const char *const zoneNames[] = {"NORMAL", "ALARM", "OPEN", "SHORT"};

Debounced zone[NUM_ZONES];
bool zoneLatched[NUM_ZONES];            // Alarm latched until RESET
bool f1Fault = false;                   // All zones short together: F1 blown or Relay 1 stuck

uint8_t classifyZone(uint8_t i){
    uint16_t r = zoneRatio[i];
    uint16_t normal = baselines.zoneNormal[i];
    if (r < ZONE_SHORT_MAX) return ZONE_SHORT;
    if (r > normal + ZONE_OPEN_DELTA) return ZONE_OPEN;
    if (r + ZONE_ALARM_DELTA < normal) return ZONE_ALARM;
    return ZONE_NORMAL;
}

unsigned long zoneConfirmMs(uint8_t raw){
    if (raw == ZONE_ALARM) return ZONE_ALARM_CONFIRM_MS;
    if (raw == ZONE_NORMAL) return ZONE_NORMAL_CONFIRM_MS;
    return ZONE_FAULT_CONFIRM_MS;
}

// SOUNDER LINE -----------------------------------------------------------

enum SounderLine : uint8_t { SND_LINE_NORMAL, SND_LINE_OPEN, SND_LINE_SHORT, SND_LINE_GROUND };
const char *const sounderLineNames[] = {"NORMAL", "OPEN (or F2 blown)", "SHORT A-B", "B TO GND (or Relay 3 stuck)"};
Debounced sounderLine = {SND_LINE_NORMAL, SND_LINE_NORMAL, 0};

uint8_t classifySounderLine(){
    uint16_t r = sounderRatio;
    uint16_t normal = baselines.sounderNormal;
    if (r < SND_GROUND_MAX) return SND_LINE_GROUND;
    if (r > normal + SND_OPEN_DELTA) return SND_LINE_OPEN;
    if (r + SND_SHORT_DELTA < normal) return SND_LINE_SHORT;
    return SND_LINE_NORMAL;
}

// Sounder relays. Order matters: Relay 3 (Line B to GND) closes first and opens last, so it never
// switches the horn current; Relay 2 does.
enum SounderSeq : uint8_t { SEQ_OFF, SEQ_STARTING, SEQ_ON, SEQ_STOPPING };
SounderSeq sounderSeq = SEQ_OFF;
unsigned long sounderSeqMs = 0;
unsigned long sounderOffMs = 0;         // When both relays were last opened

void setRelay(uint8_t pin, bool on){
    shiftRegOut.set(pin, on ? RELAY_ON_LEVEL : RELAY_OFF_LEVEL);
}

void updateSounderRelays(bool want, unsigned long now){
    switch (sounderSeq) {
        case SEQ_OFF:
            if (want) {
                setRelay(RELAY_3_SIG_PIN, true);
                sounderSeq = SEQ_STARTING;
                sounderSeqMs = now;
            }
            break;
        case SEQ_STARTING:
            if (!want) {
                setRelay(RELAY_3_SIG_PIN, false);
                sounderSeq = SEQ_OFF;
                sounderOffMs = now;
            } else if (now - sounderSeqMs >= SOUNDER_SEQ_MS) {
                setRelay(RELAY_2_SIG_PIN, true);
                sounderSeq = SEQ_ON;
                Serial.println(F("Sounders ON"));
            }
            break;
        case SEQ_ON:
            if (!want) {
                setRelay(RELAY_2_SIG_PIN, false);
                sounderSeq = SEQ_STOPPING;
                sounderSeqMs = now;
            }
            break;
        case SEQ_STOPPING:
            if (now - sounderSeqMs >= SOUNDER_SEQ_MS) {
                setRelay(RELAY_3_SIG_PIN, false);
                sounderSeq = SEQ_OFF;
                sounderOffMs = now;
                Serial.println(F("Sounders OFF"));
            }
            break;
    }
}

// Supervision is valid only with both relays open and the line settled
bool sounderSupervisable(unsigned long now){
    return sounderSeq == SEQ_OFF && now - sounderOffMs >= SOUNDER_SETTLE_MS;
}

// ZONE RESET (Relay 1) -----------------------------------------------------------

enum ResetSeq : uint8_t { RESET_IDLE, RESET_CUT, RESET_LOCKOUT };
ResetSeq resetSeq = RESET_IDLE;
unsigned long resetSeqMs = 0;
bool silenced = false;

void startZoneReset(unsigned long now){
    Serial.println(F("RESET: zone power cut, latches cleared"));
    setRelay(RELAY_1_SIG_PIN, true);    // NC wiring: energized = zones unpowered
    resetSeq = RESET_CUT;
    resetSeqMs = now;
    silenced = false;
    f1Fault = false;
    for (uint8_t i = 0; i < NUM_ZONES; i++) {
        zoneLatched[i] = false;
        zone[i] = {ZONE_NORMAL, ZONE_NORMAL, now};
    }
}

void updateZoneReset(unsigned long now){
    if (resetSeq == RESET_CUT && now - resetSeqMs >= RESET_OFF_MS) {
        setRelay(RELAY_1_SIG_PIN, false);
        resetSeq = RESET_LOCKOUT;
        resetSeqMs = now;
        Serial.println(F("RESET: zone power restored, waiting for the detectors"));
    } else if (resetSeq == RESET_LOCKOUT && now - resetSeqMs >= RESET_LOCKOUT_MS) {
        resetSeq = RESET_IDLE;
        for (uint8_t i = 0; i < NUM_ZONES; i++) zone[i] = {ZONE_NORMAL, ZONE_NORMAL, now};
        Serial.println(F("RESET: done, zones monitored again"));
    }
}

// EVALUATION -----------------------------------------------------------

bool anyAlarm(){
    for (uint8_t i = 0; i < NUM_ZONES; i++) if (zoneLatched[i]) return true;
    return false;
}

void printZone(uint8_t i){
    Serial.print(F("Zone "));
    Serial.print(i + 1);
    Serial.print(F(": "));
}

void evaluate(unsigned long now){
    bool havePower = supplyPresent();

    if (debounce(supply, classifySupply(), now, SUPPLY_FAULT_CONFIRM_MS)) {
        Serial.print(F("24 V supply: "));
        Serial.print(supplyNames[supply.stable]);
        Serial.print(F(" ("));
        Serial.print(supplyMillivolts());
        Serial.println(F(" mV)"));
    }

    // Zones are skipped during a reset and when there is no 24 V to compare against
    if (resetSeq == RESET_IDLE && havePower) {
        for (uint8_t i = 0; i < NUM_ZONES; i++) {
            uint8_t raw = classifyZone(i);
            if (debounce(zone[i], raw, now, zoneConfirmMs(raw))) {
                printZone(i);
                Serial.print(zoneNames[zone[i].stable]);
                Serial.print(F(" (ratio "));
                Serial.print(zoneRatio[i]);
                Serial.println(F(")"));
                if (zone[i].stable == ZONE_ALARM && !zoneLatched[i]) {
                    zoneLatched[i] = true;
                    silenced = false;                   // A new zone in alarm sounds again
                    printZone(i);
                    Serial.println(F("ALARM LATCHED"));
                }
            }
        }

        bool allShort = true;
        for (uint8_t i = 0; i < NUM_ZONES; i++) if (zone[i].stable != ZONE_SHORT) allShort = false;
        bool f1 = allShort && supply.stable == SUPPLY_OK;
        if (f1 != f1Fault) {
            f1Fault = f1;
            Serial.println(f1 ? F("FAULT: all zones short: F1 blown or Relay 1 stuck open")
                              : F("F1 fault cleared"));
        }
    }

    if (havePower && sounderSupervisable(now)) {
        if (debounce(sounderLine, classifySounderLine(), now, SOUNDER_FAULT_CONFIRM_MS)) {
            Serial.print(F("Sounder line: "));
            Serial.print(sounderLineNames[sounderLine.stable]);
            Serial.print(F(" (ratio "));
            Serial.print(sounderRatio);
            Serial.println(F(")"));
        }
    } else {
        sounderLine.raw = sounderLine.stable;   // Restart the confirm time once it is valid again
        sounderLine.sinceMs = now;
    }
}

bool zoneFault(uint8_t i){
    return zone[i].stable == ZONE_OPEN || zone[i].stable == ZONE_SHORT;
}

bool supplyFault(){
    return supply.stable != SUPPLY_OK || !supplyPresent() || f1Fault;
}

bool anyFault(){
    for (uint8_t i = 0; i < NUM_ZONES; i++) if (zoneFault(i)) return true;
    return sounderLine.stable != SND_LINE_NORMAL || supplyFault();
}

// PANEL BUTTONS -----------------------------------------------------------

enum Button : uint8_t { BTN_SILENCE, BTN_RESET, BTN_TEST, NUM_BUTTONS };
const uint8_t buttonPins[NUM_BUTTONS] = {PANEL_BTN_SILENCE_SR_PIN, PANEL_BTN_RESET_SR_PIN, PANEL_BTN_TEST_SR_PIN};
Debounced button[NUM_BUTTONS];
unsigned long testDownMs = 0;
bool learnDoneThisHold = false;

bool learnBaselines();

void silence(){
    if (!anyAlarm()) {
        Serial.println(F("SILENCE: no alarm"));
        return;
    }
    silenced = true;
    Serial.println(F("SILENCE: sounders off until RESET or a new zone alarm"));
}

void updateButtons(unsigned long now){
    shiftRegIn.update();
    for (uint8_t b = 0; b < NUM_BUTTONS; b++) {
        bool down = shiftRegIn.readPin(buttonPins[b]) == (BUTTON_ACTIVE_LEVEL == HIGH);
        if (!debounce(button[b], down, now, BUTTON_DEBOUNCE_MS)) continue;
        if (!button[b].stable) continue;            // Act on presses only
        if (b == BTN_SILENCE) silence();
        else if (b == BTN_RESET) startZoneReset(now);
        else if (b == BTN_TEST) {
            testDownMs = now;
            learnDoneThisHold = false;
        }
    }
    if (button[BTN_TEST].stable && !learnDoneThisHold && now - testDownMs >= LEARN_HOLD_MS) {
        learnDoneThisHold = true;
        learnBaselines();
    }
}

// PANEL LEDS -----------------------------------------------------------

void setLed(uint8_t pin, bool on){
    shiftRegOut.setNoUpdate(pin, on ? HIGH : LOW);
}

void updateLeds(unsigned long now){
    bool slow = (now / SLOW_BLINK_MS) & 1;
    bool fast = (now / FAST_BLINK_MS) & 1;

    if (button[BTN_TEST].stable) {              // Lamp test
        for (uint8_t i = 0; i < NUM_ZONES; i++) setLed(zoneLedPin[i], true);
        setLed(PANEL_LED_FAULT_SR_PIN, true);
        setLed(PANEL_LED_SOUNDER_SR_PIN, true);
        setLed(PANEL_LED_SUPPLY_SR_PIN, true);
        setLed(PANEL_LED_SILENCED_SR_PIN, true);
        setLed(PANEL_LED_POWER_SR_PIN, true);
    } else {
        for (uint8_t i = 0; i < NUM_ZONES; i++) {
            setLed(zoneLedPin[i], zoneLatched[i] || (zoneFault(i) && !f1Fault && slow));
        }
        setLed(PANEL_LED_FAULT_SR_PIN, anyFault());
        setLed(PANEL_LED_SOUNDER_SR_PIN, sounderLine.stable != SND_LINE_NORMAL);
        setLed(PANEL_LED_SUPPLY_SR_PIN, supplyFault());
        setLed(PANEL_LED_SILENCED_SR_PIN, silenced && anyAlarm());
        setLed(PANEL_LED_POWER_SR_PIN, baselinesLearned ? true : fast);
    }
    shiftRegOut.updateRegisters();
}

// LEARN (commissioning) -----------------------------------------------------------
// Stores the current zone and sounder ratios as the normal readings. Every zone must be wired with
// its EOL and no device in alarm, and the sounder line must be idle.

bool learnBaselines(){
    unsigned long now = millis();
    if (anyAlarm() || resetSeq != RESET_IDLE || !sounderSupervisable(now) || !supplyPresent()) {
        Serial.println(F("LEARN refused: clear alarms, wait for the reset to finish, sounders off, 24 V present"));
        return false;
    }
    sampleInputs();
    bool ok = true;
    for (uint8_t i = 0; i < NUM_ZONES; i++) {
        if (zoneRatio[i] < ZONE_LEARN_MIN || zoneRatio[i] > ZONE_LEARN_MAX) {
            printZone(i);
            Serial.print(F("ratio "));
            Serial.print(zoneRatio[i]);
            Serial.println(F(" outside the learn window: check the EOL and wiring"));
            ok = false;
        }
    }
    if (sounderRatio < SND_LEARN_MIN || sounderRatio > SND_LEARN_MAX) {
        Serial.print(F("Sounder line ratio "));
        Serial.print(sounderRatio);
        Serial.println(F(" outside the learn window: check the EOL and wiring"));
        ok = false;
    }
    if (!ok) {
        Serial.println(F("LEARN refused, nothing saved"));
        return false;
    }
    for (uint8_t i = 0; i < NUM_ZONES; i++) baselines.zoneNormal[i] = zoneRatio[i];
    baselines.sounderNormal = sounderRatio;
    saveBaselines();
    Serial.println(F("LEARN: baselines saved"));
    return true;
}

// SERIAL -----------------------------------------------------------

bool verbose = false;
unsigned long lastStatusMs = 0;

void printStatus(){
    Serial.print(F("24V "));
    Serial.print(supplyMillivolts());
    Serial.print(F(" mV (adc "));
    Serial.print(supplyAdc);
    Serial.print(F(") "));
    Serial.print(supplyNames[supply.stable]);
    for (uint8_t i = 0; i < NUM_ZONES; i++) {
        Serial.print(F(" | Z"));
        Serial.print(i + 1);
        Serial.print(F(" adc "));
        Serial.print(zoneAdc[i]);
        Serial.print(F(" r "));
        Serial.print(zoneRatio[i]);
        Serial.print(F("/"));
        Serial.print(baselines.zoneNormal[i]);
        Serial.print(F(" "));
        Serial.print(zoneNames[zone[i].stable]);
        if (zoneLatched[i]) Serial.print(F(" LATCHED"));
    }
    Serial.print(F(" | SND adc "));
    Serial.print(sounderAdc);
    Serial.print(F(" r "));
    Serial.print(sounderRatio);
    Serial.print(F("/"));
    Serial.print(baselines.sounderNormal);
    Serial.print(F(" "));
    Serial.print(sounderLineNames[sounderLine.stable]);
    if (sounderSeq != SEQ_OFF) Serial.print(F(" (sounders on)"));
    if (silenced) Serial.print(F(" | SILENCED"));
    if (resetSeq != RESET_IDLE) Serial.print(F(" | RESETTING"));
    if (f1Fault) Serial.print(F(" | F1 FAULT"));
    if (!baselinesLearned) Serial.print(F(" | DEFAULT BASELINES"));
    Serial.println();
}

void printHelp(){
    Serial.println(F("Commands: ? help, s status, v verbose on/off, q silence, r reset,"));
    Serial.println(F("          l learn baselines, e erase baselines (use defaults)"));
}

void handleSerial(unsigned long now){
    while (Serial.available()) {
        char c = Serial.read();
        switch (c) {
            case '?': printHelp(); break;
            case 's': case 'S': printStatus(); break;
            case 'v': case 'V':
                verbose = !verbose;
                Serial.println(verbose ? F("Verbose ON") : F("Verbose OFF"));
                break;
            case 'q': case 'Q': silence(); break;
            case 'r': case 'R': startZoneReset(now); break;
            case 'l': case 'L': learnBaselines(); break;
            case 'e': case 'E':
                eraseBaselines();
                Serial.println(F("Baselines erased, defaults in use"));
                break;
            default: break;
        }
    }
}

// SETUP / LOOP -----------------------------------------------------------

void setup(){
    // First thing after reset: every output low (relays off, LEDs off, RS485 receive), then power
    // the button common. Relay 1 off = zones powered through its NC contact.
    shiftRegOut.setAllLow();
    shiftRegOut.set(PANEL_BUTTON_COMMON_SR_PIN, HIGH);

    // Analog inputs: no pull-ups (the old vending firmware may have used them), digital input
    // buffers off where the chip header has the bit. The PlatformIO toolchain's 328PB header only
    // defines ADC0D..ADC5D, so the PE2 / PE3 (ADC6 / ADC7) buffers stay on there; that only costs
    // a little supply current and does not affect the readings.
    for (uint8_t i = 0; i < sizeof(analogPins); i++) pinMode(analogPins[i], INPUT);
    DIDR0 |= _BV(ADC0D) | _BV(ADC1D) | _BV(ADC3D);
#ifdef ADC6D
    DIDR0 |= _BV(ADC6D);
#endif
#ifdef ADC7D
    DIDR0 |= _BV(ADC7D);
#endif

    Serial.begin(115200);
    Serial.println(F("FDAS Controller (test rig, not an approved panel)"));

    shiftRegIn.begin(SHIFT_REGISTER_INPUT_DATA_PIN, SHIFT_REGISTER_INPUT_LOAD_PIN, SHIFT_REGISTER_INPUT_CLK_PIN);

    loadBaselines();
    Serial.println(baselinesLearned ? F("Baselines: learned (EEPROM)")
                                    : F("Baselines: defaults. Learn them: hold TEST 5 s or send l"));
    printHelp();

    // Power-up lamp sweep
    const uint8_t leds[] = {PANEL_LED_ZONE1_SR_PIN, PANEL_LED_ZONE2_SR_PIN, PANEL_LED_ZONE3_SR_PIN, PANEL_LED_FAULT_SR_PIN,
                            PANEL_LED_SOUNDER_SR_PIN, PANEL_LED_SUPPLY_SR_PIN, PANEL_LED_SILENCED_SR_PIN, PANEL_LED_POWER_SR_PIN};
    for (uint8_t i = 0; i < sizeof(leds); i++) { shiftRegOut.set(leds[i], HIGH); delay(80); }
    for (uint8_t i = sizeof(leds); i > 0; i--) { shiftRegOut.set(leds[i - 1], LOW); delay(80); }

    unsigned long now = millis();
    for (uint8_t i = 0; i < NUM_ZONES; i++) zone[i] = {ZONE_NORMAL, ZONE_NORMAL, now};
    for (uint8_t b = 0; b < NUM_BUTTONS; b++) button[b] = {false, false, now};
    sounderOffMs = now;
    sampleInputs();

    // Detectors were possibly unpowered during the boot: treat the start like the end of a reset
    resetSeq = RESET_LOCKOUT;
    resetSeqMs = now;

    wdt_enable(WDTO_2S);
}

void loop(){
    wdt_reset();
    unsigned long now = millis();

    handleSerial(now);
    updateButtons(now);
    updateZoneReset(now);

    if (now - lastSampleMs >= SAMPLE_INTERVAL_MS) {
        lastSampleMs = now;
        sampleInputs();
        evaluate(now);
    }

    updateSounderRelays(anyAlarm() && !silenced, now);
    updateLeds(now);

    if (verbose && now - lastStatusMs >= STATUS_PRINT_MS) {
        lastStatusMs = now;
        printStatus();
    }
}
