"""create_ab.py — diff two CREATE logs (P-0041 §1.3).

Compares one run with `RTC_SLOT85_HEAP_CACHE=0` and one with `=1`, keyed by
(caller, offset, dim, width), and prints every difference in hr / heap size / heap flags / cache
state. A create present in one run and missing in the other is printed as MISSING_*.

Usage:
    python tools/scratch/create_ab.py <off.log> <on.log>
"""

from __future__ import annotations

import re
import sys


def load(path: str) -> list[dict[str, str]]:
    rows = []
    with open(path, encoding="utf-8", errors="replace") as f:
        for line in f:
            if line.startswith("CREATE "):
                rows.append(dict(re.findall(r"(\w+)=(\S+)", line)))
    return rows


def key(r: dict[str, str]) -> tuple:
    # `n` is the per-run call counter: two creates can share caller/offset/shape (the title retries),
    # so the counter is what keeps the pairing unambiguous.
    return (r.get("n"), r.get("kind"), r.get("caller"), r.get("offset"), r.get("width"))


def main() -> int:
    if len(sys.argv) != 3:
        print(__doc__)
        return 2
    off, on = load(sys.argv[1]), load(sys.argv[2])
    print(f"off rows={len(off)} on rows={len(on)}")
    mo = {key(r): r for r in on}
    diffs = 0
    for r in off:
        m = mo.get(key(r))
        if m is None:
            print("MISSING_ON ", key(r))
            diffs += 1
            continue
        for field in ("hr", "heap_size", "heap_flags", "cache"):
            if r.get(field) != m.get(field):
                print(f"DIFF {key(r)} {field} {r.get(field)} -> {m.get(field)}")
                diffs += 1
    seen = {key(r) for r in off}
    for r in on:
        if key(r) not in seen:
            print("MISSING_OFF", key(r))
            diffs += 1
    # the aggregate that decides the verdict
    def tally(rows: list[dict[str, str]]) -> str:
        placed_ok = sum(1 for r in rows if r.get("kind") == "placed" and r.get("hr") == "0x0")
        committed_ok = sum(1 for r in rows if r.get("kind") == "committed" and r.get("hr") == "0x0")
        failed = sum(1 for r in rows if r.get("kind") == "placed" and r.get("hr") not in ("0x0", None))
        return f"placed_ok={placed_ok} committed_ok={committed_ok} placed_failed={failed}"

    print("off:", tally(off))
    print("on :", tally(on))
    print(f"diffs={diffs}")
    return 0


if __name__ == "__main__":
    sys.exit(main())
