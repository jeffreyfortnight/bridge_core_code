"""Diff the effective CFG lines from an rtc-<pid>.log against the canonical
[env] (or bare KEY="val") entries in a TOML config.

P-0028. Usage:
    python tools/cfg_diff.py rtc-<pid>.log rtc/config/layer.toml
"""
import re
import sys


def main() -> int:
    if len(sys.argv) != 3:
        sys.exit(__doc__)
    log, toml = sys.argv[1], sys.argv[2]
    eff = dict(re.findall(
        r"^CFG (RTC_\w+|BRIDGE_\w+)=(.*)$",
        open(log, encoding="utf-8", errors="replace").read(), re.M))
    canon = dict(re.findall(
        r'^(?:RTC_\w+|BRIDGE_\w+)\s*=\s*"([^"]*)"',
        open(toml, encoding="utf-8").read(), re.M))
    # also parse [env] style: KEY = "val" anywhere
    canon.update(dict(re.findall(
        r'^\s*((?:RTC|BRIDGE)_\w+)\s*=\s*"([^"]*)"',
        open(toml, encoding="utf-8").read(), re.M)))
    for k in sorted(set(eff) | set(canon)):
        if eff.get(k) != canon.get(k):
            print(f"DIFF {k}: effective={eff.get(k)!r} canon={canon.get(k)!r}")
    print("OK" if eff == canon else "MISMATCH — align launcher/child_env")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())