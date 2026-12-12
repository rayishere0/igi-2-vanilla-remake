#!/usr/bin/env python3
"""Redirect all pointer globals to dedicated BSS storage and fix inlined ParameterList allocations."""

import re
from pathlib import Path

def main():
    repo_dir = Path(__file__).resolve().parent.parent

    # 1. Parse igi2_globals.h
    globals_h_path = repo_dir / "include" / "generated" / "igi2_globals.h"
    globals_text = globals_h_path.read_text(encoding="utf-8")

    type_dict = {}
    for m in re.finditer(r'typedef\s+(.+?)\s*;\s*$', globals_text, re.M):
        line = m.group(1).strip()
        name_m = re.search(r'igi2_g_(\w+)', line)
        if name_m:
            type_dict[name_m.group(1)] = line

    ptr_globals = set()
    for gname, raw_type in type_dict.items():
        if (
            bool(re.search(r'\*\s*igi2_g_', raw_type))
            or bool(re.search(r'\(\s*\*\s*igi2_g_', raw_type))
            or '*' in raw_type
            or 'ParameterEnumItemList' in raw_type
            or 'List_s' in raw_type
            or 'MemPool_s' in raw_type
            or 'ResourcePool' in raw_type
        ):
            ptr_globals.add(gname)

    print(f"Total pointer globals in igi2_globals.h: {len(ptr_globals)}")

    # 2. Update igi2_globals.android.h
    android_globals_path = repo_dir / "include" / "generated" / "igi2_globals.android.h"
    android_globals_text = android_globals_path.read_text(encoding="utf-8")

    def repl_def(m):
        name = m.group(1)
        gtype = m.group(2)
        if name in ptr_globals:
            return f"extern igi2_g_{gtype} {name};"
        return m.group(0)

    new_android_globals_text = re.sub(
        r'#define\s+(\w+)\s+\(\*\(igi2_g_(\w+)\s*\*\)IGI2_ADDR\([^)]+\)\)',
        repl_def,
        android_globals_text,
    )
    android_globals_path.write_text(new_android_globals_text, encoding="utf-8")
    print(f"Updated {android_globals_path}")

    # 3. Generate runtime/android_pointer_globals.c
    stubs_path = repo_dir / "runtime" / "android_platform_stubs.c"
    stubs_text = stubs_path.read_text(encoding="utf-8")
    already_defined = {name for name in ptr_globals if re.search(r'\b' + re.escape(name) + r'\b', stubs_text)}
    to_define = sorted([name for name in ptr_globals if name not in already_defined])

    pg_lines = [
        "/* runtime/android_pointer_globals.c -- Auto-generated dedicated BSS definitions",
        " * for LP64 pointer globals to eliminate 32-bit retail address collisions.",
        " */",
        '#include "igi2.h"',
        "",
        "#if defined(__ANDROID__) || defined(ANDROID)",
        "",
    ]
    for name in to_define:
        pg_lines.append(f"igi2_g_{name} {name};")
    pg_lines.append("")
    pg_lines.append("#endif /* __ANDROID__ */\n")

    pg_path = repo_dir / "runtime" / "android_pointer_globals.c"
    pg_path.write_text("\n".join(pg_lines), encoding="utf-8")
    print(f"Generated {pg_path} ({len(to_define)} pointer globals defined in BSS)")

    # 4. Replace inlined ParameterList_New in all src/**/*.c
    src_files = list((repo_dir / "src").rglob("*.c"))
    total_new_repl = 0
    for f in src_files:
        content = f.read_text(encoding="utf-8", errors="ignore")
        new_content, n = re.subn(
            r'\(struct\s+ParameterList_s\s*\*\)Mem_AllocFn\((\d+),\s*4\)',
            lambda m: f"ParameterList_New({(int(m.group(1)) - 12) // 20})",
            content,
        )
        if n > 0:
            total_new_repl += n
            f.write_text(new_content, encoding="utf-8")

    print(f"Replaced {total_new_repl} inlined ParameterList_New calls across src/")

if __name__ == "__main__":
    main()
