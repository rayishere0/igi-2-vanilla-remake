import struct

with open('C:/Users/R/Documents/IGI 2 DECOMPILATION STATIC SCRATCH PROJECT/IGI 2 - Covert Strike/igi2.exe', 'rb') as f:
    exe = f.read()

foff_start = 0x428470 - 0x400000
foff_end = 0x428c40 - 0x400000
code = exe[foff_start:foff_end]

for pos in range(len(code)-5):
    if code[pos] == 0xe8:
        rel = struct.unpack_from('<i', code, pos+1)[0]
        cur_va = 0x428470 + pos
        target = cur_va + 5 + rel
        print(f"Call at {hex(cur_va)} -> {hex(target)}")
