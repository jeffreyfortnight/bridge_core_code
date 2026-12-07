"""P-0056 static scan: accesses to a fixed struct displacement in the image.

No disassembler dependency: exact ModRM mod=10 (disp32) byte pattern, classified by
opcode. Handles SIB bases and the 2-byte 0F opcodes, so an atomic/RMW store is not
missed. The image is opened "rb" and never modified.

Usage: python tools/scratch/cursor_scan.py <image> <disp-hex> [<disp-hex> ...]
"""
from __future__ import annotations

import struct
import sys

R64 = ["rax", "rcx", "rdx", "rbx", "rsp", "rbp", "rsi", "rdi",
       "r8", "r9", "r10", "r11", "r12", "r13", "r14", "r15"]
R32 = ["eax", "ecx", "edx", "ebx", "esp", "ebp", "esi", "edi",
       "r8d", "r9d", "r10d", "r11d", "r12d", "r13d", "r14d", "r15d"]
R8 = ["al", "cl", "dl", "bl", "spl", "bpl", "sil", "dil",
      "r8b", "r9b", "r10b", "r11b", "r12b", "r13b", "r14b", "r15b"]
SIB_R64 = ["rax", "rcx", "rdx", "rbx", "rsp", "rbp", "rsi", "rdi",
           "r8", "r9", "r10", "r11", "r12", "r13", "r14", "r15"]

ONE_BYTE = {
    0x89: ("mov", True), 0x8B: ("mov", False), 0x8D: ("lea", False),
    0x01: ("add", True), 0x03: ("add", False), 0x29: ("sub", True),
    0x09: ("or", True), 0x0B: ("or", False), 0x21: ("and", True),
    0x23: ("and", False), 0x31: ("xor", True), 0x3B: ("cmp", False),
    0x88: ("mov", True), 0x8A: ("mov", False), 0x00: ("add", True),
    0x08: ("or", True), 0x20: ("and", True), 0x30: ("xor", True),
    0x80: ("rmw-imm", True), 0x81: ("rmw-imm", True), 0x83: ("rmw-imm", True),
    0x87: ("xchg", True),
}
TWO_BYTE = {0xB1: ("cmpxchg", True), 0xC7: ("cmpxchg8/16b", True),
            0xB0: ("cmpxchg", True)}


class Pe:
    def __init__(self, path: str) -> None:
        self.d = open(path, "rb").read()
        d = self.d
        e = struct.unpack_from("<I", d, 0x3C)[0]
        coff = e + 4
        nsec = struct.unpack_from("<H", d, coff + 2)[0]
        opt_size = struct.unpack_from("<H", d, coff + 16)[0]
        sect = coff + 20 + opt_size
        self.sections = []
        for i in range(nsec):
            off = sect + 40 * i
            name = d[off:off + 8].rstrip(b"\0").decode("latin-1")
            vsize, vaddr, rawsize, rawptr = struct.unpack_from("<IIII", d, off + 8)
            self.sections.append((name, vaddr, vsize, rawptr, rawsize))

    def section(self, name: str):
        for s in self.sections:
            if s[0] == name:
                _n, vaddr, vsize, rawptr, _rs = s
                return vaddr, self.d[rawptr:rawptr + vsize]
        raise SystemExit(f"no {name}")


def describe(code: bytes, disp_at: int):
    """Classify the instruction whose disp32 starts at disp_at (mod=10 memory operand)."""
    for sib in (False, True):
        modrm_at = disp_at - (2 if sib else 1)
        if modrm_at < 2:
            continue
        modrm = code[modrm_at]
        if modrm & 0xC0 != 0x80:
            continue
        if sib and (modrm & 7) != 4:
            continue
        if not sib and (modrm & 7) == 4:
            continue
        # opcode (1 or 2 bytes), then optional REX and lock prefix
        op_at = modrm_at - 1
        two = False
        if code[op_at - 1] == 0x0F:
            op_at -= 1
            two = True
        rex = None
        if code[op_at - 1] & 0xF0 == 0x40:
            rex = code[op_at - 1]
        table = TWO_BYTE if two else ONE_BYTE
        op = code[op_at + 1] if two else code[op_at]
        if op not in table:
            continue
        mnem, is_store = table[op]
        if two:
            mnem = {0xB1: "cmpxchg", 0xB0: "cmpxchg"}.get(op, "cmpxchg8/16b")
        wide = bool(rex and rex & 8)
        byte = op in (0x88, 0x8A, 0x00, 0x08, 0x20, 0x30, 0x80)
        names = R8 if byte else (R64 if wide else R32)
        reg = ((modrm >> 3) & 7) + (8 if rex and rex & 4 else 0)
        if sib:
            sib_byte = code[disp_at - 1]
            idx = ((sib_byte >> 3) & 7) + (8 if rex and rex & 2 else 0)
            base = (sib_byte & 7) + (8 if rex and rex & 1 else 0)
            opnd = f"[{SIB_R64[base]}+{R64[idx]}*{1 << (sib_byte >> 6)}"
        else:
            base = (modrm & 7) + (8 if rex and rex & 1 else 0)
            opnd = f"[{names[base] if not byte else R64[base]}"
        disp = struct.unpack_from("<i", code, disp_at)[0]
        opnd += f"{disp:+#x}]"
        size = "byte" if byte else ("qword" if wide else "dword")
        start = op_at - (1 if rex is not None else 0)
        if is_store:
            return start, f"{mnem} {size} {opnd}, {names[reg]}", True
        return start, f"{mnem} {names[reg]}, {size} {opnd}", False
    return None


def main() -> int:
    img = sys.argv[1]
    pe = Pe(img)
    vaddr, code = pe.section(".text")
    for spec in sys.argv[2:]:
        disp = int(spec, 16)
        pat = struct.pack("<i", disp)
        print(f"== accesses to +0x{disp:x}")
        n = 0
        for i in range(len(code) - 4):
            if code[i:i + 4] != pat:
                continue
            got = describe(code, i)
            if got is None:
                continue
            start, text, is_store = got
            n += 1
            print(f"  IMG+{vaddr + start:#x}  {'STORE' if is_store else 'load '}  {text}")
        print(f"  total={n}")
    return 0


if __name__ == "__main__":
    sys.exit(main())
