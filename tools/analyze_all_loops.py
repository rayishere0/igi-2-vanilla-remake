import os, re, struct

exe_path = r"C:\Users\R\Documents\IGI 2 DECOMPILATION STATIC SCRATCH PROJECT\IGI 2 - Covert Strike\igi2.exe"
with open(exe_path, "rb") as f:
    exe_data = f.read()

def get_str(va):
    off = va - 0x400000
    if 0 <= off < len(exe_data):
        end = exe_data.find(b"\x00", off)
        if end != -1:
            return exe_data[off:end].decode("latin1", errors="replace")
    return None

files_to_check = [
    "src/j/0/humanai/humanai.c",
    "src/j/0/objects/glassshatter.c",
    "src/j/0/objects/door.c",
    "src/j/0/objects/elevator.c",
    "src/j/0/objects/lift.c",
    "src/j/0/objects/radio.c",
    "src/j/0/objects/alarmlight.c",
    "src/j/0/effects/smoke.c"
]

print("=== Analyzing Pointer Loops & Arrays ===")
for rel_path in files_to_check:
    full_path = os.path.join("igi2-decomp", rel_path)
    if not os.path.exists(full_path):
        print(f"File not found: {full_path}")
        continue
    with open(full_path, "r", encoding="latin1") as f:
        lines = f.readlines()
    
    print(f"\n==========================================")
    print(f"FILE: {rel_path}")
    print(f"==========================================")
    for i, line in enumerate(lines):
        # Look for while (... < 123456)
        m = re.search(r'while\s*\(\s*\([a-z_0-9\s*]+\)\s*([a-zA-Z0-9_]+)\s*<\s*(\d{6,})', line)
        if m:
            var_name = m.group(1)
            limit_val = int(m.group(2))
            print(f"\nLine {i+1}: loop on {var_name} < {limit_val} (0x{limit_val:X})")
            start_l = max(0, i - 15)
            end_l = min(len(lines), i + 3)
            for j in range(start_l, end_l):
                print(f"  {j+1}: {lines[j].rstrip()}")
            
            # Check if limit_val is within exe_data
            if limit_val - 0x400000 < len(exe_data):
                for count in range(1, 16):
                    start_va = limit_val - count * 4
                    if start_va - 0x400000 < 0: break
                    ptrs = struct.unpack_from(f"<{count}I", exe_data, start_va - 0x400000)
                    strs = [get_str(p) for p in ptrs]
                    if all(s is not None and len(s) > 0 for s in strs):
                        print(f"    String array of {count} items ending at 0x{limit_val:X} (start 0x{start_va:X}):")
                        for k, s in enumerate(strs):
                            print(f"      [{k}] = \"{s}\" (VA 0x{ptrs[k]:X})")
                        break
            else:
                print(f"    Limit 0x{limit_val:X} is in BSS (not in file).")
