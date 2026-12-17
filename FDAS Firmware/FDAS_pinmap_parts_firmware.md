# FDAS test rig: pin map, parts, diagrams and firmware outline

Controller: ATmega328PB (repurposed vending board RR-VMC-DB v4.1), 3 conventional zones, 1 supervised sounder line, 24 V supply monitor, 3 relays.

> Test rig only. This is not a listed or approved fire alarm panel. A real building needs certified equipment (NFPA 72 / EN 54, per local authority).

This document matches the KiCad schematic in `FDAS Electronics/FDAS Electronics.kicad_sch`. Reference designators (R4, F1, D5 and so on) refer to that schematic. Diagram images are in the `images` folder next to this file (PNG for viewing, SVG for editing).

---

## 1. Pin map

| Signal | Board connector pin | MCU pin | ADC channel | Notes |
|---|---|---|---|---|
| ZONE1_ADC | HOPPER3_SIG | PC1 | ADC1 | Wired straight to the MCU, no passives on the board |
| ZONE2_ADC | HOPPER2_SIG | PC0 | ADC0 | Same |
| ZONE3_ADC | HOPPER1_SIG | PE3 | ADC7 | Same |
| SOUNDERS_ADC | I/O SIG C3 | PC3 | ADC3 | Sounder Line B supervision |
| 24V_ADC | BA_PULSE | PE2 | ADC6 | 24 V supply monitor. **Remove the bill acceptor pull-up** on this line |
| (spare) | DHT_OUT | PC2 | ADC2 | Not used; its pull-up can stay |

| Relay | Function | Wiring |
|---|---|---|
| Relay 1 | Zone reset (all zones) | **Rewire load from NO to NC:** COM = RELAY_V+ (+24 V), NC = F1 then zone bus, NO unused |
| Relay 2 | Sounder positive (Line A) | COM = RELAY_V+ (+24 V), NO = R22 node, then F2, then Line A. NC unused |
| Relay 3 | Sounder return (Line B) | **Rewire COM from V+ to V-:** COM = GND, NO = Line B. NC unused |

Firmware: make sure the internal pull-ups on PC0, PC1, PC3, PE2 and PE3 are off (PORTx bit = 0). The old vending firmware may have enabled them.

Power notes:
- RELAY_V+ and the board's +24VDC come straight from the 24 V supply. Use a supply with its own fuse or current limit, or add a main fuse of about 2 A at the 24 V input.
- MCU 5 V: currently from USB. Preferably derive it from the 24 V rail (see the 5 V options below).

---

## 2. Parts list

### Per zone (x3)

| Ref (Z1 / Z2 / Z3) | Part | Value | Rating |
|---|---|---|---|
| R4 / R5 / R8 | Series resistor Rs | 680 ohm | 1 W (2 W safer, see note) |
| R2 / R6 / R9 | Divider top | 47 kohm | 1/4 W, 1% |
| R3 / R7 / R10 | Divider bottom | 10 kohm | 1/4 W, 1% |
| C1 / C2 / C3 | Filter capacitor | 100 nF | 50 V ceramic |
| D1 / D2 / D3 | Clamp zener | 1N5231B (5.1 V) | 500 mW |
| D5 / D6 / D7 | TVS across Z+/Z- | SA28CA (bidirectional) | 500 W |
| R11 / R15 / R18 | EOL (at last device) | 4.7 kohm | 1/4 W, 1% |
| (in each call point) | Call point series resistor | 470 ohm | 1/2 W |

Rs note: a sustained zone short dissipates about 0.85 W, which is 85% of a 1 W rating. That is acceptable on a bench rig if the part is lifted off the board; use 2 W for a permanent build.

### Sounder line

| Ref | Part | Value | Rating |
|---|---|---|---|
| F2 | Sounder fuse (Relay 2 NO to Line A) | 1 A | size to total horn current |
| R22 | Line A pull-down (relay side of F2) | 4.7 kohm | 1/2 W, 1% |
| R23 | Line B pull-up to +24 V | 4.7 kohm | 1/2 W, 1% |
| D8 | TVS across A+/B- | SA28CA (**must be bidirectional**) | 500 W |
| R19 | EOL (after last horn) | 10 kohm | 1/4 W, 1% |
| R20 / R21 | Divider 47k / 10k | | 1/4 W, 1% |
| C4 / D4 | 100 nF + 1N5231B clamp | | |
| LS1, LS2 | Horns | 24 V DC, polarized with series diode | as needed |

### Supply monitor (PE2)

| Ref | Part | Value | Rating |
|---|---|---|---|
| R24 / R25 | Divider 47k / 10k from +24 V | | 1/4 W, 1% |
| C5 / D9 | 100 nF + 1N5231B clamp | | |

### Shared

| Ref | Part | Notes |
|---|---|---|
| F1 | Zone-bus fuse, 500 mA | After Relay 1 NC, feeds all three zones |
| Relays 1, 2, 3 | Existing board relays | Check the DC contact rating at 24 V |

### Through-hole (THT) part picks for universal perfboard

Common part families; confirm each datasheet and stock before ordering.

| Function | THT part | Notes |
|---|---|---|
| Rs, 680 ohm | Axial metal-oxide or metal-film, 1 W or 2 W | Stand it vertically or lift it 3 to 5 mm off the board. 5% is acceptable since the firmware learns each zone's baseline. |
| 4.7 kohm 1/2 W (R22, R23), 470 ohm 1/2 W (call point) | Axial metal-film, 1/2 W, 1% | Common stock values. |
| 47k, 10k, 4.7k EOL, 10k EOL | Axial metal-film, 1/4 W, 1% | The 1% matters for the dividers. |
| 100 nF filter | Radial ceramic (X7R), 50 V, 2.54 or 5.08 mm pitch | Place it right at the ADC header pin. |
| 5.1 V clamp | 1N5231B (DO-35, 500 mW) | Cathode to the ADC node, anode to GND. |
| TVS | SA28CA (axial, DO-15, bidirectional) | No polarity. Use the CA (bidirectional) part on all four positions; a unidirectional SA28A on the sounder line would conduct in standby and break supervision. |
| F1, F2 | 5x20 mm fast-blow fuse with PCB-mount holder | 500 mA (F1) and 1 A (F2). |
| Field wiring connections | 5.08 mm pitch screw terminal blocks (2-pole) | One per zone, plus the sounder line. |
| Signal links | 2.54 mm pin headers or Dupont-style connectors | ADC and relay signal connections. |

Optional 5 V supply (to get off USB):
- **Murata OKI-78SR-5/1.5-W36-C:** SIP-3 drop-in replacement for a 7805, up to 36 V input, so it can run from the 24 V rail with little heat. First choice.
- **L7805 (TO-220):** works from the board's 12 V rail. At 100 mA it dissipates about 0.7 W from 12 V and about 1.9 W from 24 V, so use a heatsink or stay on the 12 V input.

Perfboard tips:
- Use thick wire or doubled solder bridges for the 24 V, GND and sounder current paths.
- Keep each divider and clamp close to its ADC pin; the 47k top resistor makes the node high impedance and sensitive to noise.
- Space the 680 ohm resistors and the TVS diodes away from other parts.
- Mark zener orientation on the board before soldering.
- Use screw terminals for the relay-switched lines (Line A, Line B, zone bus) so horns and loads are easy to swap and test.
- Before first power-up, measure the resistance from 24 V to each zone line to confirm Rs is in the path, and check for solder bridges.

---

## 3. Diagrams

### 3.1 Divider with clamp (used on every ADC input)

![Divider with clamp](images/1_divider_clamp.png)

Maps 0 to 24 V down to 0 to 4.2 V. The clamp protects the pin from surges on field cabling. Used on PC1, PC0, PE3 (zones), PC3 (sounder Line B) and PE2 (24 V monitor).

The 1N5231B leaks a few microamps near its knee, which pulls the open-circuit reading slightly low. The learned baselines absorb most of it. If open and normal end up too close on the bench, a BAT54S or BAT85 Schottky clamp to +5 V leaks much less.

### 3.2 One zone in detail (repeat for zones 1 to 3)

![One zone](images/2_zone_circuit.png)

All field devices are in parallel across Zone + and Zone -. The EOL resistor sits at the last device, not on the board. The 680 ohm resistor limits a zone short to about 35 mA and is the sensing element, so it must stay.

Reference levels (24 V, example, verify on the bench): normal about 20 V, alarm about 8 to 11 V, open about 24 V, short about 0 V.

### 3.3 Three zones with the shared reset relay (Relay 1)

![Zone supply with Relay 1](images/3_zone_supply_relay1_reset.png)

Relay 1 feeds the zone bus from its NC contact through F1, so the zones stay powered if the MCU hangs or reboots. Energize Relay 1 for 2 to 3 s to reset latched detectors. If F1 blows, all three zone nodes drop to about 0 V at the same time.

### 3.4 Sounder circuit (supervised, Relay 2 + Relay 3)

![Sounder circuit](images/4_sounder_circuit.png)

How it works:
- **Standby (Relay 2, Relay 3 off):** R23 pulls Line B up to 24 V; R22 pulls Line A down through F2. Horns are reverse-biased, so they stay silent. The only current path is +24 V, R23, Line B, EOL, Line A, F2, R22, GND, so the supervision current also passes through F2.
- **Alarm (Relay 3 on, then Relay 2 on):** Line A goes to 24 V through F2, Line B goes to GND, and the horns sound.
- Expected Line B (standby): healthy about 17 V (ADC ~600), open line **or blown F2** about 22 V (~800), line short about 11.5 V (~410), Line B shorted to ground about 0 V.

---

## 4. Firmware outline

The firmware is now drafted in `src/main.cpp` (PlatformIO project in this folder; build, serial commands and bench bring-up are in `README.md`). This section stays as the design outline. Where the code differs:

- Thresholds are integer permille ratios (reading / 24 V reading x 1000) with fixed deltas from the learned normal: zone open above normal + 60, alarm below normal - 150, short below 120; sounder open above normal + 100, A-B short below normal - 120, ground below 120.
- Alarm readings confirm after 1 s, faults after 3 s. The 8 s reset lockout also runs after every boot.
- Learning is TEST held 5 s or serial `l`, with a plausibility window per channel; the POWER LED blinks while defaults are in use.
- The panel button and LED assignment is still a placeholder (to be decided).

### 4.1 Pin and timing constants

```c
// ADC channels (ADMUX MUX bits)
#define ADC_ZONE1     1   // PC1, HOPPER3_SIG
#define ADC_ZONE2     0   // PC0, HOPPER2_SIG
#define ADC_ZONE3     7   // PE3, HOPPER1_SIG
#define ADC_SOUNDER   3   // PC3, I/O SIG C3
#define ADC_SUPPLY    6   // PE2, BA_PULSE

#define ADC_SAMPLES        16      // averaging per reading
#define DEBOUNCE_MS        1500    // state must persist before it is accepted
#define RESET_OFF_MS       3000    // zone power interrupted for this long
#define RESET_LOCKOUT_MS   8000    // ignore zone readings after reset
#define SOUNDER_SETTLE_MS  200     // wait after switching Relay 2/3 before reading ADC3
#define WDT_TIMEOUT        WDTO_1S

// ratios = V_node / V_supply, from the 47k/10k dividers (same ratio on every channel)
#define ZONE_NORMAL_TOL    0.08f   // +/- around the learned normal value
#define ZONE_SHORT_MAX     0.10f
#define SND_NORMAL_TOL     0.06f
#define SND_SHORT_MAX      0.10f
#define SUPPLY_MIN_V       21.0f
#define SUPPLY_MAX_V       28.0f
```

All thresholds are examples. Measure the real values on the bench and adjust.

### 4.2 Data model

```c
typedef enum { Z_NORMAL, Z_ALARM, Z_OPEN, Z_SHORT } zstate_t;

typedef struct {
  uint8_t  adc_ch;            // ADC_ZONE1..3
  float    ratio_normal;      // learned at commissioning
  zstate_t raw;               // instantaneous classification
  zstate_t stable;            // after debounce
  bool     alarm_latched;     // firmware latch
  uint32_t since_ms;          // time raw state last changed
} zone_t;

zone_t zone[3] = { {ADC_ZONE1}, {ADC_ZONE2}, {ADC_ZONE3} };
```

### 4.3 Main structure

```c
setup():
  set relay outputs to safe states first (Relay 2 off, Relay 3 off, Relay 1 off so the zones are powered via NC)
  configure PC0, PC1, PC3, PE2, PE3 as inputs with pull-ups off
  init ADC (AVCC reference, prescaler /128 at 16 MHz, /64 at 8 MHz)
  disable digital buffers on PC0, PC1, PC3 (DIDR0)
  init LEDs, buzzer, buttons
  enable watchdog and brown-out detection
  learn_normal():   // run once at commissioning, store in EEPROM
      for each zone: ratio_normal = avg(adc(zone.adc_ch) / adc(ADC_SUPPLY))
      sounder: ratio_normal = avg(adc(ADC_SOUNDER) / adc(ADC_SUPPLY))

loop():
  wdt_reset()
  read_supply()                                   // ADC6 (PE2), averaged
  if (!reset_lockout_active) {
      for each zone i:
          raw = classify_zone(i)                   // see 4.4
          debounce(zone[i], raw, DEBOUNCE_MS)
          if (zone[i].stable == Z_ALARM) zone[i].alarm_latched = true
      check_f1()                                   // see 4.4
  }
  if (!sounder_active && sounder_settled)
      sounder_state = classify_sounder()           // open (or F2 blown) / short / ground / normal
  update_outputs()                                 // see 4.5
  handle_buttons()                                 // silence, reset
```

### 4.4 Classification

```c
zstate_t classify_zone(i):
  r = adc(zone[i].adc_ch) / adc(ADC_SUPPLY)       // ratio
  if (r < ZONE_SHORT_MAX)                          return Z_SHORT;
  if (r > zone[i].ratio_normal + ZONE_NORMAL_TOL)  return Z_OPEN;
  if (r < zone[i].ratio_normal - ZONE_NORMAL_TOL)  return Z_ALARM;
  return Z_NORMAL;

check_f1():
  // all three zones short at once while the supply is normal = F1 blown (or Relay 1 stuck open)
  if (all zones raw == Z_SHORT && supply in range)  report F1_FAULT instead of three zone shorts
```

Rough example ratios (24 V supply): open about 1.0, normal about 0.83 to 0.87, alarm about 0.35 to 0.5, short about 0. The sounder line uses the same method with its own learned baseline: healthy about 0.71, open or F2 blown about 0.93, short about 0.48, Line B shorted to ground about 0. A stuck Relay 3 (contacts welded) reads like a ground fault in standby.

### 4.5 Alarm outputs

```c
sounder_on():     // order matters
  relay3_on();  delay(10..20 ms);  relay2_on();  sounder_active = true;

sounder_off():
  relay2_off(); delay(10..20 ms);  relay3_off(); sounder_active = false;
  settle_timer = now + SOUNDER_SETTLE_MS;

update_outputs():
  any_alarm = zone[0..2].alarm_latched
  if (any_alarm && !silenced)  sounder_on(); else sounder_off();
  LEDs: per-zone alarm / fault; fault LED and buzzer for open, short, fuse or supply faults
```

Ignore ADC3 while the alarm is active (Line B is grounded then). Wait SOUNDER_SETTLE_MS after switching off before reading again.

### 4.6 Zone reset (Relay 1)

```c
zone_reset():
  relay1_on();                       // NC wiring: energizing cuts zone power
  delay(RESET_OFF_MS);               // keep the watchdog serviced
  relay1_off();
  clear_all_latches();
  reset_lockout_until = now + RESET_LOCKOUT_MS;   // detectors need time to power up
```

After the lockout, any zone still reading alarm is a real alarm and latches again.

### 4.7 Fault conditions to report

- Zone open or short
- F1 blown (all three zones read short together, supply normal)
- Sounder line open or F2 blown, short, or ground fault
- Relay 3 stuck closed (Line B about 0 V in standby)
- Supply out of range (24V_ADC outside SUPPLY_MIN_V to SUPPLY_MAX_V)
- Watchdog or brown-out reset (log it)

### 4.8 Robustness checklist

- Enable the watchdog and brown-out detection.
- Set relay outputs to safe states first thing at boot.
- Keep internal pull-ups off on all ADC pins.
- Keep thresholds as constants, or in EEPROM, so they can be tuned.
- Store learned normal values in EEPROM and re-learn only on command.
- Service the watchdog during the reset delay.

---

## 5. Board changes summary

1. Rewire Relay 1's load from NO to NC (zone bus through F1).
2. Rewire Relay 3's COM from V+ to V- (GND).
3. Remove the bill acceptor pulse pull-up on BA_PULSE (PE2), which now carries 24V_ADC.
4. Build the 3 zone front ends (Rs, divider + clamp, TVS) on HOPPER3/2/1_SIG (PC1, PC0, PE3).
5. Build the sounder line (F2, R22 on the relay side of F2, R23, D8, EOL R19) and its divider on C3 (PC3).
6. Build the 24 V monitor divider (R24, R25, C5, D9) on BA_PULSE (PE2).
7. Consider moving the MCU 5 V supply off USB to a regulator from the 24 V rail.
