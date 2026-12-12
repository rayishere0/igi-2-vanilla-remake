# Let's inspect the entire function Config_Open in src/j/0/config.c
with open('C:/Users/R/Documents/IGI 2 DECOMPILATION STATIC SCRATCH PROJECT/igi2-decomp/src/j/0/config.c', 'r') as f:
    lines = f.readlines()

print(f"Total lines: {len(lines)}")
# Config_Open starts at line 4712 (0-based 4711) and ends at line 5744 (0-based 5743)
# Let's check lines 4710 to 4725:
for i in range(4710, 4725):
    print(f"{i+1}: {lines[i].rstrip()}")
