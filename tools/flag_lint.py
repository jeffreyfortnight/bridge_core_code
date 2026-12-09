"""Fail on dead script flags and undocumented code flags. Offline, std-only.
Usage: python tools/flag_lint.py   (exit 1 on DEAD script flag; exit 1 on UNDOC code flag)"""
import os
import re
import sys

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
INFRA = {
    "RTC_PROXY_MODULE", "RTC_PROXY_ALIAS", "RTC_CONFIG", "RTC_PROXY_DIR", "RTC_PROXY_TRACE_DIR",
    "RTC_PROXY_FWD_DUMP", "RTC_RUN_TIMEOUT_S", "RTC_PREFLIGHT_COMMIT_MB", "RTC_LAYER_UEF",
    "RTC_DIAG_VEH", "RTC_DIAG_UEF", "RTC_DIAG_VEH_BYTES", "RTC_TYPED_TRACE", "RTC_XMEM_64K",
    "RTC_XMEM_FLAGS", "RTC_XMEM_PHYS",
}
PREFIX = ("RTC_PROXY_FWD_", "RTC_PROXY_RET_")


def _scan(path):
    return set(re.findall(
        r'"(RTC_[A-Z0-9_]+)"',
        open(path, encoding="utf-8", errors="replace").read(),
    ))


def code_flags():
    s = set()
    for sub in ("proxy/crates", "rtc/crates"):
        for dp, _, fns in os.walk(os.path.join(ROOT, sub)):
            for fn in fns:
                if fn.endswith(".rs"):
                    s |= _scan(os.path.join(dp, fn))
    # C++ tree (R-track): same quoted-literal scan over production sources.
    # tests/ excluded on purpose: test-only names (e.g. RTC_R1_TEST) are not flags.
    for sub in ("proxy", "core", "loader"):
        for dp, dirs, fns in os.walk(os.path.join(ROOT, sub)):
            if "crates" in dirs:
                dirs.remove("crates")  # Rust already scanned above
            dirs[:] = [d for d in dirs if d not in ("target",)]
            for fn in fns:
                if fn.endswith((".cpp", ".h")):
                    s |= _scan(os.path.join(dp, fn))
    return s


def script_flags():
    p = os.path.join(ROOT, "tools/scratch/bounded_run.ps1")
    return set(re.findall(r'\$env:(RTC_[A-Z0-9_]+)\s*=', open(p, encoding="utf-8", errors="replace").read()))


def doc_flags():
    p = os.path.join(ROOT, "docs/FLAGS.md")
    if not os.path.exists(p):
        return set()
    return set(re.findall(r'RTC_[A-Z0-9_]+', open(p, encoding="utf-8", errors="replace").read()))


def main():
    code, script, doc = code_flags(), script_flags(), doc_flags()
    dead = {f for f in script - code if not f.startswith(PREFIX)}
    undoc = {f for f in code - doc - INFRA if not f.startswith(PREFIX)}
    ok = True
    for f in sorted(dead):
        print(f"DEAD script flag (not read by code): {f}")
        ok = False
    for f in sorted(undoc):
        print(f"UNDOC code flag (missing in FLAGS.md): {f}")
        ok = False
    print("flag_lint: OK" if ok else "flag_lint: FAIL")
    return 0 if ok else 1


if __name__ == "__main__":
    sys.exit(main())
