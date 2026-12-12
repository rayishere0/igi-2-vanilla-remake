#!/usr/bin/env python3
"""Generate the Android ARM64 view of the retail PDB types.

The input is the pristine, generated include/generated/igi2_types.h.  The output is
include/generated/igi2_types.android.h, which is the only file this script ever writes.

What it does:
  1. Lets Bionic own the C-library types (FILE, time_t, clock_t, size_t, jmp_buf, ...)
     instead of re-emitting the 32-bit MSVC definitions from the PDB.
  2. Lets the hand-written include/platform_types.h own the Windows types it defines
     (SCODE, ULONG, WPARAM, EXCEPTION_RECORD), avoiding duplicate typedefs.
  3. Classifies Windows fixed-width and pointer-sized types for LP64.
  4. Defines struct _D3DVECTOR before the D3D8 structures that embed it.
  5. Drops the layout checks that assert the 32-bit Windows ABI.  A 64-bit build has
     8-byte pointers, so those offsets cannot hold.  The pointer-free _D3DCAPS8 check
     is kept because that layout is identical on ARM64.
"""

import argparse
import hashlib
import re
import sys
from pathlib import Path

# Types Bionic owns.  They are removed from the generated header and come from the
# C library headers included below.
BIONIC_TYPEDEF_NAMES = {
    'FILE', '_iobuf', 'clock_t', 'time_t', 'off_t', 'size_t', 'ssize_t',
    'ptrdiff_t', 'intptr_t', 'uintptr_t', 'jmp_buf', 'fpos_t',
    'wchar_t', 'wint_t', 'mbstate_t', 'locale_t', 'sig_atomic_t',
    'pthread_t', 'pthread_attr_t', 'pthread_mutex_t', 'pthread_mutexattr_t',
    'pthread_cond_t', 'pthread_condattr_t', 'pthread_key_t', 'pthread_once_t',
    'pthread_rwlock_t', 'pthread_rwlockattr_t', 'pthread_spinlock_t',
    'int8_t', 'uint8_t', 'int16_t', 'uint16_t', 'int32_t', 'uint32_t',
    'int64_t', 'uint64_t', 'int_least8_t', 'uint_least8_t',
    'int_least16_t', 'uint_least16_t', 'int_least32_t', 'uint_least32_t',
    'int_least64_t', 'uint_least64_t', 'int_fast8_t', 'uint_fast8_t',
    'int_fast16_t', 'uint_fast16_t', 'int_fast32_t', 'uint_fast32_t',
    'int_fast64_t', 'uint_fast64_t', 'intmax_t', 'uintmax_t',
}

# Windows types platform_types.h owns (it is included through decomp_system.h).
PLATFORM_TYPEDEF_NAMES = {
    'SCODE', 'ULONG', 'WPARAM', 'EXCEPTION_RECORD',
}

BIONIC_INCLUDES = """#include "decomp_system.h"
#include <stdio.h>
#include <time.h>
#include <sys/types.h>
#include <stddef.h>
#include <stdint.h>
#include <setjmp.h>
#include <sys/socket.h>
#include <netinet/in.h>

/* D3D8 system type.  It has to be complete before _D3DLIGHT8 embeds it by value. */
struct _D3DVECTOR {
    float x;
    float y;
    float z;
};
"""


def remove_simple_typedefs(text: str, names: set[str]) -> tuple[str, list[tuple[str, int]]]:
    """Remove one-line `typedef ... NAME;` declarations for the given declared names.

    The pattern only matches declarations without braces, so struct bodies are left
    alone.  It matches the declared identifier (which may be followed by an array
    bound), not a type name that merely appears on the right-hand side.
    """
    removed: list[tuple[str, int]] = []
    for name in sorted(names):
        pattern = re.compile(
            rf'^typedef\s+[^;\n{{}}]*\b{re.escape(name)}\s*(?:\[[^\]\n]*\])?\s*;\s*$',
            re.MULTILINE,
        )
        text, count = pattern.subn('', text)
        if count:
            removed.append((name, count))
    return text, removed


def transform(text: str) -> tuple[str, dict]:
    stats: dict = {}

    text, removed = remove_simple_typedefs(
        text, BIONIC_TYPEDEF_NAMES | PLATFORM_TYPEDEF_NAMES
    )
    stats['removed_typedefs'] = removed

    # Put the Bionic includes and _D3DVECTOR definition where decomp_system.h is
    # included, i.e. before every generated declaration.
    marker = '#include "decomp_system.h"'
    if marker not in text:
        raise SystemExit('input does not contain #include "decomp_system.h"')
    text = text.replace(marker, BIONIC_INCLUDES, 1)

    # LP64/LLP64 classification.  Longest spellings first so nothing is substituted
    # twice (e.g. "unsigned long" -> uint32_t must not become "uint32_t int32_t").
    replacements = [
        (r'\bunsigned\s+__int64\b', 'uint64_t'),
        (r'\b__int64\b', 'int64_t'),
        (r'\bunsigned\s+long\s+long\b', 'uint64_t'),
        (r'\blong\s+long\b', 'int64_t'),
        (r'\bunsigned\s+long\b', 'uint32_t'),
        (r'\blong\s+double\b', 'double'),
        (r'\blong\b', 'int32_t'),
        (r'\bstruct\s+_iobuf\s*\*', 'FILE *'),
        (r'\bstruct\s+_iobuf\b', 'FILE'),
        (r'\b__cdecl\b', ''),
        (r'\b__stdcall\b', ''),
        (r'\b__fastcall\b', ''),
        (r'\b__thiscall\b', ''),
    ]
    for pattern, replacement in replacements:
        text = re.sub(pattern, replacement, text)

    # The old transform tried to remove this include; make sure it is gone and that
    # no MSVC intrinsic header is pulled into the Android build.
    text = re.sub(r'^#include\s*[<"]intrin\.h[>"]\s*$\n?', '', text,
                  flags=re.MULTILINE)

    # Layout checks: keep only the pointer-free D3D8 caps layout, which is the same
    # on ARM64.  Every other check encodes 32-bit Windows pointer sizes.
    lines = text.splitlines(keepends=True)
    out: list[str] = []
    dropped_asserts = 0
    note_added = False
    kept_asserts = 0
    for line in lines:
        if re.match(r'^\s*_Static_assert\b', line):
            if '_D3DCAPS8' in line:
                out.append(line)
                kept_asserts += 1
            else:
                dropped_asserts += 1
                if not note_added:
                    out.append(
                        '/* Layout checks removed on Android: 64-bit pointers make the\n'
                        '   32-bit Windows offsets invalid.  The _D3DCAPS8 checks remain. */\n'
                    )
                    note_added = True
            continue
        out.append(line)
    text = ''.join(out)
    stats['dropped_asserts'] = dropped_asserts
    stats['kept_asserts'] = kept_asserts

    return text, stats


def main() -> int:
    parser = argparse.ArgumentParser(
        description='Generate the Android ARM64 type header from the pristine PDB header.'
    )
    parser.add_argument('--input', default='include/generated/igi2_types.h')
    parser.add_argument('--output', default='include/generated/igi2_types.android.h')
    parser.add_argument('--check', action='store_true',
                        help='verify the output is up to date without writing it')
    args = parser.parse_args()

    input_path = Path(args.input).resolve()
    output_path = Path(args.output).resolve()

    if input_path == output_path:
        print(f'refusing to overwrite the input: {input_path}')
        return 2
    if not input_path.exists():
        print(f'input not found: {input_path}')
        return 2

    source = input_path.read_text(encoding='utf-8', errors='replace')
    result, stats = transform(source)

    # The original generated file must never be modified by this script.
    original_digest = hashlib.sha256(source.encode('utf-8', errors='replace')).hexdigest()
    same_input = result == source
    if same_input:
        print('refusing to write output identical to input')
        return 2

    if args.check:
        current = output_path.read_text(encoding='utf-8', errors='replace') \
            if output_path.exists() else None
        if current != result:
            print(f'out of date: {output_path}')
            return 1
        print(f'up to date: {output_path}')
        return 0

    output_path.write_text(result, encoding='utf-8')
    print(f'input : {input_path} (sha256 {original_digest[:16]}...)')
    print(f'output: {output_path}')
    for name, count in stats['removed_typedefs']:
        print(f'  removed typedef {name} ({count})')
    print(f"  dropped {stats['dropped_asserts']} 32-bit layout checks; "
          f"kept {stats['kept_asserts']} _D3DCAPS8 checks")
    return 0


if __name__ == '__main__':
    sys.exit(main())
