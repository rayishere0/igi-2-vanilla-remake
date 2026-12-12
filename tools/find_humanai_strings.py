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

# Let's search for "HUMANAI_ANIMTYPE_PRIBOY"
idx = exe.find(b"HUMANAI_ANIMTYPE_PRIBOY\x00")
if idx != -1:
    va = 0x400000 + idx
    print(f"'HUMANAI_ANIMTYPE_PRIBOY' at 0x{va:X}")
    refs = find_refs(va)
    for r in refs:
        print(f"Ref at 0x{r:X}")

# Let's search for "AITYPE_"
idx = 0
while True:
    idx = exe.find(b"AITYPE_", idx)
    if idx == -1: break
    va = 0x400000 + idx
    s = get_str(va)
    print(f"String '{s}' at 0x{va:X}")
    # find pointers to va
    for r in find_refs(va):
        if r < 0x6E0000: # in .data or .rdata
            print(f"  Pointer in data at 0x{r:X}")
    idx += 1

# Check Smoke_azDefaultTypes
idx = 0
while True:
    idx = exe.find(b"SMOKE", idx)
    if idx == -1 or idx > 0x300000: break
    va = 0x400000 + idx
    s = get_str(va)
    if s and "TYPE" in s:
        print(f"Smoke string '{s}' at 0x{va:X}")
    idx += 1
