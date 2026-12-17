#!/usr/bin/env python
"""Minimal Optiboot (STK500v1) uploader for the ATmega328PB.

Why not avrdude: avrdude sends its first sync 50 ms after its own reset edge and then retries only
every 5 s. This chip needs ~140 ms to start the bootloader (slow start-up fuses) and Optiboot only
listens for 1 s, so avrdude misses the window whenever its own reset really restarts the chip.
This script resets the chip and then keeps sending sync bytes inside the window.
"""
import argparse
import sys
import time

import serial
from serial.tools import list_ports

PAGE = 128                      # ATmega328PB flash page size in bytes
INSYNC, OK = 0x14, 0x10


def find_port():
    ports = [p.device for p in list_ports.comports() if p.vid == 0x1A86]   # CH340
    if len(ports) != 1:
        sys.exit("optiboot_upload: give --port (found %d CH340 ports: %s)" % (len(ports), ports))
    return ports[0]


def load_hex(path):
    mem, base = {}, 0
    for line in open(path):
        line = line.strip()
        if not line.startswith(":"):
            continue
        n, addr, typ = int(line[1:3], 16), int(line[3:7], 16), int(line[7:9], 16)
        data = bytes.fromhex(line[9:9 + 2 * n])
        if typ == 0:
            for i, b in enumerate(data):
                mem[base + addr + i] = b
        elif typ == 2:
            base = int(line[9:13], 16) * 16
        elif typ == 4:
            base = int(line[9:13], 16) << 16
    if not mem:
        sys.exit("optiboot_upload: empty hex file")
    size = max(mem) + 1
    size = (size + PAGE - 1) // PAGE * PAGE
    return bytes(mem.get(i, 0xFF) for i in range(size))


class Stk:
    def __init__(self, ser):
        self.s = ser

    def cmd(self, payload, reply_len=0):
        self.s.write(bytes(payload) + b"\x20")
        r = self.s.read(2 + reply_len)
        if len(r) != 2 + reply_len or r[0] != INSYNC or r[-1] != OK:
            raise IOError("bad reply %s to %s" % (r.hex(" ") or "(none)", bytes(payload)[:1].hex()))
        return r[1:-1]

    def sync(self, window):
        """Spam sync bytes until the bootloader answers or the window closes."""
        old_timeout, self.s.timeout = self.s.timeout, 0.03
        try:
            end = time.monotonic() + window
            while time.monotonic() < end:
                self.s.reset_input_buffer()
                self.s.write(b"\x30\x20")
                time.sleep(0.02)
                r = self.s.read(2)
                if r == bytes([INSYNC, OK]):
                    time.sleep(0.01)
                    self.s.reset_input_buffer()
                    return True
            return False
        finally:
            self.s.timeout = old_timeout


def reset_into_bootloader(ser, stk, attempts=5):
    for n in range(1, attempts + 1):
        ser.dtr = ser.rts = False          # line high, charges the reset capacitor
        time.sleep(0.25)
        ser.dtr = ser.rts = True           # falling edge -> reset
        if stk.sync(1.0):
            return n
        print("optiboot_upload: no bootloader reply, retrying (%d/%d)" % (n, attempts))
    return 0


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("--hex", required=True)
    ap.add_argument("--port")
    ap.add_argument("--baud", type=int, default=250000)
    ap.add_argument("--no-verify", action="store_true")
    a = ap.parse_args()

    image = load_hex(a.hex)
    port = a.port or find_port()
    ser = serial.Serial(port, a.baud, timeout=0.3)
    stk = Stk(ser)
    try:
        tries = reset_into_bootloader(ser, stk)
        if not tries:
            sys.exit("optiboot_upload: bootloader did not answer on %s at %d baud" % (port, a.baud))
        print("optiboot_upload: bootloader answered on %s (reset attempt %d)" % (port, tries))
        ser.timeout = 1.0
        stk.cmd(b"B" + bytes(20))          # SET_DEVICE, ignored by Optiboot but must be consumed
        stk.cmd(b"E" + bytes(5))           # SET_DEVICE_EXT
        stk.cmd(b"P")                      # ENTER_PROGMODE
        pages = len(image) // PAGE
        for p in range(pages):
            addr = p * PAGE // 2           # word address
            stk.cmd(b"U" + bytes([addr & 0xFF, addr >> 8]))
            stk.cmd(b"d" + bytes([PAGE >> 8, PAGE & 0xFF]) + b"F" + image[p * PAGE:(p + 1) * PAGE])
        print("optiboot_upload: wrote %d bytes (%d pages)" % (len(image), pages))
        if not a.no_verify:
            for p in range(pages):
                addr = p * PAGE // 2
                stk.cmd(b"U" + bytes([addr & 0xFF, addr >> 8]))
                got = stk.cmd(b"t" + bytes([PAGE >> 8, PAGE & 0xFF]) + b"F", PAGE)
                if got != image[p * PAGE:(p + 1) * PAGE]:
                    sys.exit("optiboot_upload: VERIFY FAILED in page %d" % p)
            print("optiboot_upload: %d bytes verified" % len(image))
        stk.cmd(b"Q")                      # LEAVE_PROGMODE, starts the application
    except (IOError, serial.SerialException) as e:
        sys.exit("optiboot_upload: %s" % e)
    finally:
        ser.close()


if __name__ == "__main__":
    main()
