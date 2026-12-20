"""Shared helpers: enumerate a process's modules and read their export tables."""
import ctypes
import ctypes.wintypes as wt
import json
import struct

k32 = ctypes.WinDLL("kernel32", use_last_error=True)

TH32CS_SNAPMODULE = 0x00000008
TH32CS_SNAPMODULE32 = 0x00000010


class MODULEENTRY32W(ctypes.Structure):
    _fields_ = [("dwSize", wt.DWORD), ("th32ModuleID", wt.DWORD), ("th32ProcessID", wt.DWORD),
                ("GlblcntUsage", wt.DWORD), ("ProccntUsage", wt.DWORD),
                ("modBaseAddr", ctypes.c_void_p), ("modBaseSize", wt.DWORD),
                ("hModule", wt.HMODULE), ("szModule", wt.WCHAR * 256),
                ("szExePath", wt.WCHAR * 260)]


k32.CreateToolhelp32Snapshot.restype = wt.HANDLE
k32.CreateToolhelp32Snapshot.argtypes = [wt.DWORD, wt.DWORD]
k32.Module32FirstW.argtypes = [wt.HANDLE, ctypes.POINTER(MODULEENTRY32W)]
k32.Module32NextW.argtypes = [wt.HANDLE, ctypes.POINTER(MODULEENTRY32W)]
k32.ReadProcessMemory.argtypes = [wt.HANDLE, ctypes.c_void_p, ctypes.c_void_p,
                                  ctypes.c_size_t, ctypes.POINTER(ctypes.c_size_t)]


def read_mem(hproc, addr, size):
    if hproc in (None, 0, -1, 0xFFFFFFFFFFFFFFFF):
        try:
            return ctypes.string_at(addr, size)
        except Exception:  # noqa: BLE001
            return None
    buf = ctypes.create_string_buffer(size)
    got = ctypes.c_size_t(0)
    ok = k32.ReadProcessMemory(hproc, ctypes.c_void_p(addr), buf, size, ctypes.byref(got))
    if not ok:
        return None
    return buf.raw[:got.value]


def list_modules(pid):
    snap = k32.CreateToolhelp32Snapshot(TH32CS_SNAPMODULE | TH32CS_SNAPMODULE32, pid)
    if snap in (0, -1, ctypes.c_void_p(-1).value):
        return []
    me = MODULEENTRY32W()
    me.dwSize = ctypes.sizeof(me)
    out = []
    ok = k32.Module32FirstW(snap, ctypes.byref(me))
    while ok:
        out.append((me.szModule, me.szExePath, me.modBaseAddr or 0, me.modBaseSize))
        ok = k32.Module32NextW(snap, ctypes.byref(me))
    k32.CloseHandle(snap)
    return out


def module_exports(hproc, base):
    hdr = read_mem(hproc, base, 0x1000)
    if not hdr or hdr[:2] != b"MZ":
        return {}
    e_lfanew = struct.unpack_from("<I", hdr, 0x3C)[0]
    if e_lfanew + 0x108 > len(hdr):
        more = read_mem(hproc, base + len(hdr), e_lfanew + 0x108 - len(hdr))
        if not more:
            return {}
        hdr = hdr + more
    if hdr[e_lfanew:e_lfanew + 4] != b"PE\0\0":
        return {}
    opt = e_lfanew + 24
    magic = struct.unpack_from("<H", hdr, opt)[0]
    ddoff = opt + (0x70 if magic == 0x20B else 0x60)
    exp_rva, exp_size = struct.unpack_from("<II", hdr, ddoff)
    if not exp_rva:
        return {}
    ed = read_mem(hproc, base + exp_rva, 40)
    if not ed:
        return {}
    n_funcs = struct.unpack_from("<I", ed, 0x14)[0]
    n_names = struct.unpack_from("<I", ed, 0x18)[0]
    a_funcs = struct.unpack_from("<I", ed, 0x1C)[0]
    a_names = struct.unpack_from("<I", ed, 0x20)[0]
    a_ords = struct.unpack_from("<I", ed, 0x24)[0]
    funcs = read_mem(hproc, base + a_funcs, min(n_funcs, 65536) * 4)
    names = read_mem(hproc, base + a_names, min(n_names, 65536) * 4)
    ords = read_mem(hproc, base + a_ords, min(n_names, 65536) * 2)
    out = {}
    if not (funcs and names and ords):
        return {}
    for i in range(min(n_names, 65536)):
        nrva = struct.unpack_from("<I", names, i * 4)[0]
        ordi = struct.unpack_from("<H", ords, i * 2)[0]
        if ordi >= len(funcs) // 4:
            continue
        frva = struct.unpack_from("<I", funcs, ordi * 4)[0]
        nm = read_mem(hproc, base + nrva, 128)
        if nm:
            nm = nm.split(b"\0", 1)[0].decode("latin-1", "replace")
            if nm and frva and frva not in out:
                out[frva] = nm
    return out


def dump_modules(pid, hproc, out_path):
    mods = []
    for nm, path, b, s in list_modules(pid):
        exps = module_exports(hproc, b) if 0 < s < 0x8000000 else {}
        mods.append({"name": nm, "path": path, "base": b, "size": s, "exports": exps})
    with open(out_path, "w") as fh:
        json.dump(mods, fh)
    return mods
