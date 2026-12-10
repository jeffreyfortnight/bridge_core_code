"""Census of injector/overlay DLL traces in already captured evidence.

Offline, std-only. Reports per-file hits and per-run (evidence directory) hits so a
constant environmental factor can be distinguished from an intermittent one.

    python tools/injector_census.py
"""
import os
import re
import sys

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
WATCH = [
    "nvspcap64", "nvspcap", "gameoverlayrenderer64", "RTSSHooks64", "DiscordHook",
    "GraphicsHook", "nvldumdx", "EOSOverlay", "overlayrenderer",
]
EXTS = (".txt", ".log", ".md")


def main():
    per_word = {w: [] for w in WATCH}
    per_run = {w: set() for w in WATCH}
    runs = set()
    for dp, _, fns in os.walk(os.path.join(ROOT, "docs/evidence")):
        txt = []
        for fn in fns:
            if not fn.endswith(EXTS):
                continue
            p = os.path.join(dp, fn)
            try:
                text = open(p, encoding="utf-8", errors="replace").read()
            except OSError:
                continue
            txt.append(text)
            for w in WATCH:
                if re.search(w, text, re.I):
                    per_word[w].append(os.path.relpath(p, ROOT).replace("\\", "/"))
                    per_run[w].add(os.path.relpath(dp, ROOT).replace("\\", "/"))
        if any(os.path.isfile(os.path.join(dp, f)) for f in ("summary.txt", "summary.md")):
            runs.add(os.path.relpath(dp, ROOT).replace("\\", "/"))
    print("evidence_runs=%d" % len(runs))
    for w in sorted(per_word, key=lambda x: (-len(per_word[x]), x)):
        print("%s: %d files, %d runs" % (w, len(per_word[w]), len(per_run[w])))
        for p in per_word[w][:8]:
            print("    " + p)
    return 0


if __name__ == "__main__":
    sys.exit(main())
