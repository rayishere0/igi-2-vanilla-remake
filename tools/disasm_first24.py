import struct

with open('C:/Users/R/Documents/IGI 2 DECOMPILATION STATIC SCRATCH PROJECT/IGI 2 - Covert Strike/igi2.exe', 'rb') as f:
    exe = f.read()

def read_str_at_va(ptr):
    if 0x68a000 <= ptr < 0x68a000 + 0x39000:
        foff = ptr - 0x68a000 + 0x28a000
        return exe[foff:foff+100].split(b'\x00')[0].decode('latin1', 'replace')
    if 0x6c3000 <= ptr < 0x6c3000 + 0x12000:
        foff = ptr - 0x6c3000 + 0x2c3000
        return exe[foff:foff+100].split(b'\x00')[0].decode('latin1', 'replace')
    return f'<{hex(ptr)}>'

foff_start = 0x4281d0 - 0x400000
foff_end = 0x428480 - 0x400000
code = exe[foff_start:foff_end]

# Disassemble all pushes and movs
pos = 0
while pos < len(code):
    cur_va = 0x4281d0 + pos
    b = code[pos]
    if b == 0x68:
        val = struct.unpack_from('<I', code, pos+1)[0]
        pos += 5
        s = f" (\"{read_str_at_va(val)}\")" if (0x68a000 <= val < 0x6d0000) else ""
        print(f"{hex(cur_va)}: push {hex(val)}{s}")
    elif b == 0xa1: # mov eax, [addr]
        addr = struct.unpack_from('<I', code, pos+1)[0]
        pos += 5
        print(f"{hex(cur_va)}: mov eax, [{hex(addr)}]")
    elif b == 0x8b and pos+1 < len(code): # mov reg, [addr] or reg, reg
        # let's just step 1
        pos += 1
    elif b == 0xe8:
        rel = struct.unpack_from('<i', code, pos+1)[0]
        pos += 5
        print(f"{hex(cur_va)}: call {hex(cur_va + 5 + rel)}")
    else:
        pos += 1
