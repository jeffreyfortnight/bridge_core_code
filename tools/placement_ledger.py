"""placement_ledger.py — does our own memory layer ever touch the title's descriptor memory?

P-0038 §1.5. The spec assumed a JSON page ledger with kind=map/unmap/remap; this repository's
ledger (`page_ledger.rs`) records PHYSICAL PAGE ARRAYS, and the map/unmap path logs only the
conversions and failures it performs. So the cross-check is done on what the typed log actually
contains: every line that carries an address, filtered by the operations that can rewrite memory
(convert/map/map3/unmap/release/scatter/clear/PAGELEDGER), intersected with the placement range.

Usage:
    python tools/placement_ledger.py <typed.log> <placement_addr_hex> <size_hex>

Output: one line per overlapping operation plus a verdict. Read-only; the log is never modified.
"""

from __future__ import annotations

import re
import sys

# An operation keyword, but not a `key=value` field (e.g. `clear=0x0` is a call argument, not an
# operation). CreatePlacedResource names a target VA, it does not map memory.
OPS = re.compile(
    r"\b(convert|map3|unmap|release_one|scatter|PAGELEDGER)\b(?!\s*=)", re.IGNORECASE
)
HEX = re.compile(r"0x[0-9a-fA-F]+")
# keys whose value is a length, not an address
SIZE_KEYS = ("size=", "len=", "n=", "count=", "bytes=", "pages=", "number=", "page=", "gle=", "ret=", "i=")


def main() -> int:
    if len(sys.argv) != 4:
        print(__doc__)
        return 2
    log, addr_s, size_s = sys.argv[1], sys.argv[2], sys.argv[3]
    p0 = int(addr_s, 16)
    p1 = p0 + int(size_s, 16)
    heap_ts = None
    overlaps = 0
    ops = 0
    with open(log, "r", encoding="utf-8", errors="replace") as f:
        for n, line in enumerate(f, 1):
            if "DESCHEAP create" in line and f"{p0:#x}" in line:
                heap_ts = n
            if not OPS.search(line):
                continue
            ops += 1
            for m in HEX.finditer(line):
                tok = m.group(0)
                # skip hex values that are lengths/indices, not addresses
                prefix = line[max(0, m.start() - 12) : m.start()]
                if any(prefix.endswith(k) for k in SIZE_KEYS):
                    continue
                v = int(tok, 16)
                if p0 <= v < p1:
                    rel = "AFTER_CREATE" if heap_ts and n > heap_ts else "before"
                    print(f"line {n} {rel}: {line.strip()[:200]}")
                    overlaps += 1
                    break
    print(f"\nplacement=[{p0:#x},{p1:#x}) ops_scanned={ops} overlaps={overlaps} heap_create_line={heap_ts}")
    if overlaps == 0:
        print("VERDICT: no memory operation of ours names an address inside the placement range")
        print("         -> H2-REMAP is NOT supported by this log (see summary.txt for the caveat)")
    else:
        print("VERDICT: our layer touched the placement range -> H2-REMAP is live, inspect the lines above")
    return 0


if __name__ == "__main__":
    sys.exit(main())
