"""Trace the module's obfuscated call thunks in the raw memory dump.

The unpacked runtime section replaces many direct calls with short stubs that
compute the real target from an encoded pointer and return/jump to it. This
script emulates simple instructions with capstone until the first `ret` that
leaves the stub, then prints the resolved target.

Usage: python thunk_trace.py <dump.bin> <base> <va> [<va> ...]
"""
import struct
import sys

import capstone

path, base = sys.argv[1], int(sys.argv[2], 16)
data = open(path, "rb").read()
md = capstone.Cs(capstone.CS_ARCH_X86, capstone.CS_MODE_64)
md.detail = True

REG64 = ["rax", "rbx", "rcx", "rdx", "rsi", "rdi", "rbp", "rsp",
         "r8", "r9", "r10", "r11", "r12", "r13", "r14", "r15"]
MAP32 = {"eax": "rax", "ebx": "rbx", "ecx": "rcx", "edx": "rdx", "esi": "rsi",
         "edi": "rdi", "ebp": "rbp", "esp": "rsp", "r8d": "r8", "r9d": "r9",
         "r10d": "r10", "r11d": "r11", "r12d": "r12", "r13d": "r13", "r14d": "r14", "r15d": "r15"}
MAP16 = {"ax": "rax", "bx": "rbx", "cx": "rcx", "dx": "rdx", "si": "rsi", "di": "rdi",
         "bp": "rbp", "sp": "rsp"}


def rv(va, n):
    r = va - base
    if r < 0 or r + n > len(data):
        return None
    return data[r:r + n]


def rd(va, size):
    b = rv(va, size)
    if b is None:
        return None
    return int.from_bytes(b, "little")


def one(va):
    b = rv(va, 16)
    if not b:
        return None
    return next(md.disasm(b, va, count=1), None)


def stack_read(stack, a, size):
    out = 0
    for i in range(size):
        out |= stack.get(a + i, 0) << (8 * i)
    return out


def stack_write(stack, a, size, val):
    for i in range(size):
        stack[a + i] = (val >> (8 * i)) & 0xFF


def reg64(ins, reg):
    n = ins.reg_name(reg)
    if n in REG64:
        return n
    if n in MAP32:
        return MAP32[n]
    if n in MAP16:
        return MAP16[n]
    return n


def trace(start, maxsteps=200):
    regs = {r: 0 for r in REG64}
    regs["rsp"] = 0x100000
    stack = {}

    def push(v):
        regs["rsp"] -= 8
        stack_write(stack, regs["rsp"], 8, v)

    def pop():
        v = stack_read(stack, regs["rsp"], 8)
        regs["rsp"] += 8
        return v

    push(0xDEAD0000)
    rip = start
    lines = []
    target = None
    for _ in range(maxsteps):
        ins = one(rip)
        if not ins:
            lines.append("?? at %X" % rip)
            break
        m, ops = ins.mnemonic, ins.operands
        lines.append("%X  %-8s %s" % (rip, m, ins.op_str))
        nxt = rip + ins.size
        if m == "nop":
            rip = nxt
            continue
        if m == "jmp" and ops[0].type == capstone.x86.X86_OP_IMM:
            rip = ops[0].imm
            continue
        if m == "ret":
            t = pop()
            lines.append("  -> ret to %X" % t)
            if base <= t < base + len(data):
                target = t
                break
            lines.append("  -> outside image")
            break
        if m == "push":
            if ops[0].type == capstone.x86.X86_OP_REG:
                push(regs.get(reg64(ins, ops[0].reg), 0))
            elif ops[0].type == capstone.x86.X86_OP_IMM:
                push(ops[0].imm)
            else:
                lines.append("  unhandled push")
                break
            rip = nxt
            continue
        if m == "pop":
            if ops[0].type == capstone.x86.X86_OP_REG:
                regs[reg64(ins, ops[0].reg)] = pop()
            rip = nxt
            continue
        if m.startswith("mov"):
            if len(ops) != 2:
                break
            dst, src = ops
            if dst.type == capstone.x86.X86_OP_REG:
                dn = reg64(ins, dst.reg)
                val = None
                if src.type == capstone.x86.X86_OP_REG:
                    sn = reg64(ins, src.reg)
                    val = regs.get(sn)
                    if ins.reg_name(src.reg) in MAP32:
                        val &= 0xFFFFFFFF
                    elif ins.reg_name(src.reg) in MAP16:
                        val &= 0xFFFF
                elif src.type == capstone.x86.X86_OP_IMM:
                    val = src.imm
                elif src.type == capstone.x86.X86_OP_MEM:
                    mm = src.mem
                    if mm.base == capstone.x86.X86_REG_RIP:
                        a = nxt + mm.disp
                    else:
                        bn = reg64(ins, mm.base)
                        a = regs.get(bn, 0) + mm.disp
                    val = rd(a, src.size or 8)
                    if val is None and 0xFF0000 <= a <= 0x101000:
                        val = stack_read(stack, a, src.size or 8)
                    lines.append("    [%X] -> %s" % (a, hex(val) if val is not None else "None"))
                if val is None:
                    regs[dn] = 0
                    rip = nxt
                    continue
                regs[dn] = val & 0xFFFFFFFFFFFFFFFF
                if m in ("movsxd", "movsx", "movzx") and dn in regs:
                    # sign/zero extension of the low 32/16 bits
                    bits = (src.size or 4) * 8
                    if bits < 64:
                        sign = (val >> (bits - 1)) & 1
                        if m != "movzx" and sign:
                            regs[dn] = (val | (~((1 << bits) - 1))) & 0xFFFFFFFFFFFFFFFF
                        else:
                            regs[dn] = val & ((1 << bits) - 1)
            elif dst.type == capstone.x86.X86_OP_MEM:
                mm = dst.mem
                if mm.base == capstone.x86.X86_REG_RIP:
                    a = nxt + mm.disp
                else:
                    a = regs.get(reg64(ins, mm.base), 0) + mm.disp
                if src.type == capstone.x86.X86_OP_REG:
                    v = regs.get(reg64(ins, src.reg), 0)
                elif src.type == capstone.x86.X86_OP_IMM:
                    v = src.imm
                else:
                    v = 0
                if regs["rsp"] - 0x400 <= a < regs["rsp"] + 0x400:
                    stack_write(stack, a, dst.size or 8, v)
                else:
                    lines.append("    store [%X] = %X" % (a, v))
            rip = nxt
            continue
        if m == "lea":
            dst, src = ops
            if src.type == capstone.x86.X86_OP_MEM:
                mm = src.mem
                if mm.base == capstone.x86.X86_REG_RIP:
                    a = nxt + mm.disp
                else:
                    a = regs.get(reg64(ins, mm.base), 0) + mm.disp
                if dst.type == capstone.x86.X86_OP_REG:
                    regs[reg64(ins, dst.reg)] = a & 0xFFFFFFFFFFFFFFFF
            rip = nxt
            continue
        if m == "xchg":
            a, b = ops
            if a.type == capstone.x86.X86_OP_MEM and b.type == capstone.x86.X86_OP_REG:
                mm = a.mem
                if mm.base == capstone.x86.X86_REG_RSP:
                    addr = regs["rsp"]
                else:
                    addr = regs.get(reg64(ins, mm.base), 0) + mm.disp
                rn = reg64(ins, b.reg)
                old = stack_read(stack, addr, 8)
                stack_write(stack, addr, 8, regs.get(rn, 0))
                regs[rn] = old
            rip = nxt
            continue
        if m in ("add", "sub", "xor", "and", "or", "shl", "shr", "rol", "ror"):
            dst, src = ops
            if dst.type == capstone.x86.X86_OP_REG:
                dn = reg64(ins, dst.reg)
                if src.type == capstone.x86.X86_OP_IMM:
                    sv = src.imm
                elif src.type == capstone.x86.X86_OP_REG:
                    sv = regs.get(reg64(ins, src.reg), 0)
                else:
                    sv = 0
                v = regs.get(dn, 0)
                if m == "add":
                    v = v + sv
                elif m == "sub":
                    v = v - sv
                elif m == "xor":
                    v = v ^ sv
                elif m == "and":
                    v = v & sv
                elif m == "or":
                    v = v | sv
                elif m == "shl":
                    v = v << (sv & 63)
                elif m == "shr":
                    v = v >> (sv & 63)
                elif m == "rol":
                    k = sv & 63
                    v = ((v << k) | (v >> (64 - k))) & 0xFFFFFFFFFFFFFFFF
                elif m == "ror":
                    k = sv & 63
                    v = ((v >> k) | (v << (64 - k))) & 0xFFFFFFFFFFFFFFFF
                regs[dn] = v & 0xFFFFFFFFFFFFFFFF
            rip = nxt
            continue
        if m.startswith(("cmp", "test", "cmov", "set")):
            if m.startswith("cmov") and len(ops) == 2 and ops[0].type == capstone.x86.X86_OP_REG:
                pass  # junk in the stubs; ignored
            rip = nxt
            continue
        if m in ("lahf", "sahf", "cbw", "cwde", "cdqe", "cwd", "cdq", "cqo",
                 "bswap", "not", "neg", "inc", "dec"):
            # junk in the stubs; the result registers are overwritten later
            rip = nxt
            continue
        lines.append("  unhandled %s" % m)
        break
    return target, lines


for arg in sys.argv[3:]:
    va = int(arg, 16)
    tgt, lines = trace(va)
    print("==== %X -> %s" % (va, hex(tgt) if tgt else "?"))
    for ln in lines:
        print(" ", ln)
