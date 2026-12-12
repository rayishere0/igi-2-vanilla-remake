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

start = 0x484FB0 - 0x400000
code = exe[start : start + 64]
print("=== Code after File_RegisterAlias ===")
for i in range(len(code)):
    print(f"{code[i]:02X}", end=" ")
print()

# Look for addresses (rep movsd: mov esi, ...; mov edi, ...; mov ecx, 21)
# B9 15 00 00 00 (mov ecx, 21)
# BE xx xx xx xx (mov esi, ...)
# BF xx xx xx xx (mov edi, ...)
for pos in range(0, len(code)-4):
    val = struct.unpack_from("<I", code, pos)[0]
    if 0x680000 <= val < 0x6E0000 or 0x700000 <= val < 0x800000:
        print(f"offset +{pos}: 0x{val:X} ({repr(get_str(val))})")
