#!/usr/bin/env python3
"""P-0033 offline reader for the FAULTCTX dump (no host, no capstone).

Reads the typed log, extracts the one-shot fault context and answers:
  * which register / stack slot holds the faulting value (FAULTCTX HIT lines),
  * which qwords in the dumped stack look like return addresses (heuristic, marked),
  * which MEM dump contains the value, and at what offset,
  * which PAGELEDGER records touch the same address or the same page number.

usage: python tools/fault_ctx.py <rtc-typed-<pid>.log> [--value 0x217800]
"""
import re
import sys

HEX = re.compile(r"0x[0-9a-fA-F]+")


def parse_hex_bytes(text):
    """'0011aabb' -> [0x00, 0x11, ...]; tolerant of spaces and 0x prefixes."""
    t = text.strip().replace("0x", "").replace(" ", "")
    if len(t) % 2:
        t = t[:-1]
    try:
        return bytes.fromhex(t)
    except ValueError:
        return b""


def qwords(blob):
    return [int.from_bytes(blob[i:i + 8], "little") for i in range(0, len(blob) - 7, 8)]


def main():
    if len(sys.argv) < 2:
        print(__doc__)
        return 2
    path = sys.argv[1]
    want = 0x217800
    if "--value" in sys.argv:
        want = int(sys.argv[sys.argv.index("--value") + 1], 16)

    fault = None
    hits = []
    mem = []
    insn = None
    stack = None
    ledger = []
    scatterfail = []

    with open(path, "r", encoding="utf-8", errors="replace") as fh:
        for line in fh:
            if "FAULTCTX code=" in line:
                fault = line.strip()
            elif "FAULTCTX HIT" in line:
                hits.append(line.strip())
            elif "FAULTCTX MEM " in line:
                mem.append(line.strip())
            elif "FAULTCTX INSN " in line:
                insn = line.strip()
            elif "FAULTCTX STACK " in line:
                stack = line.strip()
            elif "PAGELEDGER" in line:
                ledger.append(line.strip())
            elif "SCATTERFAIL" in line:
                scatterfail.append(line.strip())

    print("== fault ==")
    print(fault or "no FAULTCTX line (was RTC_DIAG_FAULT_CTX=1 set?)")

    print("\n== who holds the value ==")
    if hits:
        for h in hits:
            print(" ", h)
    else:
        print("  no direct hit for the faulting value in registers or stack")

    print("\n== image-looking qwords on the dumped stack (heuristic call chain) ==")
    if stack:
        blob = parse_hex_bytes(stack.split("bytes=", 1)[1])
        base = int(stack.split("base=", 1)[1].split()[0], 16)
        chain = 0
        for i, q in enumerate(qwords(blob)):
            if (0x140000000 <= q <= 0x180000000) or (0x7FF000000000 <= q <= 0x800000000000):
                print(f"  +{i * 8:#06x} {q:#x}")
                chain += 1
                if chain >= 24:
                    print("  ... (truncated)")
                    break
        if chain == 0:
            print("  none")
    else:
        print("  no stack dump")

    print("\n== value occurrences inside MEM dumps ==")
    found = 0
    needle = want.to_bytes(8, "little")
    for line in mem:
        m = re.search(r"reg=(\S+) base=(0x[0-9a-fA-F]+) bytes=(\S+)", line)
        if not m:
            continue
        reg, base_s, hexs = m.group(1), m.group(2), m.group(3)
        blob = parse_hex_bytes(hexs)
        base = int(base_s, 16)
        start = 0
        while True:
            at = blob.find(needle, start)
            if at < 0:
                break
            print(f"  {reg} at {base + at:#x} (base+{at:#x})")
            found += 1
            start = at + 1
    if found == 0:
        print("  none")

    print("\n== INSN ==")
    print(" ", insn or "none")

    print("\n== SCATTERFAIL ==")
    for s in scatterfail:
        print(" ", s)
    if not scatterfail:
        print("  none")

    print("\n== PAGELEDGER (matching address or value) ==")
    n = 0
    for line in ledger:
        if "dump reason=" in line or "covering" in line:
            continue
        m = re.search(r"array=(0x[0-9a-fA-F]+).*first=(0x[0-9a-fA-F]+) last=(0x[0-9a-fA-F]+)", line)
        if not m:
            continue
        arr = int(m.group(1), 16)
        first = int(m.group(2), 16)
        last = int(m.group(3), 16)
        if arr == want or want in (first, last) or (first and first <= want <= last):
            print(" ", line)
            n += 1
    if n == 0:
        print("  no ledger record covers the faulting value")
    return 0


if __name__ == "__main__":
    sys.exit(main())
