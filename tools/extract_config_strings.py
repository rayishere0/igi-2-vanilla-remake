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

def va_to_file_offset(va):
    for name, s_va, vsize, roff, rsize in sections:
        if s_va <= va < s_va + vsize:
            return roff + (va - s_va)
    return None

def file_offset_to_va(foff):
    for name, s_va, vsize, roff, rsize in sections:
        if roff <= foff < roff + rsize:
            return s_va + (foff - roff)
    return None

print("=== Search for GameOptions ===")
for m in re.finditer(rb'GameOptions[a-zA-Z0-9_]*', data):
    foff = m.start()
    va = file_offset_to_va(foff)
    print(f"FileOff={hex(foff)}, VA={hex(va) if va else 'None'}: {m.group().decode('latin1')}")

print("\n=== Search for Config_Open in .text ===")
# In config.c, Config_Open calls Symbol_Register with Config_zGameOptionsStart
# Let's find references to the string addresses or examine Config_Open at its retail VA.
# What is VA of Config_Open?
# Let's search for the symbol or disassemble around where Symbol_Register is called with GameOptions
