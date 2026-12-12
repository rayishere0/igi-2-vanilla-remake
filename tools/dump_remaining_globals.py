import struct

exe_path = r"C:\Users\R\Documents\IGI 2 DECOMPILATION STATIC SCRATCH PROJECT\IGI 2 - Covert Strike\igi2.exe"
with open(exe_path, "rb") as f:
    exe_data = f.read()

def va_to_off(va):
    return va - 0x400000

def get_str(va):
    off = va_to_off(va)
    if 0 <= off < len(exe_data):
        end = exe_data.find(b"\x00", off)
        return exe_data[off:end].decode("latin1", errors="replace")
    return None

# 1. PatrolPath_azCommandNames at 0x6CC56C
print("=== PatrolPath_azCommandNames (0x6CC56C) ===")
ptrs = struct.unpack_from("<13I", exe_data, va_to_off(0x6CC56C))
for i, p in enumerate(ptrs):
    print(f'    "{get_str(p)}",  // [{i}] (VA: {hex(p)})')

# 2. PatrolPathCommand_azPatrolPathCommandDesc
# In igi2_globals: extern igi2_g_PatrolPathCommand_azPatrolPathCommandDesc PatrolPathCommand_azPatrolPathCommandDesc;
# Let's search for its type or find references in decompiled code
# In patrolpathcommand.c: PatrolPathCommand_azPatrolPathCommandDesc[(int)ptPrev + 1][1]
# So it's a 2D array [N][2] of const char* !
# Let's search exe for strings like "%s" or strings used in patrolpathcommand
# Or search for symbol PatrolPathCommand_azPatrolPathCommandDesc address in retail exe
# Let's find pointers around 0x6CC56C or search for specific format strings:
# Wait! In patrolpathcommand.c:
# sprintf(zTempString, PatrolPathCommand_azPatrolPathCommandDesc[(int)ptPrev + 1][1], ptQTask[1].tQTaskChildren.ptHead);
# Let's search exe for "%s" pointers array:
# Let's check right after 0x6CC56C + 13*4 = 0x6CC5A0!
print("\n=== Data at 0x6CC5A0 (right after PatrolPath_azCommandNames) ===")
for i in range(16):
    va = 0x6CC5A0 + i*8
    p0, p1 = struct.unpack_from("<II", exe_data, va_to_off(va))
    s0 = get_str(p0)
    s1 = get_str(p1)
    print(f"[{i}] {hex(va)}: ({hex(p0)}: {repr(s0)}, {hex(p1)}: {repr(s1)})")

# 3. Door_azSoundName
# Let's search for "Door" sound strings or search for Door_azSoundName in retail exe
print("\n=== Searching for Door_azSoundName ===")
# Let's search exe for door sounds, e.g. "door_open", "door", etc.
for match in [b"DOOR", b"door"]:
    idx = 0
    while True:
        idx = exe_data.find(match, idx)
        if idx == -1 or idx > 0x300000: break
        # check if it looks like a sound name
        end = exe_data.find(b"\x00", idx)
        s = exe_data[idx:end].decode("latin1", errors="replace")
        if "sound" in s.lower() or "door" in s.lower() or "open" in s.lower() or "close" in s.lower():
            va = 0x400000 + idx
            # see if there's a pointer to va in data section
            pass
        idx += 1

# Let's find Door_azSoundName address by searching for door.c or function Door_Open
# In door.c, where is Door_azSoundName used?
