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

# 1. ComputerMenu_azSpriteHilight: search for COMPUTER:
idx = 0
comp_ptrs = []
while True:
    idx = exe.find(b"COMPUTER:", idx)
    if idx == -1 or idx > 0x300000: break
    va = 0x400000 + idx
    # find pointers to va in data
    for r in find_refs(va):
        if 0x680000 <= r < 0x6E0000:
            comp_ptrs.append((r, get_str(va)))
    idx += 1
print(f"Computer pointers in data: {len(comp_ptrs)}")
comp_ptrs.sort()
for r, s in comp_ptrs[:25]:
    print(f"  0x{r:X} : {s}")

# 2. GfxOptions_apzDetail and TextureDetail
# In gfxoptions.c: search for "Detail" or "Texture"
for target in [b"GFX_DETAIL_LOW\x00", b"Low\x00", b"High\x00"]:
    idx = exe.find(target)
    if idx != -1:
        va = 0x400000 + idx
        for r in find_refs(va):
            if 0x680000 <= r < 0x6E0000:
                print(f"Detail ref at 0x{r:X} to {get_str(va)}")

# 3. IntroScreen movies
for target in [b"codemasters", b"innerloop", b"intro"]:
    idx = 0
    while True:
        idx = exe.find(target, idx)
        if idx == -1 or idx > 0x300000: break
        va = 0x400000 + idx
        s = get_str(va)
        if s and (".bik" in s.lower() or ".avi" in s.lower() or ".mpg" in s.lower() or ".jpg" in s.lower()):
            for r in find_refs(va):
                if 0x680000 <= r < 0x6E0000:
                    print(f"Movie ref at 0x{r:X} to {s}")
        idx += 1

# 4. WeaponType_apzFireTypeParameterNames
for target in [b"Primary Fire TaskType\x00", b"Primary Parameters\x00"]:
    idx = exe.find(target)
    if idx != -1:
        va = 0x400000 + idx
        for r in find_refs(va):
            if 0x680000 <= r < 0x6E0000:
                print(f"WeaponType param ref at 0x{r:X} to {get_str(va)}")
