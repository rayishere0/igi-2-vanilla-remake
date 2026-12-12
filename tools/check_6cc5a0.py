import struct

exe_path = r"C:\Users\R\Documents\IGI 2 DECOMPILATION STATIC SCRATCH PROJECT\IGI 2 - Covert Strike\igi2.exe"
with open(exe_path, "rb") as f:
    data = f.read()

off = 0x2cc5a0
ptrs = struct.unpack_from("<13I", data, off)
print("Pointers at 0x6cc5a0:")
for i, p in enumerate(ptrs):
    s_off = p - 0x400000
    if 0 <= s_off < len(data):
        s_end = data.find(b"\x00", s_off)
        print(f'    "{data[s_off:s_end].decode("latin1")}", // [{i}] (va=0x{p:08x})')
    else:
        print(f"    INVALID 0x{p:08x}")
