import struct

exe_path = r"C:\Users\R\Documents\IGI 2 DECOMPILATION STATIC SCRATCH PROJECT\IGI 2 - Covert Strike\igi2.exe"
with open(exe_path, "rb") as f:
    exe = f.read()

def get_str(va):
    off = va - 0x400000
    if 0 <= off < len(exe):
        end = exe.find(b"\x00", off)
        if end != -1:
            return exe[off:end].decode("latin1", errors="replace")
    return None

# Search for "StatusScreen" sprites or find references in StatusScreen_Open
idx = exe.find(b"StatusScreen\x00")
print(f"'StatusScreen' at 0x{0x400000 + idx:X}")

# Search for icons, e.g. "activate" or ".spr" in statusscreen.c
with open("igi2-decomp/src/j/0/screens/statusscreen/statusscreen.c", "r") as f:
    code = f.read()

import re
matches = re.findall(r'StatusScreen_azQSpriteActivateIconPointer\[\d+\]\s*=\s*[^;]+;', code)
print(f"Assignments in statusscreen.c: {len(matches)}")
for m in matches[:10]:
    print("  ", m)
