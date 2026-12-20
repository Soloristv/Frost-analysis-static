"""Quick string/header scanner for the hijack DLL and the installed Roblox DLL."""
import re
import sys

KWS = ("frost", "mist", "module", "appdata", ".dll", "loadlibrary", "namedpipe",
       "pipe", "mcp", "inject", "programdata", "krios", "luau", "tempest",
       "byfron", "kernel", "hook", "debug", "protect", "window", "console")


def scan(path, label):
    d = open(path, "rb").read()
    print("==", label, len(d))
    for tag, pat, dec in (
        ("A", rb"[\x20-\x7e]{6,}", lambda b: b.decode("ascii", "replace")),
        ("W", rb"(?:[\x20-\x7e]\x00){5,}", lambda b: b.decode("utf-16le", "replace")),
    ):
        hits = set()
        for m in re.finditer(pat, d):
            s = dec(m.group())
            low = s.lower()
            if any(k in low for k in KWS):
                hits.add((m.start(), s[:180]))
        for off, s in sorted(hits)[:120]:
            print(tag, hex(off), repr(s))


if __name__ == "__main__":
    for p in sys.argv[1:]:
        scan(p, p)
