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

idx = exe.find(b"PatrolPathCommand\x00")
print(f"'PatrolPathCommand' at 0x{0x400000 + idx:X}")
va_s = 0x400000 + idx
for r in find_refs(va_s):
    print(f"Ref at 0x{r:X}")

# Let's inspect PatrolPathCommand_SetQTaskNote in patrolpathcommand.c
# It uses format strings or description strings in azPatrolPathCommandDesc[13][2]
# Let's search exe for where PatrolPathCommand_azPatrolPathCommandDesc is defined
# In pdb / symbols, PatrolPathCommand_azPatrolPathCommandDesc had an address:
# Let's check tools/check_6cc56c.py or search git log for PatrolPathCommand_azPatrolPathCommandDesc
