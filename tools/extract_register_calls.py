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

foff_start = 0x428130 - 0x400000
foff_end = 0x428c50 - 0x400000
code = exe[foff_start:foff_end]

pos = 0
last_str = None
last_func = None
calls = []
while pos < len(code):
    b = code[pos]
    if b == 0xbb: # mov ebx, imm32
        str_va = struct.unpack_from('<I', code, pos+1)[0]
        last_str = str_va
        pos += 5
    elif b == 0x68: # push imm32
        imm = struct.unpack_from('<I', code, pos+1)[0]
        # if imm looks like a code address:
        if 0x400000 <= imm <= 0x600000:
            last_func = imm
        pos += 5
    elif b == 0xe8: # call
        rel = struct.unpack_from('<i', code, pos+1)[0]
        target = 0x428130 + pos + 5 + rel
        if target == 0x57ae00: # Symbol_Register
            calls.append((last_str, last_func, 0x428130 + pos))
            last_str = None
            last_func = None
        pos += 5
    else:
        pos += 1

print(f"Total Symbol_Register calls: {len(calls)}")
for i, (s_va, f_va, call_va) in enumerate(calls):
    s_name = read_str_at_va(s_va) if s_va else "None"
    print(f"[{i:02d}] call={hex(call_va)}: str={hex(s_va) if s_va else 'None'} (\"{s_name}\"), func={hex(f_va) if f_va else 'None'}")
