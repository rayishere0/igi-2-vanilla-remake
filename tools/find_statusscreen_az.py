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

# Find where StatusScreen_azQSpriteActivateIcon is located
# In statusscreen.c, search for references in exe:
# In J_Open, StatusScreen_Open() is called.
# Let's find "STATUSSCREEN:" alias or "StatusScreen"
idx = exe.find(b"STATUSSCREEN:\x00")
print(f"'STATUSSCREEN:' at 0x{0x400000 + idx:X}")

def find_refs(target_va):
    target_bytes = struct.pack("<I", target_va)
    refs = []
    idx = 0
    while True:
        idx = exe.find(target_bytes, idx)
        if idx == -1: break
        refs.append(0x400000 + idx)
        idx += 1
    return refs

for r in find_refs(0x400000 + idx):
    print(f"Ref to STATUSSCREEN: at 0x{r:X}")
    # disassemble around r
    start = r - 0x400000
    code = exe[start : start + 64]
    for pos in range(0, len(code)-4):
        va = r + pos
        b = code[pos]
        if b in (0xBE, 0xBF, 0xB8, 0xB9, 0xBA, 0xBB):
            imm = struct.unpack_from("<I", code, pos+1)[0]
            print(f"  0x{va:X}: mov reg, 0x{imm:X} ({repr(get_str(imm))})")
        elif b == 0x68:
            imm = struct.unpack_from("<I", code, pos+1)[0]
            print(f"  0x{va:X}: push 0x{imm:X} ({repr(get_str(imm))})")

