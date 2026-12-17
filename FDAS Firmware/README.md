# FDAS Firmware

Firmware for the FDAS test-rig controller: 3 conventional zones, 1 supervised sounder line and a 24 V
supply monitor on the RR-VMC-DB v4.1 board (ATmega328PB), the same board as the LSP firmware.

> Test rig only. This is not a listed or approved fire alarm panel.

| File | Content |
| --- | --- |
| `src/main.cpp` | The firmware (draft) |
| `pinouts.h` | Board pinout (project root is the include folder, see `platformio.ini`) |
| `FDAS_pinmap_parts_firmware.md` | Hardware design, parts, diagrams, firmware outline |
| `tools/optiboot_upload.py` | Serial uploader, copied from the LSP firmware |

## Build and flash

```powershell
pio run -e fdasController                       # build
pio run -e fdasController -t upload             # flash over the serial bootloader (CH340)
pio run -e fdasController -t upload --upload-port COM5   # if several boards are connected
pio device monitor -b 115200
```

A new board needs the Optiboot bootloader first (USBasp): `pio run -e fuses_bootloader -t bootloader`.

## What it does

- **Zones** (PC1, PC0, PE3): normal, alarm, open, short, read as a ratio to the 24 V reading. An alarm
  must hold 1 s and then latches until RESET. Open or short must hold 3 s and clears by itself.
- **Sounders**: on while any zone is latched and not silenced. Relay 3 closes first and opens last,
  so Relay 2 always switches the horn current. A new zone in alarm cancels the silence.
- **Sounder supervision** (PC3): checked only while both relays are open and the line has settled
  for 300 ms. Reports open line or blown F2, A-B short, and Line B to GND (or Relay 3 stuck).
- **24 V supply** (PE2): low (under 20 V) or high (over 29 V). Under 8 V the zone and sounder
  checks are skipped. All three zones short together while the supply is fine is reported as F1
  blown or Relay 1 stuck open.
- **RESET**: Relay 1 cuts zone power for 3 s, all latches and the silence clear, then the zones are
  ignored for 8 s while the detectors power up. The same 8 s lockout runs after every boot.
- **Watchdog** (2 s) is on after the start-up lamp sweep.

## Panel (first draft: match it to the front-panel wiring)

Buttons read through the input shift register like the LSP Floor Device (HIGH = pressed); ROW9
sources the 24 V button common. Change the `PANEL_*` defines in `src/main.cpp` to match the wiring.

| Button | Input | Action |
| --- | --- | --- |
| SILENCE | COL1_LMT_SW | Silence the sounders |
| RESET | COL2_LMT_SW | Zone reset |
| TEST | COL3_LMT_SW | Lamp test while held; held 5 s = learn the baselines |

| LED | Output | Meaning |
| --- | --- | --- |
| Zone 1..3 | ROW1..ROW3 | Steady = alarm latched, slow blink = open or short |
| Fault | ROW4 | Any fault |
| Sounder fault | ROW5 | Sounder line fault |
| Supply fault | ROW6 | 24 V out of range, or F1 blown |
| Silenced | ROW7 | Alarm present, sounders silenced |
| Power | ROW8 | On; fast blink = baselines not learned (defaults in use) |

## Serial commands (115200 baud)

`?` help, `s` status, `v` verbose (status every second), `q` silence, `r` reset,
`l` learn baselines, `e` erase baselines (back to defaults).

## Bench bring-up

1. Flash, open the monitor, send `v`. Check the 24 V reading in mV against a meter. If it is off by
   more than a few percent, the 5 V rail is off: adjust `SUPPLY_MV_PER_COUNT`.
2. Wire each zone with only its EOL and the sounder line with its horns and EOL. The ratios should
   sit near 865 (zones) and 713 (sounder line). Then learn: hold TEST 5 s or send `l`. The POWER LED
   stops blinking once baselines are stored in EEPROM.
3. Test each state per zone: remove the EOL (OPEN), short Z+ to Z- (SHORT), press a call point or
   trigger a detector (ALARM, sounders on). Check the ratios in verbose mode against the thresholds
   at the top of `src/main.cpp` and adjust them if needed.
4. Sounder line: remove the EOL (OPEN), pull F2 (OPEN), short A+ to B- (SHORT A-B), short B- to GND.
5. RESET with a detector latched: it must release, and the zone must stay normal after the 8 s lockout.

## Open points

- Panel button and LED assignment is a guess; confirm against the front-panel wiring.
- The relays sit on the 74HC595 chain. Until the firmware's first write at boot, the 595 outputs are
  undefined, so a relay may click briefly at power-up. Check on the bench whether the sounders chirp.
- No panel buzzer for faults yet (no output assigned).
- No event log, no RS485 link to other devices.
- Thresholds are calculated from the schematic values and still need bench confirmation.
