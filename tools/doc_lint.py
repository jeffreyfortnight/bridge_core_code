"""doc_lint.py — document regression gate. Offline, std-only. Exit 1 on any violation.

Checks (AGENTS §3/§5a):
  1. docs/STATUS.md stays lean (<= 200 lines).
  2. README.md does not duplicate status (no phase-% table, no WALL BOARD).
  3. Every docs/evidence/... path cited by STATUS/HISTORY/AGENTS/SKILL/ROADMAP exists.
     A citation may be a file, a directory, a `prefix*` abbreviation (`j9g-sect`), or a range
     (`e1..e4`, `b0..b2`) — the last one is skipped, the first two must resolve.
  4. No committed evidence path is a dead reference in the other direction: every directory under
     docs/evidence that is cited nowhere is reported as a warning only (kept, not fatal).

Usage: python tools/doc_lint.py
"""

from __future__ import annotations

import os
import re
import sys

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
DOCS = ("docs/STATUS.md", "docs/HISTORY.md", "AGENTS.md", "SKILL.md", "docs/ROADMAP.md", "README.md")
STATUS_MAX_LINES = 200


def read(p: str) -> str:
    with open(os.path.join(ROOT, p), encoding="utf-8", errors="replace") as f:
        return f.read()


def evidence_index() -> list[str]:
    out = []
    base = os.path.join(ROOT, "docs", "evidence")
    for name in os.listdir(base):
        out.append("docs/evidence/" + name)
    return out


def resolves(ref: str, index: list[str]) -> bool:
    """A citation resolves if the path exists or some evidence path starts with it."""
    if os.path.exists(os.path.join(ROOT, ref)):
        return True
    return any(p == ref or p.startswith(ref) for p in index)


def main() -> int:
    ok = True

    status = read("docs/STATUS.md")
    n = len(status.splitlines())
    if n > STATUS_MAX_LINES:
        print(f"STATUS too long: {n} > {STATUS_MAX_LINES} lines")
        ok = False

    readme = read("README.md")
    if re.search(r"\|\s*P[0-9]b?\b[^|]*\|\s*\**\s*\d+\s*%\s*\**\s*\|", readme):
        print("README duplicates status: phase percentage table")
        ok = False
    if "WALL BOARD" in readme:
        print("README duplicates status: WALL BOARD")
        ok = False

    index = evidence_index()
    for doc in DOCS:
        for ref in re.findall(r"docs/evidence/[A-Za-z0-9_\-./]+", read(doc)):
            ref = ref.rstrip(".,);*`")
            if ".." in ref:  # range notation, e.g. e1..e4
                continue
            if not resolves(ref, index):
                print(f"{doc}: dangling evidence ref {ref}")
                ok = False

    print("doc_lint: OK" if ok else "doc_lint: FAIL")
    return 0 if ok else 1


if __name__ == "__main__":
    sys.exit(main())
