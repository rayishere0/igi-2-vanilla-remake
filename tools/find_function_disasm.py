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

def find_refs(target_va):
    target_bytes = struct.pack("<I", target_va)
    refs = []
    idx = 0
    while True:
        idx = exe.find(target_bytes, idx)
        if idx == -1: break
        refs.append(0x400000 + idx)
        idx += 1
    return refs

# 1. Door_Open
# Search for ref to "Delta scale factor" (VA = 0x6B73BC)
refs = find_refs(0x6B73BC)
print("=== Door_Open references to 'Delta scale factor' ===")
for r in refs:
    print(f"Ref at 0x{r:X}")
    # print instructions around r
    start = max(0, r - 0x400000 - 32)
    end = min(len(exe), r - 0x400000 + 128)
    code = exe[start:end]
    for pos in range(0, len(code)-4):
        va = 0x400000 + start + pos
        b = code[pos]
        if b in (0xBE, 0xBF, 0xB8, 0xB9, 0xBA, 0xBB): # mov reg, imm32
            imm = struct.unpack_from("<I", code, pos+1)[0]
            print(f"  0x{va:X}: mov {['eax','ecx','edx','ebx','esp','ebp','esi','edi'][b-0xB8]}, 0x{imm:X} ({repr(get_str(imm))})")
        elif b == 0x81 and code[pos+1] in (0xFE, 0xFF, 0xF8, 0xF9, 0xFA, 0xFB): # cmp reg, imm32
            imm = struct.unpack_from("<I", code, pos+2)[0]
            print(f"  0x{va:X}: cmp reg, 0x{imm:X}")
        elif b == 0x68: # push imm32
            imm = struct.unpack_from("<I", code, pos+1)[0]
            print(f"  0x{va:X}: push 0x{imm:X} ({repr(get_str(imm))})")

# 2. Lift_Open: search for ref to "Speed inertia"
idx = exe.find(b"Speed inertia\x00")
if idx != -1:
    s_va = 0x400000 + idx
    print(f"\n=== Lift_Open ('Speed inertia' at 0x{s_va:X}) ===")
    for r in find_refs(s_va):
        print(f"Ref at 0x{r:X}")
        start = max(0, r - 0x400000 - 32)
        end = min(len(exe), r - 0x400000 + 128)
        code = exe[start:end]
        for pos in range(0, len(code)-4):
            va = 0x400000 + start + pos
            b = code[pos]
            if b in (0xBE, 0xBF, 0xB8, 0xB9, 0xBA, 0xBB):
                imm = struct.unpack_from("<I", code, pos+1)[0]
                print(f"  0x{va:X}: mov reg, 0x{imm:X} ({repr(get_str(imm))})")
            elif b == 0x81 and (code[pos+1] & 0xF8) == 0xF8:
                imm = struct.unpack_from("<I", code, pos+2)[0]
                print(f"  0x{va:X}: cmp reg, 0x{imm:X}")
            elif b == 0x68:
                imm = struct.unpack_from("<I", code, pos+1)[0]
                print(f"  0x{va:X}: push 0x{imm:X} ({repr(get_str(imm))})")

# 3. AlarmLight_Open: search for ref to "AlarmLightReflector"
idx = exe.find(b"AlarmLightReflector\x00")
if idx != -1:
    s_va = 0x400000 + idx
    print(f"\n=== AlarmLight_Open ('AlarmLightReflector' at 0x{s_va:X}) ===")
    for r in find_refs(s_va):
        print(f"Ref at 0x{r:X}")
        start = max(0, r - 0x400000 - 96)
        end = min(len(exe), r - 0x400000 + 32)
        code = exe[start:end]
        for pos in range(0, len(code)-4):
            va = 0x400000 + start + pos
            b = code[pos]
            if b in (0xBE, 0xBF, 0xB8, 0xB9, 0xBA, 0xBB):
                imm = struct.unpack_from("<I", code, pos+1)[0]
                print(f"  0x{va:X}: mov reg, 0x{imm:X} ({repr(get_str(imm))})")
            elif b == 0x81 and (code[pos+1] & 0xF8) == 0xF8:
                imm = struct.unpack_from("<I", code, pos+2)[0]
                print(f"  0x{va:X}: cmp reg, 0x{imm:X}")
            elif b == 0x68:
                imm = struct.unpack_from("<I", code, pos+1)[0]
                print(f"  0x{va:X}: push 0x{imm:X} ({repr(get_str(imm))})")

# 4. HumanAI_Open: search for ref to "LOCAL:common/ai/default.qsc"
idx = exe.find(b"LOCAL:common/ai/default.qsc\x00")
if idx != -1:
    s_va = 0x400000 + idx
    print(f"\n=== HumanAI_Open ('default.qsc' at 0x{s_va:X}) ===")
    for r in find_refs(s_va):
        print(f"Ref at 0x{r:X}")
        start = max(0, r - 0x400000 - 128)
        end = min(len(exe), r - 0x400000 + 64)
        code = exe[start:end]
        for pos in range(0, len(code)-4):
            va = 0x400000 + start + pos
            b = code[pos]
            if b in (0xBE, 0xBF, 0xB8, 0xB9, 0xBA, 0xBB):
                imm = struct.unpack_from("<I", code, pos+1)[0]
                print(f"  0x{va:X}: mov reg, 0x{imm:X} ({repr(get_str(imm))})")
            elif b == 0x81 and (code[pos+1] & 0xF8) == 0xF8:
                imm = struct.unpack_from("<I", code, pos+2)[0]
                print(f"  0x{va:X}: cmp reg, 0x{imm:X}")
            elif b == 0x68:
                imm = struct.unpack_from("<I", code, pos+1)[0]
                print(f"  0x{va:X}: push 0x{imm:X} ({repr(get_str(imm))})")
