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

start_va = 0x52C550
code = exe[start_va - 0x400000 : 0x52C630 - 0x400000]

print("=== Bytes around 0x52C550 ===")
for pos in range(0, len(code)-4):
    va = start_va + pos
    # check for addresses in .data / .rdata (0x680000 to 0x6E0000)
    val = struct.unpack_from("<I", code, pos)[0]
    if 0x680000 <= val < 0x6E0000:
        s = get_str(val)
        print(f"0x{va:X}: address 0x{val:X} ({repr(s)}) (bytes: {code[pos-2:pos+4].hex()})")
