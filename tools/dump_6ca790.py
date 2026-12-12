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

print("=== Memory 0x6CA790 to 0x6CA7E0 ===")
for va in range(0x6CA790, 0x6CA7E0, 4):
    val = struct.unpack_from("<I", exe, va - 0x400000)[0]
    s = get_str(val)
    print(f"0x{va:X} : 0x{val:08X} ({repr(s)})")
