"""P-0058 E1k gate probe from one bounded-run log.

Gate (STATUS): the process must live >= 2 s past `E1K firsttick` on ALL threads.
The proxy log carries no wall-clock field, so the 2 s part is NOT derivable from a log.
What IS derivable, and what this script reports:
  * whether `E1K firsttick` appeared at all;
  * whether any fatal marker follows it (`UEF reached`, `VEH code=0xc0000005`, int3 asserts);
  * how many lines and how many distinct tids the log carries after it.
A run with a fatal marker after firsttick is OPEN regardless of anything else; a run without one
is still only "no fatal marker", not a PASS, until a timestamped run exists.

Usage: python tools/scratch/e1k_probe.py <log> [<log> ...]
"""
from __future__ import annotations

import re
import sys

FATAL = ("UEF reached", "VEH code=0xc0000005", "VEH code=0x80000003", "VEH code=0x80000004")
TID = re.compile(r"\btid=(\d+)")
FRAME = re.compile(r"placed=(\d+).*?committed=(\d+)")


def probe(path: str) -> str:
    lines = open(path, encoding="utf-8", errors="replace").read().splitlines()
    first = next((i for i, l in enumerate(lines) if "E1K firsttick" in l), None)
    if first is None:
        return f"{path}: E1K OPEN (no firsttick line)"
    after = lines[first + 1:]
    fatal = [(i, l) for i, l in enumerate(after) if any(k in l for k in FATAL)]
    tids = {m.group(1) for l in after if (m := TID.search(l))}
    tail = next((l for l in reversed(lines) if l.strip()), "")
    verdict = "E1K OPEN (fatal marker after firsttick)" if fatal else \
        "E1K OPEN (no fatal marker, but no timestamps: 2 s survival unproven)"
    out = [
        f"{path}: {verdict}",
        f"  firsttick at line {first + 1}/{len(lines)}, tids after it: {len(tids)}",
    ]
    for i, l in fatal[:3]:
        out.append(f"  +{i} {l[:160]}")
    if len(fatal) > 3:
        out.append(f"  ... {len(fatal) - 3} more fatal lines")
    out.append(f"  last line: {tail[:120]}")
    return "\n".join(out)


def main() -> int:
    if len(sys.argv) < 2:
        print(__doc__)
        return 2
    for path in sys.argv[1:]:
        print(probe(path))
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
