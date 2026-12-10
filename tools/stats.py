"""Code-size and progress reporter. README carries no status table (AGENTS §3).

    python tools/stats.py          # rewrite the one-line README footer + print the report
    python tools/stats.py --print  # print the report only

Phase percentages are hand-maintained and mirror docs/ROADMAP.md; the current wall
lives in docs/STATUS.md only. Clean LOC = tracked .rs/.cpp/.h/.hpp/.asm/.py/.ps1
files, excluding vendored gdkx/ and docs/evidence/.
"""

import pathlib
import subprocess
import sys

ROOT = pathlib.Path(__file__).resolve().parent.parent
EXTS = {".rs", ".cpp", ".h", ".hpp", ".asm", ".py", ".ps1"}
EXCLUDE_PREFIXES = ("gdkx/", "docs/evidence/")

# --- hand-maintained phase progress (mirror ROADMAP gates) ---
PHASES = [
    ("P0 Foundation", 100),
    ("P1 E1k — first frame", 80),
    ("P1b PSO path (GFX10 translator)", 0),
    ("P2 Present (E2)", 0),
    ("P3 Audio decode", 0),
    ("P4 Picture / RT", 0),
    ("P5 Performance", 0),
]
RTRACK = [
    ("R0 Scaffold", 100),
    ("R1 Loader", 100),
    ("R2 Proxy C++", 60),
    ("R3 HLE/GPU", 0),
    ("R4 Flip", 0),
    ("R5 GPU/shader", 0),
    ("R6 Tools", 0),
]
CURRENT_PHASE = "P1 E1k — first frame (P1b PSO path is next)"
WALLS = [
    ("IMG+0x2474606 device loss (post-J9g path)", "in progress", 60),
    ("IMG+0x131a2ad marker-check assert (J9f skip)", "skip landed", 85),
    ("IMG+0x501f808 null dispatch AV (J9g section-heap reuse)", "CLOSED", 100),
    ("IMG+0xf2cc4b scatter remap (E6)", "CLOSED on current stack", 100),
    ("VCRUNTIME memset-null AV", "in progress", 70),
    ("IMG+0x2215c35 title watchdog stall", "in progress", 40),
    ("IMG+0x14a6390 clear-value reject", "fix landed", 90),
    ("OOM alloc endpoints (machine pressure)", "environmental", 95),
]


def count_loc() -> tuple[int, int, int]:
    out = subprocess.run(
        ["git", "ls-files"], cwd=ROOT, capture_output=True, text=True, check=True
    ).stdout
    total = tests = files = 0
    for rel in out.splitlines():
        if rel.startswith(EXCLUDE_PREFIXES):
            continue
        p = ROOT / rel
        if p.suffix.lower() not in EXTS or not p.is_file():
            continue
        n = len(p.read_bytes().decode("utf-8", errors="replace").splitlines())
        total += n
        files += 1
        if rel.startswith("tests/"):
            tests += n
    return total, tests, files


def count_breakwalls() -> int:
    """Closed walls = main-ledger lines in docs/HISTORY.md (before the Index section)."""
    import re

    text = (ROOT / "docs/HISTORY.md").read_text(encoding="utf-8", errors="replace")
    main = text.split("## Index")[0]
    return len(re.findall(r"^(?:P-\d+|B\d+|C\d+|D4a|J\d+[a-z]?|E\d+):", main, flags=re.M))


def block() -> str:
    """The report (stdout). No status duplication: README gets the footer only."""
    loc, test_loc, files = count_loc()
    breakwalls = count_breakwalls()
    all_phases = PHASES + RTRACK
    overall = round(sum(p for _, p in all_phases) / len(all_phases))
    cur = next(p for name, p in PHASES if name.startswith("P1 "))
    lines = [
        f"E1K {cur}% | OVERALL {overall}% | BREAKWALLS {breakwalls} | "
        f"clean LOC {loc:,} in {files} files (incl. {test_loc:,} test lines)",
        "",
        "phase                  %    phase                  %",
    ]
    for (n1, p1), (n2, p2) in zip(PHASES, RTRACK):
        lines.append(f"{n1:<22} {p1:>3}%  {n2:<22} {p2:>3}%")
    return "\n".join(lines) + "\n"


def footer() -> str:
    loc, test_loc, files = count_loc()
    breakwalls = count_breakwalls()
    return (
        "<!-- STATS:START (tools/stats.py) -->\n"
        f"*Clean LOC: {loc:,} in {files} tracked source files (incl. {test_loc:,} test lines), "
        "excluding vendored `gdkx/` and `docs/evidence/`. Breakwalls closed: "
        f"{breakwalls} (`docs/HISTORY.md`). Phase, wall and percentages: `docs/STATUS.md` and "
        "`docs/ROADMAP.md` — the only sources. Regenerate: `python tools/stats.py`.*\n"
        "<!-- STATS:END -->\n"
    )


def main() -> int:
    if "--print" in sys.argv:
        print(block())
        return 0
    text = footer()
    readme = ROOT / "README.md"
    content = readme.read_text(encoding="utf-8")
    start = "<!-- STATS:START"
    end = "<!-- STATS:END -->"
    if start in content and end in content:
        before = content[: content.index(start)]
        after = content[content.index(end) + len(end) :]
        content = before + text.rstrip("\n") + after
    else:
        content = text + "\n" + content
    readme.write_text(content, encoding="utf-8")
    print(block())
    return 0


if __name__ == "__main__":
    sys.exit(main())
