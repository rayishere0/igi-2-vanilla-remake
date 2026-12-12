import struct

with open('C:/Users/R/Documents/IGI 2 DECOMPILATION STATIC SCRATCH PROJECT/IGI 2 - Covert Strike/igi2.exe', 'rb') as f:
    exe = f.read()

# Config_Open starts somewhere before 0x428c47
# Let's find function start by searching backward for '55 8b ec' (push ebp; mov ebp, esp)
# or '81 ec' (sub esp, ...)
foff = 0x428c47 - 0x400000
for start in range(foff, foff - 0x2000, -1):
    if exe[start] == 0x55 and exe[start+1] == 0x8b and exe[start+2] == 0xec:
        print(f"Config_Open start candidate: VA={hex(0x400000 + start)}")
        break

# Let's dump all memory addresses loaded in Config_Open from start to 0x42a000
# Look at instructions: mov reg, [addr] or mov reg, addr or push addr
start_foff = start
end_foff = 0x42a000 - 0x400000
code = exe[start_foff:end_foff]

# Let's print out disassembled instructions or key references
# Let's write a small decoder for pushes and movs of 32-bit addresses
pos = 0
while pos < len(code):
    cur_va = 0x400000 + start_foff + pos
    b = code[pos]
    if b == 0x68: # push imm32
        imm = struct.unpack_from('<I', code, pos+1)[0]
        pos += 5
        print(f"{hex(cur_va)}: push {hex(imm)}")
    elif b in (0xb8, 0xb9, 0xba, 0xbb, 0xbc, 0xbd, 0xbe, 0xbf): # mov reg, imm32
        imm = struct.unpack_from('<I', code, pos+1)[0]
        reg_name = ['eax', 'ecx', 'edx', 'ebx', 'esp', 'ebp', 'esi', 'edi'][b - 0xb8]
        pos += 5
        print(f"{hex(cur_va)}: mov {reg_name}, {hex(imm)}")
    elif b == 0xc7 and pos+1 < len(code) and code[pos+1] == 0x05: # mov [addr], imm32
        addr = struct.unpack_from('<I', code, pos+2)[0]
        imm = struct.unpack_from('<I', code, pos+6)[0]
        pos += 10
        print(f"{hex(cur_va)}: mov [{hex(addr)}], {hex(imm)}")
    elif b == 0xa1: # mov eax, [addr]
        addr = struct.unpack_from('<I', code, pos+1)[0]
        pos += 5
        print(f"{hex(cur_va)}: mov eax, [{hex(addr)}]")
    elif b == 0xa3: # mov [addr], eax
        addr = struct.unpack_from('<I', code, pos+1)[0]
        pos += 5
        print(f"{hex(cur_va)}: mov [{hex(addr)}], eax")
    else:
        pos += 1
