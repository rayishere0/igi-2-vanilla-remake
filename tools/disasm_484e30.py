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

start = 0x484E30 - 0x400000
code = exe[start : start + 64]
print("=== Code around 0x484E30 ===")
for pos in range(0, len(code)-4):
    val = struct.unpack_from("<I", code, pos)[0]
    if 0x680000 <= val < 0x800000:
        print(f"offset +{pos} (VA 0x{0x484E30 + pos:X}): 0x{val:X} ({repr(get_str(val))})")
