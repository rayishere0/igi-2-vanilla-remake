#!/usr/bin/env python3
"""Generate Android variants of the two generated headers that include igi2_types.h.

igi2_protos.h and igi2_globals.h are generated files and must stay pristine.  Both
contain `#include "igi2_types.h"`, which a quote-include resolves next to themselves
(include/generated), so on Android they would pull the 32-bit Windows header after the
Android one.  This script writes derived files only:

    include/generated/igi2_protos.android.h
    include/generated/igi2_globals.android.h

and converts the remaining MSVC integer spellings (__int8/16/32/64) and calling
conventions to portable C.  It never writes its inputs.
"""

import argparse
import re
import sys
from pathlib import Path

REPLACEMENTS = [
    (r'\bunsigned\s+__int64\b', 'uint64_t'),
    (r'\b__int64\b', 'int64_t'),
    (r'\bunsigned\s+__int32\b', 'uint32_t'),
    (r'\b__int32\b', 'int32_t'),
    (r'\bunsigned\s+__int16\b', 'uint16_t'),
    (r'\b__int16\b', 'int16_t'),
    (r'\bunsigned\s+__int8\b', 'uint8_t'),
    (r'\b__int8\b', 'int8_t'),
    (r'\bstruct\s+_iobuf\s*\*', 'FILE *'),
    (r'\bstruct\s+_iobuf\b', 'FILE'),
    (r'\b__cdecl\b', ''),
    (r'\b__stdcall\b', ''),
    (r'\b__fastcall\b', ''),
    (r'\b__thiscall\b', ''),
]


def transform(text: str) -> tuple[str, int]:
    text, includes = re.subn(
        r'#include\s+"igi2_types\.h"',
        '#include "igi2_types.android.h"',
        text,
    )
    text = text.replace(
        '#define IGI2_ADDR(va) ((void *)(va))',
        'extern void *g_pRetailMemory2;\n#define IGI2_ADDR(va) ((va) < 0x01000000UL ? (void *)(uintptr_t)(va) : (void *)((uintptr_t)g_pRetailMemory2 + ((uintptr_t)(va) - 0x07800000UL)))',
    )
    for pattern, replacement in REPLACEMENTS:
        text = re.sub(pattern, replacement, text)
    text = text.replace(
        'char * TextWindow_vprintf( struct TextWindow_s *ptWindow, char *zFormat, char *pArgList);',
        'char * TextWindow_vprintf( struct TextWindow_s *ptWindow, char *zFormat, va_list pArgList);',
    )
    text = text.replace(
        '_DWORD * QTaskList_Register(_DWORD *result, struct QTaskList_s *ptQTaskList);',
        'struct QTaskList_s * QTaskList_Register(struct QTaskList_s *result, struct QTask_s *ptQTask);',
    )
    text = text.replace(
        'int  Wildcard_MatchNFA(int *a1, int *a2, char *a3, int a4, int a5, int a6);',
        'int  Wildcard_MatchNFA(int *a1, int *a2, char *a3, uintptr_t a4, uintptr_t a5, int a6);',
    )
    text = text.replace(
        'int  Wildcard_SearchNFA(char *a1, _DWORD *a2, _DWORD *a3, int *a4, int a5, int a6, int a7);',
        'int  Wildcard_SearchNFA(char *a1, _DWORD *a2, _DWORD *a3, int *a4, uintptr_t a5, uintptr_t a6, int a7);',
    )
    text = text.replace(
        'int  Wildcard_GetMatchedTaggedExpression( int a1, int a2, int a3, _BYTE *a4);',
        'int  Wildcard_GetMatchedTaggedExpression(uintptr_t a1, int a2, int a3, _BYTE *a4);',
    )
    text = text.replace(
        'signed int  Wildcard_SubstituteString(int a1, void *a2, int a3, void *a4);',
        'signed int  Wildcard_SubstituteString(uintptr_t a1, void *a2, int a3, void *a4);',
    )
    text = text.replace(
        'int  sub_56F4E0(int a1, _BYTE *a2);',
        'int  sub_56F4E0(uintptr_t a1, _BYTE *a2);',
    )
    text = text.replace(
        'int  sub_56F830(int a1, int a2, int a3, int *a4, int a5, int a6);',
        'int  sub_56F830(int a1, int a2, uintptr_t a3, int *a4, int a5, int a6);',
    )
    text = text.replace(
        'int  HumanAnim_FindAnimatedInfo(uint8_t *a1);',
        'intptr_t  HumanAnim_FindAnimatedInfo(uint8_t *a1);',
    )
    # These callbacks receive mutable scratch buffers at their call sites.  Keep
    # the Android declarations consistent with the decompiled setter signatures.
    text = re.sub(
        r'(typedef void \( \*igi2_g_(?:QTask_pfQTaskLogProfile|ScriptCompiler_pf(?:Error|Warning|Message)Callback)\)\()const char \*',
        r'\1char *',
        text,
    )
    if 'List_AddTail' in text:
        # The Android list implementation uses native-width intrusive pointers.
        text = re.sub(r'_DWORD \* List_AddHead\(_DWORD \*result, int a2\);', 'void * List_AddHead(void *result, intptr_t a2);', text)
        text = re.sub(r'_DWORD \* List_AddTail\(_DWORD \*result, int a2\);', 'void * List_AddTail(void *result, intptr_t a2);', text)
        text = re.sub(r'_DWORD \* List_RemHead\(int a1, _DWORD \*\*a2\);', 'void * List_RemHead(int a1, void *a2);', text)
        text = re.sub(r'_DWORD \*\* Node_Remove\(_DWORD \*\*result\);', 'void ** Node_Remove(void *result);', text)
        text = re.sub(r'_DWORD \* Node_InsertBefore\(_DWORD \*result, int a2\);', 'void * Node_InsertBefore(void *result, intptr_t a2);', text)
        text = re.sub(r'_DWORD \* Node_InsertAfter\(_DWORD \*result, int a2\);', 'void * Node_InsertAfter(void *result, intptr_t a2);', text)
        text = text.replace('int  List_Length(_DWORD **this);', 'int  List_Length(void *this_);')
    # Bionic fortify unistd.h declares overloadable read/write/close; bare decomp
    # prototypes conflict. Suppress them in Android-generated headers.
    text = re.sub(r'(?m)^int\s+read\(\);\s*$', '/* Android: suppressed conflicting decomp prototype: read() */', text)
    text = re.sub(r'(?m)^int\s+write\(\);\s*$', '/* Android: suppressed conflicting decomp prototype: write() */', text)
    text = re.sub(r'(?m)^int\s+close\(\);\s*$', '/* Android: suppressed conflicting decomp prototype: close() */', text)
    return text, includes


def main() -> int:
    parser = argparse.ArgumentParser()
    parser.add_argument('--generated-dir', default='include/generated')
    args = parser.parse_args()

    generated = Path(args.generated_dir).resolve()
    jobs = [
        ('igi2_protos.h', 'igi2_protos.android.h'),
        ('igi2_globals.h', 'igi2_globals.android.h'),
    ]

    for source_name, output_name in jobs:
        source_path = generated / source_name
        output_path = generated / output_name
        if source_path == output_path:
            print(f'refusing to overwrite {source_path}')
            return 2
        if not source_path.exists():
            print(f'input not found: {source_path}')
            return 2
        source = source_path.read_text(encoding='utf-8', errors='replace')
        result, includes = transform(source)
        if result == source:
            print(f'refusing to write {output_path}: output equals input')
            return 2
        output_path.write_text(result, encoding='utf-8')
        print(f'{source_path} -> {output_path} (include rewritten: {includes})')
    # Run pointer global redirection
    try:
        from redirect_pointer_globals import main as redirect_main
        redirect_main()
    except Exception as e:
        print(f'redirect_pointer_globals error: {e}')
    return 0


if __name__ == '__main__':
    sys.exit(main())
