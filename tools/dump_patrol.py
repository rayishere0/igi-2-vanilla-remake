import struct

exe_path = r"C:\Users\R\Documents\IGI 2 DECOMPILATION STATIC SCRATCH PROJECT\IGI 2 - Covert Strike\igi2.exe"
with open(exe_path, "rb") as f:
    data = f.read()

# Let's find PATROLPATHCOMMAND_NONE
idx = data.find(b"PATROLPATHCOMMAND_NONE\x00")
print("PATROLPATHCOMMAND_NONE at offset:", hex(idx), "va:", hex(0x400000 + idx))
va_none = 0x400000 + idx

# Search data for pointer to va_none
for i in range(0, len(data)-52, 4):
    v = struct.unpack_from("<I", data, i)[0]
    if v == va_none:
        print(f"Found pointer at offset {hex(i)}, va: {hex(0x400000 + i)}")
        ptrs = struct.unpack_from("<13I", data, i)
        for j, p in enumerate(ptrs):
            s_off = p - 0x400000
            if 0 <= s_off < len(data):
                s_end = data.find(b"\x00", s_off)
                print(f'    "{data[s_off:s_end].decode("latin1")}",')
            else:
                print(f"    INVALID PTR {hex(p)}")
