"""Resolve an RVA to the nearest preceding public symbol in an MSVC .map file.

P-0027. std-only. Usage:
    python tools/resolve_rva.py <path-to-d3d12_xs.map> 0x33080
Prints:  <rva>  <symbol>  +<offset>
"""
import re
import sys
import bisect


def main() -> int:
    if len(sys.argv) != 3:
        sys.exit(__doc__)
    map_path = sys.argv[1]
    rva = int(sys.argv[2], 16)
    base = None
    pubs = []
    with open(map_path, encoding="utf-8", errors="replace") as f:
        for line in f:
            m = re.search(r"Preferred load address is ([0-9A-Fa-f]+)", line)
            if m:
                base = int(m.group(1), 16)
            # MSVC "Publics by Value":
            #   0001:00000000  ?name@@...  0000000180001000 f   lib:obj
            m = re.match(r"\s*\d{4}:[0-9A-Fa-f]{8}\s+(\S+)\s+([0-9A-Fa-f]{16})\s", line)
            if m and base is not None:
                pubs.append((int(m.group(2), 16) - base, m.group(1)))
    if base is None:
        sys.exit("no 'Preferred load address' line; is this a linker .map?")
    if not pubs:
        sys.exit("no 'Publics by Value' entries parsed")
    pubs.sort()
    addrs = [a for a, _ in pubs]
    i = bisect.bisect_right(addrs, rva) - 1
    if i < 0:
        sys.exit("RVA below first public")
    print(f"{hex(rva)}  {pubs[i][1]}  +{hex(rva - pubs[i][0])}")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())