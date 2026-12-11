# FDAS test rig: pin map, parts, diagrams and firmware outline

Controller: ATmega328PB (repurposed vending board), 3 conventional zones, 1 supervised sounder line, 3 relays.

> Test rig only. This is not a listed or approved fire alarm panel. A real building needs certified equipment (NFPA 72 / EN 54, per local authority).

Diagram images are in the `images` folder next to this file (PNG for viewing, SVG for editing).

---

## 1. Pin map

| Pin | Channel | Function | Notes |
|---|---|---|---|
| PC0 | ADC0 | Zone 1 sense | 47k/10k divider + clamp |
| PC1 | ADC1 | Zone 2 sense | same |
| PC2 | ADC2 | Zone 3 sense | same |
| PC3 | ADC3 | Sounder Line B sense | same divider, supervision |
| PE2 | ADC6 | 24 V supply monitor | divider from fused 24 V; used as ratio reference |
| PE3 | ADC7 / GPIO | Spare | disconnect the old coin-hopper circuit before reusing |
| Relay 1 | board driver | Zone reset (all zones) | **Rewire to NC:** COM = fused V+, NC = zone bus (zones on by default); NO = fallback |
| Relay 2 | board driver | Sounder positive (Line A) | COM = fused V+, NO = Line A, NC unused |
| Relay 3 | board driver | Sounder return (Line B) | COM = GND, NO = Line B, NC unused |

Relay numbers follow the board. Only Relay 1 is rewired (to NC); Relays 2 and 3 keep the existing COM/NO wiring. Relay GPIO pins: use whichever pins the existing relay drivers already use (check the board schematic).

Power notes:
- Zone and sounder supply: 24 V (fused).
- MCU 5 V: currently from USB. Preferably derive it from the 24 V rail (7805 from the 12 V rail, or a buck module) so the MCU does not depend on a PC or charger.

---

## 2. Parts list

### Per zone (x3)

| Part | Value | Rating | Qty |
|---|---|---|---|
| Series resistor Rs | 680 ohm | 2 W, 1% | 3 |
| EOL resistor | 4.7 kohm | 1/4 W, 1% | 3 |
| Divider top resistor | 47 kohm | 1/4 W, 1% | 3 |
| Divider bottom resistor | 10 kohm | 1/4 W, 1% | 3 |
| Filter capacitor | 100 nF | 50 V ceramic | 3 |
| Clamp | 5.1 V zener (BZX84C5V1) or BAT54S to 5 V | | 3 |
| TVS at zone terminals | 28 V standoff (e.g. SMAJ28A) | | 3 |
| Call point series resistor (in each call point) | 470 ohm | 1/2 W | per call point |

### Sounder line

| Part | Value | Rating | Qty |
|---|---|---|---|
| Rs (feed to Line B) | 4.7 kohm | 1/2 W, 1% | 1 |
| Rpd (pull-down on Line A) | 4.7 kohm | 1/2 W, 1% | 1 |
| EOL (last horn) | 10 kohm | 1/4 W, 1% | 1 |
| Divider 47k + 10k | | 1/4 W, 1% | 1 each |
| 100 nF + 5.1 V clamp | | | 1 each |
| Fuse | sized to total horn current | | 1 |
| Horns | 24 V DC, polarized (series diode) | | as needed |

### Supply monitor (PE2)

| Part | Value | Rating | Qty |
|---|---|---|---|
| Divider 47k + 10k | | 1/4 W, 1% | 1 each |
| 100 nF + 5.1 V clamp | | | 1 each |

### Shared

| Part | Notes |
|---|---|
| Fuse (main 24 V) | sized for 3 zones + relays + horns |
| Zone-bus fuse (optional) | 250 mA fast-blow, one for all three zones, after Relay 1 (see 3.3). Skip it if you check the wiring carefully before power-up. |
| Relays 1, 2, 3 | existing board relays; check DC contact rating at 24 V |

### Through-hole (THT) part picks for universal perfboard

Common part families; confirm each datasheet and stock before ordering.

| Function | THT part | Notes |
|---|---|---|
| Rs, 680 ohm, 2 W | Axial metal-oxide or metal-film, 2 W | Body about 11 mm long. Stand it vertically or lift it 3 to 5 mm off the board (up to 0.85 W in a short). 5% is acceptable since the firmware learns each zone's baseline. |
| 4.7 kohm 1/2 W (sounder Rs, Rpd), 470 ohm 1/2 W (call point) | Axial metal-film, 1/2 W, 1% | Common stock values. |
| 47k, 10k, 4.7k EOL (zones), 10k EOL (sounder) | Axial metal-film, 1/4 W, 1% | The 1% matters for the dividers. |
| 100 nF filter | Radial ceramic (X7R), 50 V, 2.54 or 5.08 mm pitch | Place it right at the ADC header pin. |
| 5.1 V clamp | 1N5231B (DO-35, 500 mW) or 1N4733A (DO-41, 1 W) | Cathode to the ADC node, anode to GND. |
| Zone-bus fuse (optional) | 5x20 mm 250 mA fast-blow with PCB-mount holder | One shared fuse after Relay 1 instead of per-zone PTCs. |
| TVS at field terminals | SA28A or P6KE30A (axial, DO-15) | Banded (cathode) end to the + line. |
| Main fuse | 5x20 mm glass fuse with PCB-mount holder | Rate it for the total load. |
| Field wiring connections | 5.08 mm pitch screw terminal blocks (2-pole) | One per zone, plus the sounder line. |
| Signal links | 2.54 mm pin headers or Dupont-style connectors | ADC and relay signal connections. |

Optional 5 V supply (to get off USB):
- **Murata OKI-78SR-5/1.5-W36-C:** SIP-3 drop-in replacement for a 7805, up to 36 V input, so it can run from the 24 V rail with little heat. First choice.
- **L7805 (TO-220):** works from the board's 12 V rail. At 100 mA it dissipates about 0.7 W from 12 V and about 1.9 W from 24 V, so use a heatsink or stay on the 12 V input.

Perfboard tips:
- Use thick wire or doubled solder bridges for the 24 V, GND and sounder current paths.
- Keep each divider and clamp close to its ADC pin; the 47k top resistor makes the node high impedance and sensitive to noise.
- Space the 2 W resistors and the TVS diodes away from other parts.
- Mark zener and TVS orientation on the board before soldering.
- Use screw terminals for the relay-switched lines (Line A, Line B, zone bus) so horns and loads are easy to swap and test.

---

## 3. Diagrams

### 3.1 Divider with clamp (used on every ADC input)

![Divider with clamp](images/1_divider_clamp.png)

Maps 0 to 24 V down to 0 to 4.2 V. The clamp protects the pin from surges on field cabling. The same circuit is used on PC0 to PC3 and on PE2 (24 V supply monitor, fed from the fused 24 V rail).

### 3.2 One zone in detail (repeat for zones 1 to 3)

![One zone](images/2_zone_circuit.png)

All field devices are in parallel across Zone + and Zone -. The EOL resistor sits at the last device, not on the board.

There is no per-zone PTC. The 680 ohm resistor already limits a zone short to about 35 mA, and it is the sensing element, so it must stay. The optional 250 mA fuse is shared by all zones (shown once, after Relay 1). Before first power-up, measure the resistance from 24 V to each zone line to confirm Rs is in the path, and check for solder bridges.

Reference levels (24 V, example, verify on the bench): normal about 20 V, alarm about 8 to 11 V, open about 24 V, short about 0 V.

### 3.3 Three zones with the shared reset relay (Relay 1)

![Zone supply with Relay 1](images/3_zone_supply_relay1_reset.png)

Relay 1 feeds the zone bus from its NC contact, so the zones stay powered if the MCU hangs or reboots. Energize Relay 1 for 2 to 3 s to reset latched detectors. If you use the NO contact instead, the zones are powered only while Relay 1's coil is energized.

### 3.4 Sounder circuit (supervised, Relay 2 + Relay 3)

![Sounder circuit](images/4_sounder_circuit.png)

How it works:
- **Standby (Relay 2, Relay 3 off):** Line B sits near 17 V through Rs and the EOL path. Line A is held low by Rpd. Horns are reverse-biased, so they stay silent. Only the EOL resistor conducts, which allows supervision.
- **Alarm (Relay 3 on, then Relay 2 on):** Line A goes to 24 V, Line B goes to GND, and the horns sound.
- Expected Line B (standby): healthy about 17 V (ADC ~600), open about 22 V (~800), line short about 11.5 V (~410), Line B shorted to ground about 0 V.

---

## 4. Firmware outline

### 4.1 Timing and tuning constants

```c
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
```

All thresholds are examples. Measure the real values on the bench and adjust.

### 4.2 Data model

```c
typedef enum { Z_NORMAL, Z_ALARM, Z_OPEN, Z_SHORT } zstate_t;

typedef struct {
  float    ratio_normal;      // learned at commissioning
  zstate_t raw;               // instantaneous classification
  zstate_t stable;            // after debounce
  bool     alarm_latched;     // firmware latch
  uint32_t since_ms;          // time raw state last changed
} zone_t;

zone_t zone[3];
```

### 4.3 Main structure

```c
setup():
  set relay outputs to safe states first (Relay 2 off, Relay 3 off, Relay 1 off so the zones are powered via NC)
  init ADC (prescaler /128 at 16 MHz, /64 at 8 MHz), disable digital buffers (DIDR0)
  init LEDs, buzzer, buttons
  enable watchdog and brown-out detection
  learn_normal():   // run once at commissioning, store in EEPROM
      for each zone: ratio_normal = avg(adc_zone / adc_supply)
      sounder: ratio_normal = avg(adc3 / adc_supply)

loop():
  wdt_reset()
  read_supply()                                   // ADC6, averaged
  if (!reset_lockout_active) {
      for each zone i:
          raw = classify_zone(i)                   // see 4.4
          debounce(zone[i], raw, DEBOUNCE_MS)
          if (zone[i].stable == Z_ALARM) zone[i].alarm_latched = true
  }
  if (!sounder_active && sounder_settled)
      sounder_state = classify_sounder()           // open / short / ground / normal
  update_outputs()                                 // see 4.5
  handle_buttons()                                 // silence, reset
```

### 4.4 Classification

```c
zstate_t classify_zone(i):
  r = adc_zone[i] / adc_supply                     // ratio
  if (r < ZONE_SHORT_MAX)                          return Z_SHORT;
  if (r > zone[i].ratio_normal + ZONE_NORMAL_TOL)  return Z_OPEN;
  if (r < zone[i].ratio_normal - ZONE_NORMAL_TOL)  return Z_ALARM;
  return Z_NORMAL;
```

Rough example ratios (24 V supply): open about 1.0, normal about 0.83 to 0.87, alarm about 0.35 to 0.5, short about 0. The sounder line uses the same method with its own learned baseline: healthy about 0.71, open about 0.93, short about 0.48, Line B shorted to ground about 0. A stuck Relay 3 (contacts welded) reads like a ground fault in standby.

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
  LEDs: per-zone alarm / fault; fault LED and buzzer for open, short or supply out of range
```

Ignore ADC3 while the alarm is active (Line B is grounded then). Wait SOUNDER_SETTLE_MS after switching off before reading again.

### 4.6 Zone reset (Relay 1)

```c
zone_reset():
  zone_relay_cut();                  // Relay 1 energized for the NC wiring, de-energized for NO
  delay(RESET_OFF_MS);               // keep the watchdog serviced
  zone_relay_restore();
  clear_all_latches();
  reset_lockout_until = now + RESET_LOCKOUT_MS;   // detectors need time to power up
```

After the lockout, any zone still reading alarm is a real alarm and latches again.

### 4.7 Fault conditions to report

- Zone open or short
- Sounder line open, short or ground fault
- Relay 3 stuck closed (Line B about 0 V in standby)
- Supply monitor out of range
- Watchdog or brown-out reset (log it)

### 4.8 Robustness checklist

- Enable the watchdog and brown-out detection.
- Set relay outputs to safe states first thing at boot.
- Keep thresholds as constants, or in EEPROM, so they can be tuned.
- Store learned normal values in EEPROM and re-learn only on command.
- Service the watchdog during the reset delay.

---

## 5. Board changes summary

1. Add the 3 zone front ends (Rs, divider + clamp) on PC0 to PC2, with the optional 250 mA zone-bus fuse after Relay 1.
2. Add the sounder resistors (Rs, Rpd, EOL), the Line B divider on PC3, and wire Relays 2 and 3 as in 3.4.
3. Add the supply monitor divider on PE2.
4. Rewire Relay 1 as the zone reset (NC contact if you can reach the pin).
5. Consider moving the MCU 5 V supply off USB to a regulator from the 24 V rail.
6. Free PE3 if you plan to use it (remove or disconnect the old coin-hopper circuit).
