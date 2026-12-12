import struct

with open('C:/Users/R/Documents/IGI 2 DECOMPILATION STATIC SCRATCH PROJECT/IGI 2 - Covert Strike/igi2.exe', 'rb') as f:
    data = f.read()

def read_str_at_va(ptr):
    # .rdata VA=0x68a000, FileOff=0x28a000
    if 0x68a000 <= ptr < 0x68a000 + 0x39000:
        foff = ptr - 0x68a000 + 0x28a000
        raw = data[foff:foff+100]
        return raw.split(b'\x00')[0].decode('latin1', 'replace')
    return f'<non-rdata va {hex(ptr)}>'

# .data VA=0x6c3000, FileOff=0x2c3000
# 0x6c7f94 is in .data
foff = 0x6c7f94 - 0x6c3000 + 0x2c3000
print(f"Table around 0x6c7f94 (foff {hex(foff)}):")
for i in range(-5, 30):
    cur_foff = foff + i*4
    cur_va = 0x6c7f94 + i*4
    ptr = struct.unpack_from('<I', data, cur_foff)[0]
    s = read_str_at_va(ptr)
    print(f"{hex(cur_va)} (foff {hex(cur_foff)}): ptr={hex(ptr)} -> \"{s}\"")
