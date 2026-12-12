import struct
import re

with open('C:/Users/R/Documents/IGI 2 DECOMPILATION STATIC SCRATCH PROJECT/IGI 2 - Covert Strike/igi2.exe', 'rb') as f:
    data = f.read()

e_lfanew = struct.unpack_from('<I', data, 0x3c)[0]
num_sections = struct.unpack_from('<H', data, e_lfanew + 6)[0]
opt_hdr_size = struct.unpack_from('<H', data, e_lfanew + 20)[0]
opt_hdr_offset = e_lfanew + 24
image_base = struct.unpack_from('<I', data, opt_hdr_offset + 28)[0]
sec_offset = opt_hdr_offset + opt_hdr_size
sections = []
for i in range(num_sections):
    sec = data[sec_offset + i*40 : sec_offset + (i+1)*40]
    name = sec[:8].rstrip(b'\x00').decode('latin1')
    vsize, rva, rsize, roff = struct.unpack_from('<IIII', sec, 8)
    sections.append((name, image_base + rva, vsize, roff, rsize))

def file_offset_to_va(foff):
    for name, s_va, vsize, roff, rsize in sections:
        if roff <= foff < roff + rsize:
            return s_va + (foff - roff)
    return None

print("Searching for GOStart:")
for m in re.finditer(rb'GOStart\x00', data):
    foff = m.start()
    va = file_offset_to_va(foff)
    print(f"GOStart at foff={hex(foff)}, va={hex(va)}")
    # dump strings around here
    chunk = data[foff-64:foff+200]
    for s in chunk.split(b'\x00'):
        if s:
            print("  ", s)
