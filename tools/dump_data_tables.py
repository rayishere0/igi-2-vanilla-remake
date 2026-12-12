import struct

exe_path = r"C:\Users\R\Documents\IGI 2 DECOMPILATION STATIC SCRATCH PROJECT\IGI 2 - Covert Strike\igi2.exe"
with open(exe_path, "rb") as f:
    data = f.read()

# PE sections
e_lfanew = struct.unpack_from("<I", data, 0x3c)[0]
num_sections = struct.unpack_from("<H", data, e_lfanew + 6)[0]
opt_hdr_size = struct.unpack_from("<H", data, e_lfanew + 20)[0]
sec_hdr_start = e_lfanew + 24 + opt_hdr_size

def get_str(va):
    off = va - 0x400000
    if 0 <= off < len(data):
        end = data.find(b"\x00", off)
        if end != -1 and 1 <= end - off < 128:
            s = data[off:end]
            if all(32 <= b < 127 for b in s):
                return s.decode("latin1")
    return None

data_sec = None
for i in range(num_sections):
    sec = data[sec_hdr_start + i*40 : sec_hdr_start + (i+1)*40]
    name = sec[:8].strip(b"\x00").decode("latin1")
    vsize, va, rsize, rptr = struct.unpack_from("<IIII", sec, 8)
    if name == ".data":
        data_sec = (va, vsize, rptr, rsize)
        print(f"Section .data: VA=0x{va:x}, VSize=0x{vsize:x}, FileOffset=0x{rptr:x}")

if data_sec:
    va_base, vsize, rptr, rsize = data_sec
    # scan for arrays of string pointers
    pos = rptr
    while pos < rptr + rsize - 8:
        # Check if consecutive DWORDs are valid string pointers
        streak = []
        p = pos
        while p < rptr + rsize - 4:
            val = struct.unpack_from("<I", data, p)[0]
            s = get_str(val)
            if s is not None:
                streak.append((val, s))
                p += 4
            else:
                break
        if len(streak) >= 2:
            table_va = 0x400000 + va_base + (pos - rptr)
            print(f"\n--- String Table at VA 0x{table_va:08x} (count={len(streak)}) ---")
            for idx, (sva, s) in enumerate(streak):
                print(f'    [{idx}] = "{s}" (0x{sva:08x})')
            pos = p
        else:
            pos += 4
