"""Find RIP-relative references from a PE .text to address ranges.

Uses byte-pattern candidate search + capstone validation (linear sweep loses sync in big x86 code).
Usage: python re/scan_refs.py <pe> <va_start-va_end> [...]
"""
import bisect
import struct
import sys

import capstone

pe = sys.argv[1]
ranges = []
for part in sys.argv[2:]:
    a, b = part.split("-")
    ranges.append((int(a, 16), int(b, 16)))

data = open(pe, "rb").read()
e = struct.unpack_from("<I", data, 0x3C)[0]
nsec = struct.unpack_from("<H", data, e + 6)[0]
soh = struct.unpack_from("<H", data, e + 20)[0]
imagebase = struct.unpack_from("<Q", data, e + 24 + 24)[0]
sec = e + 24 + soh
secs = []
for i in range(nsec):
    o = sec + 40 * i
    name = data[o:o + 8].rstrip(b"\0").decode("latin1")
    vs, va, rs, ro = struct.unpack_from("<IIII", data, o + 8)
    secs.append((name, imagebase + va, vs, ro, rs))


def find_sec(name):
    for s in secs:
        if s[0] == name:
            return s
    return None


def sec_bytes(s):
    return data[s[3]:s[3] + s[4]]


text = find_sec(".text")
pdata = find_sec(".pdata")
tb = sec_bytes(text)
base = text[1]
funcs = []
if pdata:
    pb = sec_bytes(pdata)
    for i in range(len(pb) // 12):
        b, en, u = struct.unpack_from("<III", pb, 12 * i)
        if b:
            funcs.append((imagebase + b, imagebase + en))
funcs.sort()
starts = [f[0] for f in funcs]


def func_of(va):
    i = bisect.bisect_right(starts, va) - 1
    if i >= 0 and funcs[i][0] <= va < funcs[i][1]:
        return funcs[i]
    return None


md = capstone.Cs(capstone.CS_ARCH_X86, capstone.CS_MODE_64)
md.detail = True
hits = []
n = len(tb)
for i in range(n - 8):
    b0 = tb[i]
    if b0 not in (0x48, 0x4C, 0x49, 0x4D, 0x44, 0x40, 0x41, 0x8D, 0x8B):
        continue
    # quick check for RIP-relative modrm (mod=00, rm=101 -> (modrm & 0xC7) == 0x05)
    j = i + 1
    if b0 in (0x40, 0x41, 0x44, 0x48, 0x49, 0x4C, 0x4D):
        if j >= n or tb[j] not in (0x8D, 0x8B, 0x89, 0x03, 0x2B, 0x3B, 0x01, 0x39):
            continue
        j += 1
    if j >= n or (tb[j] & 0xC7) != 0x05:
        continue
    ins = next(md.disasm(tb[i:i + 15], base + i, count=1), None)
    if not ins:
        continue
    for op in ins.operands:
        if op.type == capstone.x86.X86_OP_MEM and op.mem.base == capstone.x86.X86_REG_RIP:
            tgt = ins.address + ins.size + op.mem.disp
            for a, b in ranges:
                if a <= tgt <= b:
                    f = func_of(ins.address)
                    hits.append((tgt, ins.address, f, "%s %s" % (ins.mnemonic, ins.op_str)))
print("functions in .pdata:", len(funcs), "hits:", len(hits))
for tgt, at, f, txt in hits:
    fs = "func 0x%X-0x%X" % f if f else "func ?"
    print("target 0x%X <- 0x%X %s | %s" % (tgt, at, fs, txt))
