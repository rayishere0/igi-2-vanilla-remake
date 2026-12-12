import re, struct

exe_path = r"C:\Users\R\Documents\IGI 2 DECOMPILATION STATIC SCRATCH PROJECT\IGI 2 - Covert Strike\igi2.exe"
with open(exe_path, "rb") as f:
    exe_data = f.read()

android_globals_h = r"igi2-decomp/include/generated/igi2_globals.android.h"
orig_globals_h = r"igi2-decomp/include/generated/igi2_globals.h"

with open(android_globals_h, "r", encoding="utf-8") as f:
    android_content = f.read()

with open(orig_globals_h, "r", encoding="utf-8") as f:
    orig_content = f.read()

# Collect typedefs from android_globals_h: typedef <base_type> igi2_g_<name>[N];
type_defs = {}
for line in android_content.splitlines():
    m = re.match(r"typedef\s+(.*?)\s+(igi2_g_\w+)(\[[0-9]+\])?;\s*$", line)
    if m:
        base, gname, arr = m.group(1), m.group(2), m.group(3)
        type_defs[gname] = (base, arr)

# Collect macro_map from orig_globals_h
macro_map = {}
for line in orig_content.splitlines():
    m = re.match(r"#define\s+(\w+)\s+\(\*\((.*?)\s*\*\)IGI2_ADDR\((0x[0-9a-fA-F]+)\)\)", line)
    if m:
        name, typ, addr_str = m.group(1), m.group(2), m.group(3)
        macro_map[name] = (typ, int(addr_str, 16))

apg_path = r"igi2-decomp/runtime/android_pointer_globals.c"
with open(apg_path, "r", encoding="utf-8") as f:
    apg_lines = f.readlines()

def get_str(va):
    off = va - 0x400000
    if 0 <= off < len(exe_data):
        end = exe_data.find(b"\x00", off)
        if end != -1 and 0 < end - off < 256:
            s = exe_data[off:end]
            if all(32 <= b < 127 for b in s):
                return s.decode("latin1")
    return None

results = []
for line in apg_lines:
    line = line.strip()
    m = re.match(r"^(igi2_g_\w+)\s+(\w+)\s*;\s*$", line)
    if not m:
        continue
    typ_name, var_name = m.group(1), m.group(2)
    if var_name in macro_map:
        typ, va = macro_map[var_name]
        off = va - 0x400000
        if 0 <= off < len(exe_data) - 4:
            base, arr = type_defs.get(typ_name, (None, None))
            count = 1
            if arr:
                count = int(arr.strip("[]"))
            
            vals = struct.unpack_from(f"<{count}I", exe_data, off)
            if any(v != 0 for v in vals):
                strs = [get_str(v) for v in vals]
                results.append((var_name, typ_name, base, arr, count, vals, strs))

print(f"Audited {len(results)} variables with retail data:\n")
for var_name, typ_name, base, arr, count, vals, strs in results:
    if any(s is not None for s in strs):
        print(f"// {var_name}")
        print(f"{typ_name} {var_name} = {{")
        for i, s in enumerate(strs):
            if s is not None:
                print(f'    "{s}", // [{i}] (0x{vals[i]:08x})')
            else:
                print(f"    nullptr, // [{i}] (0x{vals[i]:08x})")
        print("};\n")
    else:
        print(f"// {var_name}: non-string: {[hex(v) for v in vals]}\n")
