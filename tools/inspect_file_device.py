import struct

exe_path = r"C:\Users\R\Documents\IGI 2 DECOMPILATION STATIC SCRATCH PROJECT\IGI 2 - Covert Strike\igi2.exe"
with open(exe_path, "rb") as f:
    data = f.read()

e_lfanew = struct.unpack_from("<I", data, 0x3C)[0]
opt_hdr_offset = e_lfanew + 24
image_base = struct.unpack_from("<I", data, opt_hdr_offset + 28)[0]
opt_hdr_size = struct.unpack_from("<H", data, e_lfanew + 20)[0]
section_tbl_offset = opt_hdr_offset + opt_hdr_size
num_sections = struct.unpack_from("<H", data, e_lfanew + 6)[0]

sections = []
for i in range(num_sections):
    sec = data[section_tbl_offset + i*40 : section_tbl_offset + (i+1)*40]
    name = sec[:8].rstrip(b"\x00").decode("latin1")
    vsize, vaddr, raw_size, raw_offset = struct.unpack_from("<IIII", sec, 8)
    sections.append((name, vaddr, vsize, raw_offset, raw_size))

def va_to_file_offset(va):
    rva = va - image_base
    for name, vaddr, vsize, raw_offset, raw_size in sections:
        if vaddr <= rva < vaddr + vsize:
            return raw_offset + (rva - vaddr)
    return None

def read_str(va):
    off = va_to_file_offset(va)
    if off is None: return None
    end = data.find(b"\x00", off)
    return data[off:end].decode("latin1", errors="replace")

# Print code around 0x52ec72
off = va_to_file_offset(0x52ec60)
for k in range(0, 40):
    val = struct.unpack_from("<I", data, off+k)[0]
    s = read_str(val)
    if s:
        print(f"Around 0x52ec60 +{k}: string {hex(val)} \"{s}\"")
