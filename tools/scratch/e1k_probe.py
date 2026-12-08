"""E1k gate probe. Gate: process lives >= 2 s past `E1K firsttick` on ALL threads.
Now derivable: firsttick/VEH/UEF lines carry t_ms (GetTickCount64, process-wide).
Usage: python tools/scratch/e1k_probe.py <typed.log> [<launcher.out.txt>]
"""
from __future__ import annotations

import re
import sys

CODES = ("0x80000003", "0xc0000005", "0x80000004")
TMS = re.compile(r"t_ms=(\d+)")


def is_fatal(line: str) -> bool:
    # A1: t_ms sits between "VEH"/"UEF reached" and "code=", so match the code field, and only on
    # the full VEH line (a "VEH repeat code=" line is a de-duplicated repeat of an earlier one).
    if "UEF reached" in line:
        return True
    return line.startswith("VEH t_ms=") and any(f"code={c}" in line for c in CODES)


def probe(log: str, out: str | None = None) -> str:
    lines = open(log, encoding="utf-8", errors="replace").read().splitlines()
    fi = next((i for i, l in enumerate(lines) if "E1K firsttick" in l), None)
    if fi is None:
        return f"{log}: E1K OPEN (no firsttick)"
    fm = TMS.search(lines[fi])
    first = int(fm.group(1)) if fm else 0
    after = lines[fi + 1:]
    fatal = [l for l in after if is_fatal(l)]
    last = max((int(m.group(1)) for l in after if (m := TMS.search(l))), default=first)
    surv = last - first
    if fatal:
        return f"{log}: E1K OPEN (fatal after firsttick, survival_ms={surv})\n  {fatal[0][:160]}"
    if surv >= 2000:
        return f"{log}: E1K PASS-candidate (survival_ms={surv}, no fatal after firsttick)"
    return f"{log}: E1K OPEN (survival_ms={surv} < 2000; confirm with launcher T0 + timeout)"


if __name__ == "__main__":
    if len(sys.argv) < 2:
        print(__doc__)
        sys.exit(2)
    print(probe(sys.argv[1], sys.argv[2] if len(sys.argv) > 2 else None))
