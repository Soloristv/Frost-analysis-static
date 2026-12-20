"""Load a packed DLL in-process, capture module export map, dump image, exit hard.

Usage: python dumpdll2.py <dll> <out_dir> [preload_dlls_csv]

Writes <name>.dump.bin / .dump.json / .modules.json. Uses os._exit because the
payload spawns a thread that terminates the host process on its own schedule.
"""
import ctypes
import json
import os
import struct
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import winmods  # noqa: E402

k32 = ctypes.WinDLL("kernel32", use_last_error=True)
k32.LoadLibraryW.argtypes = [ctypes.c_wchar_p]
k32.LoadLibraryW.restype = ctypes.c_void_p

DEFAULT_PRELOAD = ("ws2_32,crypt32,winhttp,user32,gdi32,comdlg32,advapi32,shell32,"
                   "ole32,bcrypt,d3dcompiler_47,imm32,winmm,version,comctl32,dwmapi,"
                   "netapi32,iphlpapi,secur32,shlwapi,oleaut32,psapi")


def main():
    dll = os.path.abspath(sys.argv[1])
    outdir = os.path.abspath(sys.argv[2])
    preload = (sys.argv[3] if len(sys.argv) > 3 else DEFAULT_PRELOAD).split(",")
    os.makedirs(outdir, exist_ok=True)
    for name in preload:
        if name:
            try:
                ctypes.WinDLL(name)
            except OSError:
                pass
    pid = os.getpid()
    self_handle = ctypes.c_void_p(-1).value
    mods = []
    for nm, path, b, s in winmods.list_modules(pid):
        exps = winmods.module_exports(self_handle, b) if 0 < s < 0x8000000 else {}
        mods.append({"name": nm, "path": path, "base": b, "size": s, "exports": exps})
    with open(os.path.join(outdir, os.path.basename(dll) + ".modules.json"), "w") as fh:
        json.dump(mods, fh)

    h = k32.LoadLibraryW(dll)
    if not h:
        with open(os.path.join(outdir, "dumpdll_error.txt"), "w") as fh:
            fh.write("LoadLibrary failed %d" % ctypes.get_last_error())
        os._exit(2)
    hdr = ctypes.string_at(h, 0x1000)
    e_lfanew = struct.unpack_from("<I", hdr, 0x3C)[0]
    opt = e_lfanew + 24
    size_of_image = struct.unpack_from("<I", hdr, opt + 0x38)[0]
    img = ctypes.string_at(h, size_of_image)
    with open(os.path.join(outdir, os.path.basename(dll) + ".dump.bin"), "wb") as fh:
        fh.write(img)
    meta = {"dll": dll, "base": hex(h), "size": size_of_image, "dump_len": len(img)}
    with open(os.path.join(outdir, os.path.basename(dll) + ".dump.json"), "w") as fh:
        json.dump(meta, fh, indent=1)
    with open(os.path.join(outdir, os.path.basename(dll) + ".ok"), "w") as fh:
        fh.write("ok")
    os._exit(0)


if __name__ == "__main__":
    main()
