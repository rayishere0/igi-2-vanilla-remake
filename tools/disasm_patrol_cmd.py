import struct

exe_path = r"C:\Users\R\Documents\IGI 2 DECOMPILATION STATIC SCRATCH PROJECT\IGI 2 - Covert Strike\igi2.exe"
with open(exe_path, "rb") as f:
    exe = f.read()

def get_str(va):
    off = va - 0x400000
    if 0 <= off < len(exe):
        end = exe.find(b"\x00", off)
        if end != -1:
            return exe[off:end].decode("latin1", errors="replace")
    return None

start_va = 0x52C400
end_va = 0x52C720
code = exe[start_va - 0x400000 : end_va - 0x400000]

print("=== Disasm 0x52C400 to 0x52C720 ===")
pos = 0
while pos < len(code) - 4:
    va = start_va + pos
    b = code[pos]
    if b in (0xBE, 0xBF, 0xB8, 0xB9, 0xBA, 0xBB):
        imm = struct.unpack_from("<I", code, pos+1)[0]
        s = get_str(imm)
        reg = ['eax','ecx','edx','ebx','esp','ebp','esi','edi'][b-0xB8]
        print(f"0x{va:X}: mov {reg}, 0x{imm:X} ({repr(s)})")
        pos += 5
    elif b == 0x8D and code[pos+1] in (0x04, 0x05, 0x0D, 0x14, 0x15, 0x1D, 0x34, 0x35):
        # lea
        pos += 2
    elif b == 0x68:
        imm = struct.unpack_from("<I", code, pos+1)[0]
        s = get_str(imm)
        print(f"0x{va:X}: push 0x{imm:X} ({repr(s)})")
        pos += 5
    elif b == 0x8B and (code[pos+1] & 0xC7) == 0x05: # mov reg, [disp32]
        imm = struct.unpack_from("<I", code, pos+2)[0]
        s = get_str(imm)
        print(f"0x{va:X}: mov reg, [0x{imm:X}] ({repr(s)})")
        pos += 6
    else:
        pos += 1
