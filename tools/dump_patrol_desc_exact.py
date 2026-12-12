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

print("=== PatrolPathCommand_azPatrolPathCommandDesc at 0x6CC504 ===")
for i in range(13):
    va = 0x6CC504 + i * 8
    p0, p1 = struct.unpack_from("<II", exe, va - 0x400000)
    s0 = get_str(p0)
    s1 = get_str(p1)
    print(f"[{i:2d}] (0x{va:X}): {{ {repr(s0)}, {repr(s1)} }}")
