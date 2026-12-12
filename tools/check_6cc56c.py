import struct

exe_path = r"C:\Users\R\Documents\IGI 2 DECOMPILATION STATIC SCRATCH PROJECT\IGI 2 - Covert Strike\igi2.exe"
with open(exe_path, "rb") as f:
    data = f.read()

# Let's inspect 0x6cc56c in data (offset 0x2cc56c)
off = 0x2cc56c
ptrs = struct.unpack_from("<13I", data, off)
print("Pointers at 0x6cc56c:")
for i, p in enumerate(ptrs):
    s_off = p - 0x400000
    s_end = data.find(b"\x00", s_off)
    print(f'    "{data[s_off:s_end].decode("latin1")}", // [{i}] (va=0x{p:08x})')
