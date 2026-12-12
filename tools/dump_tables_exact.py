import struct

exe_path = r"C:\Users\R\Documents\IGI 2 DECOMPILATION STATIC SCRATCH PROJECT\IGI 2 - Covert Strike\igi2.exe"
with open(exe_path, "rb") as f:
    exe_data = f.read()

def get_str(va):
    off = va - 0x400000
    if 0 <= off < len(exe_data):
        end = exe_data.find(b"\x00", off)
        if end != -1:
            return exe_data[off:end].decode("latin1", errors="replace")
    return None

print("=== Memory around 0x6B9670 to 0x6B9700 ===")
for va in range(0x6B9670, 0x6B9700, 4):
    val = struct.unpack_from("<I", exe_data, va - 0x400000)[0]
    s = get_str(val)
    print(f"0x{va:X} : 0x{val:08X} ({repr(s)})")

# Search for Door_azSoundName
# Let's search for the pointers in door.c: Door_Open has "Activate Sound", "Delta scale factor"
idx = exe_data.find(b"Activate Sound\x00")
print(f"\n'Activate Sound' at 0x{0x400000 + idx:X}")
# Let's search for "Delta scale factor"
idx2 = exe_data.find(b"Delta scale factor\x00")
print(f"'Delta scale factor' at 0x{0x400000 + idx2:X}")

# Where is Door_azSoundName?
# In door.c: while ((int)v5 < 7038620); -> 7038620 = 0x6B669C.
# Let's inspect 0x6B6670 to 0x6B66B0
print("\n=== Memory around 0x6B6680 to 0x6B66A4 ===")
for va in range(0x6B6680, 0x6B66A8, 4):
    val = struct.unpack_from("<I", exe_data, va - 0x400000)[0]
    s = get_str(val)
    print(f"0x{va:X} : 0x{val:08X} ({repr(s)})")
