with open('C:/Users/R/Documents/IGI 2 DECOMPILATION STATIC SCRATCH PROJECT/igi2-decomp/src/j/0/config.c', 'r') as f:
    lines = f.readlines()

with open('C:/Users/R/Documents/IGI 2 DECOMPILATION STATIC SCRATCH PROJECT/igi2-decomp/tools/clean_config_open.c', 'r') as f:
    clean_code = f.read()

# Find start of Config_Open
start_idx = None
for i, line in enumerate(lines):
    if line.strip() == 'void __cdecl Config_Open()':
        start_idx = i
        break

assert start_idx is not None, "Config_Open() not found!"

# Find end of Config_Open (right before Config_Close)
end_idx = None
for i in range(start_idx, len(lines)):
    if 'void __cdecl Config_Close()' in lines[i]:
        # step back to closing brace of Config_Open
        for j in range(i-1, start_idx, -1):
            if lines[j].strip() == '}':
                end_idx = j + 1
                break
        break

assert end_idx is not None, "End of Config_Open() not found!"
print(f"Replacing lines {start_idx+1} to {end_idx} (count {end_idx - start_idx} lines)")

new_lines = lines[:start_idx] + [clean_code + '\n'] + lines[end_idx:]

with open('C:/Users/R/Documents/IGI 2 DECOMPILATION STATIC SCRATCH PROJECT/igi2-decomp/src/j/0/config.c', 'w') as f:
    f.writelines(new_lines)

print("Replaced Config_Open in src/j/0/config.c successfully!")
