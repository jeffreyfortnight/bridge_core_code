"""disasm.py — offline annotated disassembly of the target image (READ ONLY).

The image is opened with "rb" and never modified. Nothing here is written to it.

What it adds over `pe_rva.py` (raw bytes) and `code_scan.rs` (E8 candidates):
  * real decoding (capstone), so instruction boundaries are exact;
  * every rip-relative memory operand resolved to `IMG+<rva>` (globals) or `abs`;
  * every direct call/jmp named as `IMG+<rva>` (and, with --follow, recursively listed);
  * a linear-sweep function walk that stops on `ret`/`int3` padding.

Usage:
    python tools/disasm.py <image> <rva> [--count N] [--follow] [--depth N]
    python tools/disasm.py <image> --at <rva> --count 40 --follow --depth 2

RVAs are local measurement inputs (config/evidence), never baked into proxy code.
"""

from __future__ import annotations

import argparse
import struct
import sys

try:
    import capstone
except ImportError:  # pragma: no cover - tooling guard
    raise SystemExit("capstone is required: pip install capstone")


class Pe:
    def __init__(self, path: str) -> None:
        with open(path, "rb") as f:
            self.data = f.read()
        d = self.data
        if d[:2] != b"MZ":
            raise SystemExit("not a PE: no MZ signature")
        e_lfanew = struct.unpack_from("<I", d, 0x3C)[0]
        if d[e_lfanew : e_lfanew + 4] != b"PE\0\0":
            raise SystemExit("not a PE: no PE signature")
        coff = e_lfanew + 4
        self.nsect = struct.unpack_from("<H", d, coff + 2)[0]
        opt_size = struct.unpack_from("<H", d, coff + 16)[0]
        opt = coff + 20
        magic = struct.unpack_from("<H", d, opt)[0]
        if magic == 0x20B:
            self.image_base = struct.unpack_from("<Q", d, opt + 24)[0]
        elif magic == 0x10B:
            self.image_base = struct.unpack_from("<I", d, opt + 28)[0]
        else:
            raise SystemExit(f"unknown optional-header magic {magic:#x}")
        self.size_of_image = struct.unpack_from("<I", d, opt + 56)[0]
        sect = opt + opt_size
        self.sections = []
        for i in range(self.nsect):
            off = sect + 40 * i
            name = d[off : off + 8].rstrip(b"\0").decode("latin-1")
            vsize, vaddr, rawsize, rawptr = struct.unpack_from("<IIII", d, off + 8)
            self.sections.append((name, vaddr, vsize, rawptr, rawsize))
        self.exec_ranges = [(v, v + max(vs, rs)) for (_, v, vs, _, rs) in self.sections if rs and (rs or vs)]

    def rva_to_off(self, rva: int) -> int | None:
        for name, vaddr, vsize, rawptr, rawsize in self.sections:
            if vaddr <= rva < vaddr + max(vsize, rawsize):
                delta = rva - vaddr
                if delta >= rawsize:
                    return None
                return rawptr + delta
        return None

    def read(self, rva: int, n: int) -> bytes:
        off = self.rva_to_off(rva)
        if off is None:
            return b""
        return self.data[off : off + n]

    def q(self, rva: int, n: int) -> int | None:
        b = self.read(rva, n)
        if len(b) != n:
            return None
        return int.from_bytes(b, "little")

    def in_image(self, rva: int) -> bool:
        return 0 <= rva < self.size_of_image

    def function_bounds(self, rva: int) -> tuple[int, int] | None:
        """Look the RVA up in .pdata (RUNTIME_FUNCTION {begin, end, unwind}) — exact, not a guess."""
        for name, vaddr, vsize, _rawptr, _rawsize in self.sections:
            if name != ".pdata":
                continue
            n = vsize // 12
            for i in range(n):
                b = self.q(vaddr + i * 12, 12)
                if b is None:
                    return None
                begin, end = b & 0xFFFFFFFF, (b >> 32) & 0xFFFFFFFF
                if begin <= rva < end:
                    return begin, end
            return None
        return None


def label(pe: Pe, rva: int) -> str:
    if pe.in_image(rva):
        return f"IMG+{rva:#x}"
    return f"{rva:#x}"


def disasm(pe: Pe, rva: int, count: int) -> list[capstone.CsInsn]:
    code = pe.read(rva, max(0x400, count * 16))
    md = capstone.Cs(capstone.CS_ARCH_X86, capstone.CS_MODE_64)
    md.detail = True
    out = []
    for insn in md.disasm(code, pe.image_base + rva):
        out.append(insn)
        if len(out) >= count:
            break
    return out


def annotate(pe: Pe, insn: capstone.CsInsn) -> str:
    notes = []
    for op in insn.operands:
        if op.type == capstone.x86.X86_OP_MEM and op.mem.base == capstone.x86.X86_REG_RIP:
            target = insn.address + insn.size + op.mem.disp - pe.image_base
            notes.append(f"rip->{label(pe, target)}")
        if op.type in (capstone.x86.X86_OP_IMM,) and insn.group(capstone.CS_GRP_JUMP | capstone.CS_GRP_CALL):
            target = (op.imm - pe.image_base) & 0xFFFF_FFFF_FFFF_FFFF
            notes.append(f"->{label(pe, target)}")
    return " ".join(notes)


def walk(pe: Pe, rva: int, depth: int, max_insns: int = 400, seen: set[int] | None = None,
         prefix: str = "") -> None:
    seen = seen if seen is not None else set()
    if rva in seen:
        print(f"{prefix}{label(pe, rva)}: (already listed)")
        return
    seen.add(rva)
    insns = disasm(pe, rva, max_insns)
    print(f"\n{prefix}=== {label(pe, rva)} ({len(insns)} insns decoded) ===")
    for insn in insns:
        note = annotate(pe, insn)
        raw = insn.bytes.hex(" ")
        print(f"{prefix}{insn.address - pe.image_base:08x}  {raw:<28} {insn.mnemonic:<8} {insn.op_str}"
              + (f"   ; {note}" if note else ""))
        if insn.mnemonic == "ret" or (insn.mnemonic == "int3" and insn.address - pe.image_base > rva):
            break
    if depth > 0:
        targets: list[int] = []
        for insn in insns:
            if insn.mnemonic in ("call", "jmp") and insn.operands:
                op = insn.operands[0]
                if op.type == capstone.x86.X86_OP_IMM:
                    t = (op.imm - pe.image_base) & 0xFFFF_FFFF_FFFF_FFFF
                    if pe.in_image(t) and t not in targets:
                        targets.append(t)
        for t in targets:
            walk(pe, t, depth - 1, max_insns, seen, prefix + "  ")


def xref(pe: Pe, target: int) -> list[int]:
    """All direct `call`/`jmp rel32` sites in .text that target `target` (exact, decoded)."""
    out: list[int] = []
    for name, vaddr, vsize, _rawptr, _rawsize in pe.sections:
        if name != ".text":
            continue
        code = pe.read(vaddr, vsize)
        md = capstone.Cs(capstone.CS_ARCH_X86, capstone.CS_MODE_64)
        md.detail = False
        for insn in md.disasm(code, pe.image_base + vaddr):
            if insn.mnemonic in ("call", "jmp") and insn.op_str.startswith("0x"):
                try:
                    t = int(insn.op_str, 16) - pe.image_base
                except ValueError:
                    continue
                if t == target:
                    out.append(insn.address - pe.image_base)
    return out


def main() -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("image")
    ap.add_argument("rva", nargs="?", default=None)
    ap.add_argument("--at", default=None, help="alias of the positional rva")
    ap.add_argument("--count", type=int, default=60)
    ap.add_argument("--follow", action="store_true")
    ap.add_argument("--depth", type=int, default=1)
    ap.add_argument("--xref", default=None, help="list direct call/jmp sites targeting this RVA")
    a = ap.parse_args()
    rva_s = a.at or a.rva
    if a.xref:
        pe = Pe(a.image)
        t = int(a.xref, 16)
        if t >= pe.image_base:
            t -= pe.image_base
        sites = xref(pe, t)
        print(f"xrefs to IMG+{t:#x}: {len(sites)}")
        for s in sites:
            fb = pe.function_bounds(s)
            where = f" in IMG+{fb[0]:#x}..{fb[1]:#x}" if fb else ""
            print(f"  IMG+{s:#x}{where}")
        return 0
    if rva_s is None:
        raise SystemExit("give an RVA (0x...)")
    pe = Pe(a.image)
    rva = int(rva_s, 16)
    if rva >= pe.image_base:  # accept an absolute VA as well as an RVA
        rva -= pe.image_base
    if a.follow:
        walk(pe, rva, a.depth)
    else:
        for insn in disasm(pe, rva, a.count):
            note = annotate(pe, insn)
            print(f"{insn.address - pe.image_base:08x}  {insn.bytes.hex(' '):<28} {insn.mnemonic:<8} {insn.op_str}"
                  + (f"   ; {note}" if note else ""))
    return 0


if __name__ == "__main__":
    sys.exit(main())
