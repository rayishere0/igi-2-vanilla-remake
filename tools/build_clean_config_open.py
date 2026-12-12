import re

# Read config.c
with open('C:/Users/R/Documents/IGI 2 DECOMPILATION STATIC SCRATCH PROJECT/igi2-decomp/src/j/0/config.c', 'r') as f:
    text = f.read()

# Let's extract the string names from extract_register_calls.py output
import subprocess
lines = subprocess.check_output(['python', 'C:/Users/R/Documents/IGI 2 DECOMPILATION STATIC SCRATCH PROJECT/igi2-decomp/tools/extract_register_calls.py']).decode('latin1').splitlines()

names = []
for line in lines:
    if line.startswith('[') and '("' in line:
        # extract string between (" and ")
        s = line.split('("')[1].split('")')[0]
        names.append(s)

print(f"Extracted {len(names)} names:")
for i, n in enumerate(names):
    print(f"  {i}: {n}")
