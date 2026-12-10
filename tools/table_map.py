"""table_map.py — the console D3D12 device function table, parsed from the vendored GDKX header.

P-0040. The console objects are structs of function pointers (`D3D12Device_Function_Table`), so the
member order IS the slot order. The header is the only trusted source for a name; a slot number that
does not exist in the table cannot be named from it.

Usage:
    python tools/table_map.py                 # print "slot<TAB>name"
    python tools/table_map.py --rust          # print a Rust array literal for the proxy
    python tools/table_map.py --check 0x85    # is this slot inside the table?

Read-only. The header is never modified.
"""

from __future__ import annotations

import argparse
import re
import sys

HEADER = "gdkx/headers/Microsoft GDK/261000/xbox/include/gen9/d3d12_xs.h"
BASE_TABLE = "D3D12Object_Function_Table"


def struct_body(src: str, name: str) -> str:
    i = src.index(f"struct {name}")
    j = src.index("{", i)
    depth = 0
    for k in range(j, len(src)):
        if src[k] == "{":
            depth += 1
        elif src[k] == "}":
            depth -= 1
            if depth == 0:
                return src[j + 1 : k]
    raise SystemExit(f"unterminated struct {name}")


def members(body: str) -> list[str]:
    out, cur, depth = [], "", 0
    for ch in body:
        if ch == "{":
            depth += 1
        elif ch == "}":
            depth -= 1
        if ch == ";" and depth == 0:
            out.append(" ".join(cur.split()))
            cur = ""
        else:
            cur += ch
    return [m for m in out if m]


def member_name(decl: str) -> str:
    # `HRESULT (D3DAPI* CreateCommandQueue)(...)` -> CreateCommandQueue
    m = re.search(r"\(\s*D3DAPI\s*\*\s*(\w+)\s*\)", decl)
    if m:
        return m.group(1)
    # nested table: `D3D12Object_Function_Table ObjectFunction` -> the nested table's slots
    m = re.search(r"(\w+_Function_Table)\s+(\w+)$", decl)
    if m:
        return f"<{m.group(1)}>"
    return decl


def expand(src: str, name: str, depth: int = 0) -> list[str]:
    """Slots of one table, with nested `*_Function_Table` members expanded in place."""
    if depth > 16:
        # Device11 nests eleven device tables plus D3D12Object plus GraphicsUnknown.
        raise SystemExit(f"nested table recursion too deep at {name}")
    out: list[str] = []
    for m in members(struct_body(src, name)):
        n = member_name(m)
        if n.startswith("<"):
            inner = n[1:-1]
            out.extend(expand(src, inner, depth + 1))
        else:
            out.append(n)
    return out


def table(src: str) -> list[str]:
    """Cumulative device table: base 83 slots + Device1..Device11 extensions.
    Each DeviceN table repeats the full previous prefix and appends new slots;
    we verify the prefix and keep only the appended tail (MEASURED against the header)."""
    cum = expand(src, "D3D12Device_Function_Table")
    for n in range(1, 12):
        name = f"D3D12Device{n}_Function_Table"
        if f"struct {name}" not in src:
            continue
        t = expand(src, name)
        if t[:len(cum)] != cum:
            raise SystemExit(f"{name}: prefix diverges from cumulative table — header model changed")
        cum = t
    return cum


def main() -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("--rust", action="store_true")
    ap.add_argument("--check", default=None)
    a = ap.parse_args()
    src = open(HEADER, encoding="utf-8", errors="replace").read()
    slots = table(src)
    if a.check is not None:
        n = int(a.check, 16)
        inside = n < len(slots)
        print(f"slot {n:#x} ({n}) table_len={len(slots)} inside={inside}")
        if inside:
            print(f"name = {slots[n]}")
        else:
            print("name = UNKNOWN (beyond the header's table: no name can be claimed from it)")
        return 0
    if a.rust:
        print(f"const DEVICE_NAMES: [&str; {len(slots)}] = [")
        line = "   "
        for i, s in enumerate(slots):
            tok = f' "{s}",'
            if len(line) + len(tok) > 100:
                print(line)
                line = "   "
            line += tok
        print(line)
        print("];")
        return 0
    for i, s in enumerate(slots):
        print(f"{i:3d} {i:#04x}  {s}")
    print(f"\nslots={len(slots)} (0..{len(slots)-1})")
    return 0


if __name__ == "__main__":
    sys.exit(main())
