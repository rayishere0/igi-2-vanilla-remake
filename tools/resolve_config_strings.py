import struct
import re

with open('C:/Users/R/Documents/IGI 2 DECOMPILATION STATIC SCRATCH PROJECT/IGI 2 - Covert Strike/igi2.exe', 'rb') as f:
    data = f.read()

def read_str_at_va(ptr):
    # .rdata VA=0x68a000, FileOff=0x28a000
    if 0x68a000 <= ptr < 0x68a000 + 0x39000:
        foff = ptr - 0x68a000 + 0x28a000
        raw = data[foff:foff+100]
        return raw.split(b'\x00')[0].decode('latin1', 'replace')
    # .data VA=0x6c3000, FileOff=0x2c3000
    if 0x6c3000 <= ptr < 0x6c3000 + 0x12000:
        foff = ptr - 0x6c3000 + 0x2c3000
        raw = data[foff:foff+100]
        return raw.split(b'\x00')[0].decode('latin1', 'replace')
    return f'<unknown va {hex(ptr)}>'

# Calculate address for &g_zFileName.atPictureResources[idx].zResourceFilename[suboff]
# g_zFileName = 0x69ee6c
# atPictureResources offset = 7484 = 0x1d3c
# sizeof(PictureResource_s) = 68
# offset of zResourceFilename in PictureResource_s = 4 (let's verify)

# Let's inspect bytes in igi2.exe from 0x69ee6c + 7484 = 0x6a0ba8 onwards!
base_va = 0x69ee6c + 7484
print(f"Base VA of atPictureResources: {hex(base_va)}")

# Let's extract lines from config.c
with open('C:/Users/R/Documents/IGI 2 DECOMPILATION STATIC SCRATCH PROJECT/igi2-decomp/src/j/0/config.c', 'r') as f:
    lines = f.readlines()

for lineno, line in enumerate(lines[4750:5650], start=4751):
    m = re.search(r'g_zFileName\.atPictureResources\[(\d+)\]\.zResourceFilename\[(\d+)\]', line)
    if m:
        idx = int(m.group(1))
        suboff = int(m.group(2))
        # Wait, in PictureResource_s, what is offset of zResourceFilename?
        # Let's find offset of zResourceFilename in PictureResource_s:
        # In retail 32-bit: struct PictureResource_s has zResourceFilename at offset 4 (or 0)
        # Let's check:
        va = 0x69ee6c + 7484 + idx * 68 + 4 + suboff
        s = read_str_at_va(va)
        print(f"L{lineno}: [{idx}][{suboff}] -> VA={hex(va)}: \"{s}\"")
