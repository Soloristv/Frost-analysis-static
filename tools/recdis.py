"""Recursive-descent disassembly with capstone for a function range.
Usage: python re/recdis.py <pe> <start_va> <end_va> [max_insns]
"""
import struct
import sys

import capstone

pe, start, end = sys.argv[1], int(sys.argv[2], 16), int(sys.argv[3], 16)
maxn = int(sys.argv[4]) if len(sys.argv) > 4 else 4000
data = open(pe, "rb").read()
e = struct.unpack_from("<I", data, 0x3C)[0]
nsec = struct.unpack_from("<H", data, e + 6)[0]
soh = struct.unpack_from("<H", data, e + 20)[0]
img = struct.unpack_from("<Q", data, e + 24 + 24)[0]
sec = e + 24 + soh
for i in range(nsec):
    o = sec + 40 * i
    nm = data[o:o + 8].rstrip(b"\0").decode("latin1")
    vs, va, rs, ro = struct.unpack_from("<IIII", data, o + 8)
    if img + va <= start < img + va + max(vs, rs):
        text_va = img + va
        code = data[ro:ro + max(vs, rs)]
        break
else:
    raise SystemExit("address not in a section")

md = capstone.Cs(capstone.CS_ARCH_X86, capstone.CS_MODE_64)
md.detail = True
work = [start]
seen = set()
out = []
while work and len(seen) < maxn:
    a = work.pop()
    if a in seen or not (start <= a < end):
        continue
    seen.add(a)
    ins = next(md.disasm(code[a - text_va:a - text_va + 15], a, count=1), None)
    if not ins:
        out.append((a, "??", ""))
        continue
    out.append((ins.address, ins.mnemonic, ins.op_str))
    nxt = ins.address + ins.size
    m = ins.mnemonic
    if m == "ret" or m.startswith("ret") or m in ("int3", "ud2"):
        continue
    if m == "jmp":
        if ins.operands and ins.operands[0].type == capstone.x86.X86_OP_IMM:
            work.append(ins.operands[0].imm)
        continue
    if m.startswith("j") and ins.operands and ins.operands[0].type == capstone.x86.X86_OP_IMM:
        work.append(ins.operands[0].imm)
        work.append(nxt)
        continue
    if m == "call":
        if ins.operands and ins.operands[0].type == capstone.x86.X86_OP_IMM:
            t = ins.operands[0].imm
            if start <= t < end:
                work.append(t)
        work.append(nxt)
        continue
    work.append(nxt)
for a, m, o in sorted(out):
    print("%016X  %-9s %s" % (a, m, o))
