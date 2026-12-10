"""Classify ON runs of E1-E4 discriminators.

A discriminator whose ON runs die before E1K firsttick is CONFOUNDED, not REFUTED:
the family stays open; only the instrument is invalid. Offline, std-only.

    python tools/verdict_audit.py
"""
import glob
import os
import re
import sys

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
MODES = {
    "E1": "view-skip",
    "E2": "diag-signofwd",
    "E3": "no-cmdsig",
    "E4": "committed-clear-drop",
}
DOM = "IMG+0x2474606"


def field(text, key, default=""):
    m = re.search(key + r"=([^\s\]]+)", text)
    return m.group(1) if m else default


def parse(directory):
    summary = os.path.join(directory, "summary.txt")
    if not os.path.isfile(summary):
        return None
    text = open(summary, encoding="utf-8-sig", errors="replace").read()
    m = re.search(r"BOUNDED .*", text)
    if not m:
        return None
    s = m.group(0)
    mode_file = os.path.join(directory, "mode.txt")
    mode = ""
    if os.path.isfile(mode_file):
        first = open(mode_file, encoding="utf-8-sig", errors="replace").readline()
        mode = field(first, "MODE")
    return {
        "mode": mode or field(s, "mode"),
        "wall": field(s, "wall"),
        "firsttick": int(field(s, "firsttick", "0")),
        "fatal": int(field(s, "fatal", "0")),
        "exit": field(s, "exit"),
        "path": os.path.relpath(directory, ROOT).replace("\\", "/"),
    }


def main():
    rows = []
    for tag, sub in MODES.items():
        for directory in sorted(glob.glob(os.path.join(ROOT, "docs/evidence/*"))):
            if not os.path.isdir(directory):
                continue
            r = parse(directory)
            if r is None or sub not in r["mode"]:
                continue
            if r["firsttick"] == 0:
                cls = "CONFOUNDED-early"
            elif r["wall"] == DOM:
                cls = "CLEAN-REFUTED-candidate"
            else:
                cls = "MOVED-wall"
            rows.append((tag, cls, r))
    for tag, cls, r in rows:
        print("\t".join(map(str, (tag, cls, r["mode"], r["wall"], r["firsttick"], r["exit"], r["path"]))))
    print("RULE: CONFOUNDED-early => family NOT refuted; reopen, keep instrument deleted.")
    return 0


if __name__ == "__main__":
    sys.exit(main())
