import re
import os

j_c_path = r"C:\Users\R\Documents\IGI 2 DECOMPILATION STATIC SCRATCH PROJECT\igi2-decomp\src\j\j.c"
with open(j_c_path, "r") as f:
    lines = f.readlines()

calls = []
for line in lines[:248]:
    line = line.strip()
    m = re.match(r"^([A-Za-z0-9_]+)\s*\(\s*\);", line)
    if m:
        calls.append(m.group(1))

# Find definitions of these functions in src/
src_dir = r"C:\Users\R\Documents\IGI 2 DECOMPILATION STATIC SCRATCH PROJECT\igi2-decomp\src"

def_files = {}
for root, dirs, files in os.walk(src_dir):
    for fn in files:
        if fn.endswith(".c"):
            p = os.path.join(root, fn)
            with open(p, "r", encoding="latin1") as f:
                content = f.read()
            for c in calls:
                pattern = r"\b" + c + r"\s*\([^)]*\)\s*\{"
                if re.search(pattern, content):
                    def_files[c] = (p, content)

print(f"Found definitions for {len(def_files)} / {len(calls)} functions.")

# Now for each, check if it contains File_Load, File_New, fopen, Script_New, Resource_IsLoaded, etc.
for c in calls:
    if c in def_files:
        path, text = def_files[c]
        # find the function body
        start = text.find(c)
        # scan for file ops in function body (rough estimate)
        body = text[start:start+10000]
        # check keywords
        keywords = ["File_Load", "File_New", "fopen", "Script_New", "Resource_IsLoadedInternal", "Resource_ParseFile"]
        found = [k for k in keywords if k in body]
        if found:
            print(f"Function {c} in {os.path.basename(path)} has: {found}")
    else:
        print(f"Function {c} NOT FOUND!")
