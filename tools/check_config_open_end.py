with open('C:/Users/R/Documents/IGI 2 DECOMPILATION STATIC SCRATCH PROJECT/igi2-decomp/src/j/0/config.c', 'r') as f:
    lines = f.readlines()

for i in range(5734, 5755):
    print(f"{i+1}: {lines[i].rstrip()}")
