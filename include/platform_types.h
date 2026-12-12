/* Platform type definitions for Android ARM64 build.
   Provides Windows-compatible types using exact-width stdint types.
   Include BEFORE igi2_types.h to prevent duplicate definitions. */
#pragma once
#ifndef IGI2_PLATFORM_TYPES_H
#define IGI2_PLATFORM_TYPES_H

/* Bionic owns these; they must come from the C library, never from this header. */
#include <stdint.h>
#include <stddef.h>
#include <stdio.h>
#include <time.h>
#include <sys/types.h>
#include <setjmp.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <netdb.h>
#include <errno.h>
#include <ctype.h>
#include <stdlib.h>
#include <sys/stat.h>
#include <strings.h>

/* ===== Basic integer types (exact width) ===== */
#ifndef BYTE_DEFINED
#define BYTE_DEFINED
typedef uint8_t  BYTE;
#endif

#ifndef WORD_DEFINED
#define WORD_DEFINED
typedef uint16_t WORD;
#endif

#ifndef DWORD_DEFINED
#define DWORD_DEFINED
typedef uint32_t DWORD;
#endif

#ifndef QWORD_DEFINED
#define QWORD_DEFINED
typedef uint64_t QWORD;
#endif

#ifndef LONG_DEFINED
#define LONG_DEFINED
typedef int32_t LONG;
#endif

#ifndef ULONG_DEFINED
#define ULONG_DEFINED
typedef uint32_t ULONG;
#endif

#ifndef SHORT_DEFINED
#define SHORT_DEFINED
typedef int16_t SHORT;
#endif

#ifndef USHORT_DEFINED
#define USHORT_DEFINED
typedef uint16_t USHORT;
#endif

#ifndef CHAR_DEFINED
#define CHAR_DEFINED
typedef int8_t CHAR;
#endif

#ifndef UCHAR_DEFINED
#define UCHAR_DEFINED
typedef uint8_t UCHAR;
#endif

/* ===== Pointer-sized integers ===== */
#ifndef INT_PTR_DEFINED
#define INT_PTR_DEFINED
#ifdef __LP64__
typedef int64_t INT_PTR;
#else
typedef int32_t INT_PTR;
#endif
#endif

#ifndef UINT_PTR_DEFINED
#define UINT_PTR_DEFINED
#ifdef __LP64__
typedef uint64_t UINT_PTR;
#else
typedef uint32_t UINT_PTR;
#endif
#endif

#ifndef LONG_PTR_DEFINED
#define LONG_PTR_DEFINED
#ifdef __LP64__
typedef int64_t LONG_PTR;
#else
typedef int32_t LONG_PTR;
#endif
#endif

#ifndef ULONG_PTR_DEFINED
#define ULONG_PTR_DEFINED
#ifdef __LP64__
typedef uint64_t ULONG_PTR;
#else
typedef uint32_t ULONG_PTR;
#endif
#endif

#ifndef DWORD_PTR_DEFINED
#define DWORD_PTR_DEFINED
typedef uintptr_t DWORD_PTR;
#endif

#ifndef SIZE_T_DEFINED
#define SIZE_T_DEFINED
typedef size_t SIZE_T;
#endif

#ifndef SSIZE_T_DEFINED
#define SSIZE_T_DEFINED
typedef intptr_t SSIZE_T;
#endif

/* ===== Handle types ===== */
#ifndef HANDLE_DEFINED
#define HANDLE_DEFINED
typedef void *HANDLE;
#endif

#ifndef HINSTANCE_DEFINED
#define HINSTANCE_DEFINED
typedef void *HINSTANCE;
#endif

#ifndef HWND_DEFINED
#define HWND_DEFINED
typedef void *HWND;
#endif

#ifndef HMODULE_DEFINED
#define HMODULE_DEFINED
typedef void *HMODULE;
#endif

#ifndef HRSRC_DEFINED
#define HRSRC_DEFINED
typedef void *HRSRC;
#endif

#ifndef HGLOBAL_DEFINED
#define HGLOBAL_DEFINED
typedef void *HGLOBAL;
#endif

#ifndef HBRUSH_DEFINED
#define HBRUSH_DEFINED
typedef void *HBRUSH;
#endif

#ifndef HCURSOR_DEFINED
#define HCURSOR_DEFINED
typedef void *HCURSOR;
#endif

#ifndef HKEY_DEFINED
#define HKEY_DEFINED
typedef void *HKEY;
#endif

/* ===== ICON / CURSOR / MENU ===== */
#ifndef HICON_DEFINED
#define HICON_DEFINED
typedef void *HICON;
#endif

#ifndef HMENU_DEFINED
#define HMENU_DEFINED
typedef void *HMENU;
#endif

#ifndef HCURSOR_DEFINED
#define HCURSOR_DEFINED
typedef void *HCURSOR;
#endif

/* ===== DC / GDI ===== */
#ifndef HDC_DEFINED
#define HDC_DEFINED
typedef void *HDC;
#endif

#ifndef HBITMAP_DEFINED
#define HBITMAP_DEFINED
typedef void *HBITMAP;
#endif

#ifndef HFONT_DEFINED
#define HFONT_DEFINED
typedef void *HFONT;
#endif

#ifndef HGDIOBJ_DEFINED
#define HGDIOBJ_DEFINED
typedef void *HGDIOBJ;
#endif

#ifndef HPEN_DEFINED
#define HPEN_DEFINED
typedef void *HPEN;
#endif

#ifndef HENHMETAFILE_DEFINED
#define HENHMETAFILE_DEFINED
typedef void *HENHMETAFILE;
#endif

#ifndef HACCEL_DEFINED
#define HACCEL_DEFINED
typedef void *HACCEL;
#endif

#ifndef HDROP_DEFINED
#define HDROP_DEFINED
typedef void *HDROP;
#endif

/* ===== BOOL ===== */
#ifndef BOOL_DEFINED
#define BOOL_DEFINED
typedef int32_t BOOL;
#endif

#ifndef TRUE
#define TRUE 1
#endif

#ifndef FALSE
#define FALSE 0
#endif

/* ===== Result codes ===== */
#ifndef HRESULT_DEFINED
#define HRESULT_DEFINED
typedef int32_t HRESULT;
#endif

#ifndef S_OK
#define S_OK ((HRESULT)0x00000000L)
#endif

#ifndef E_FAIL
#define E_FAIL ((HRESULT)0x80004005L)
#endif

#ifndef E_INVALIDARG
#define E_INVALIDARG ((HRESULT)0x80070057L)
#endif

#ifndef E_OUTOFMEMORY
#define E_OUTOFMEMORY ((HRESULT)0x8007000EL)
#endif

#ifndef E_NOINTERFACE
#define E_NOINTERFACE ((HRESULT)0x80004002L)
#endif

#ifndef E_NOTIMPL
#define E_NOTIMPL ((HRESULT)0x80004001L)
#endif

#define SUCCEEDED(hr) (((HRESULT)(hr)) >= 0)
#define FAILED(hr) (((HRESULT)(hr)) < 0)

/* ===== GUID ===== */
#ifndef GUID_DEFINED
#define GUID_DEFINED
typedef struct _GUID {
    uint32_t Data1;
    uint16_t Data2;
    uint16_t Data3;
    uint8_t  Data4[8];
} GUID;

typedef GUID *LPGUID;
typedef const GUID *LPCGUID;
typedef GUID IID;
typedef GUID CLSID;
#endif

#ifndef IID_DEFINED
#define IID_DEFINED
typedef GUID IID;
#endif

#ifndef CLSID_DEFINED
#define CLSID_DEFINED
typedef GUID CLSID;
#endif

/* ===== LARGE_INTEGER / ULARGE_INTEGER ===== */
#ifndef LARGE_INTEGER_DEFINED
#define LARGE_INTEGER_DEFINED
typedef union _LARGE_INTEGER {
    struct {
        uint32_t LowPart;
        int32_t  HighPart;
    } u;
    struct {
        uint32_t LowPart;
        int32_t  HighPart;
    } s;
    int64_t QuadPart;
} LARGE_INTEGER;
#endif

#ifndef ULARGE_INTEGER_DEFINED
#define ULARGE_INTEGER_DEFINED
typedef union _ULARGE_INTEGER {
    struct {
        uint32_t LowPart;
        uint32_t HighPart;
    } u;
    uint64_t QuadPart;
} ULARGE_INTEGER;
#endif

/* ===== FILETIME ===== */
#ifndef FILETIME_DEFINED
#define FILETIME_DEFINED
typedef struct _FILETIME {
    uint32_t dwLowDateTime;
    uint32_t dwHighDateTime;
} FILETIME;
#endif

/* ===== RECT / POINT / SIZE ===== */
#ifndef RECT_DEFINED
#define RECT_DEFINED
typedef struct tagRECT {
    int32_t left;
    int32_t top;
    int32_t right;
    int32_t bottom;
} RECT;
#endif

#ifndef POINT_DEFINED
#define POINT_DEFINED
typedef struct _POINT {
    int32_t x;
    int32_t y;
} POINT;
#endif

#ifndef SIZE_DEFINED
#define SIZE_DEFINED
typedef struct _SIZE {
    int32_t cx;
    int32_t cy;
} SIZE;
#endif

/* ===== RGB / Color ===== */
#ifndef COLORREF_DEFINED
#define COLORREF_DEFINED
typedef DWORD COLORREF;
#endif

#ifndef PALETTEENTRY_DEFINED
#define PALETTEENTRY_DEFINED
typedef struct tagPALETTEENTRY {
    BYTE peRed;
    BYTE peGreen;
    BYTE peBlue;
    BYTE peFlags;
} PALETTEENTRY;
#endif

/* ===== String types ===== */
#ifndef LPCSTR_DEFINED
#define LPCSTR_DEFINED
typedef const char *LPCSTR;
#endif

#ifndef LPSTR_DEFINED
#define LPSTR_DEFINED
typedef char *LPSTR;
#endif

#ifndef LPCWSTR_DEFINED
#define LPCWSTR_DEFINED
typedef const wchar_t *LPCWSTR;
#endif

#ifndef LPWSTR_DEFINED
#define LPWSTR_DEFINED
typedef wchar_t *LPWSTR;
#endif

#ifndef LPVOID_DEFINED
#define LPVOID_DEFINED
typedef void *LPVOID;
#endif

#ifndef LPCVOID_DEFINED
#define LPCVOID_DEFINED
typedef const void *LPCVOID;
#endif

/* ===== VARIANT / OLE Automation ===== */
#ifndef VARIANT_BOOL_DEFINED
#define VARIANT_BOOL_DEFINED
typedef int16_t VARIANT_BOOL;
#define VARIANT_TRUE -1
#define VARIANT_FALSE 0
#endif

#ifndef SCODE_DEFINED
#define SCODE_DEFINED
typedef int32_t SCODE;
#endif

/* ===== Calling convention ===== */
#ifndef CALLBACK_DEFINED
#define CALLBACK_DEFINED
#define CALLBACK
#endif

#ifndef WINAPI
#define WINAPI
#endif

#ifndef WINAPIV
#define WINAPIV
#endif

#ifndef APIENTRY
#define APIENTRY
#endif

#ifndef FAR
#define FAR
#endif

#ifndef NEAR
#define NEAR
#endif

#ifndef CONST
#define CONST const
#endif

/* ===== File / I/O ===== */
#ifndef INVALID_HANDLE_VALUE
#define INVALID_HANDLE_VALUE ((HANDLE)(intptr_t)(-1))
#endif

#ifndef MAX_PATH
#define MAX_PATH 260
#endif

/* ===== Alignment / memory ===== */
#ifndef __declspec
#define __declspec(x)
#endif

#ifndef DECLSPEC_ALIGN
#define DECLSPEC_ALIGN(x) __attribute__((aligned(x)))
#endif

/* ===== Common macros ===== */
#ifndef MAKEWORD
#define MAKEWORD(a, b) ((WORD)(((BYTE)(a)) | ((WORD)((BYTE)(b))) << 8))
#endif

#ifndef MAKELONG
#define MAKELONG(a, b) ((LONG)(((WORD)(a)) | ((DWORD)((WORD)(b))) << 16))
#endif

#ifndef LOWORD
#define LOWORD(l) ((WORD)(l))
#endif

#ifndef HIWORD
#define HIWORD(l) ((WORD)(((DWORD)(l) >> 16) & 0xFFFF))
#endif

#ifndef LOBYTE
#define LOBYTE(w) ((BYTE)(w))
#endif

#ifndef HIBYTE
#define HIBYTE(w) ((BYTE)(((WORD)(w) >> 8) & 0xFF))
#endif

/* ===== Struct forward declarations for opaque types ===== */
/* FILE is owned by Bionic <stdio.h>; struct _iobuf must not be defined here. */

typedef struct _OSVERSIONINFOA {
    uint32_t dwOSVersionInfoSize;
    uint32_t dwMajorVersion;
    uint32_t dwMinorVersion;
    uint32_t dwBuildNumber;
    uint32_t dwPlatformId;
    char     szCSDVersion[128];
} OSVERSIONINFOA, *POSVERSIONINFOA, *LPOSVERSIONINFOA;

typedef struct _SYSTEMTIME {
    uint16_t wYear;
    uint16_t wMonth;
    uint16_t wDayOfWeek;
    uint16_t wDay;
    uint16_t wHour;
    uint16_t wMinute;
    uint16_t wSecond;
    uint16_t wMilliseconds;
} SYSTEMTIME, *PSYSTEMTIME, *LPSYSTEMTIME;

typedef struct _SYSTEM_INFO {
    uint32_t dwOemId;
    uint32_t dwPageSize;
    void *lpMinimumApplicationAddress;
    void *lpMaximumApplicationAddress;
    uintptr_t dwActiveProcessorMask;
    uint32_t dwNumberOfProcessors;
    uint32_t dwProcessorType;
    uint32_t dwAllocationGranularity;
    uint16_t wProcessorLevel;
    uint16_t wProcessorRevision;
} SYSTEM_INFO, *LPSYSTEM_INFO;

/* ===== Misc ===== */
#ifndef NULL
#define NULL 0
#endif

#ifndef VOID
#define VOID void
#endif

/* ===== RTL_CRITICAL_SECTION ===== */
#ifndef RTL_CRITICAL_SECTION_DEFINED
#define RTL_CRITICAL_SECTION_DEFINED
typedef struct _RTL_CRITICAL_SECTION {
    void *DebugInfo;
    int32_t LockCount;
    int32_t RecursionCount;
    void *OwningThread;
    void *LockSemaphore;
    uintptr_t SpinCount;
} RTL_CRITICAL_SECTION, *PRTL_CRITICAL_SECTION;
#endif

/* ===== LIST_ENTRY ===== */
#ifndef LIST_ENTRY_DEFINED
#define LIST_ENTRY_DEFINED
typedef struct _LIST_ENTRY {
    struct _LIST_ENTRY *Flink;
    struct _LIST_ENTRY *Blink;
} LIST_ENTRY, *PLIST_ENTRY;
#endif

/* ===== OVERLAPPED ===== */
#ifndef OVERLAPPED_DEFINED
#define OVERLAPPED_DEFINED
typedef struct _OVERLAPPED {
    uintptr_t Internal;
    uintptr_t InternalHigh;
    union {
        struct {
            uint32_t Offset;
            uint32_t OffsetHigh;
        };
        void *Pointer;
    };
    HANDLE hEvent;
} OVERLAPPED, *LPOVERLAPPED;
#endif

/* ===== SECURITY_ATTRIBUTES ===== */
#ifndef SECURITY_ATTRIBUTES_DEFINED
#define SECURITY_ATTRIBUTES_DEFINED
typedef struct _SECURITY_ATTRIBUTES {
    uint32_t nLength;
    void *lpSecurityDescriptor;
    int32_t bInheritHandle;
} SECURITY_ATTRIBUTES, *LPSECURITY_ATTRIBUTES;
#endif

/* ===== STARTUPINFO ===== */
#ifndef STARTUPINFOA_DEFINED
#define STARTUPINFOA_DEFINED
typedef struct _STARTUPINFOA {
    uint32_t cb;
    char *lpReserved;
    char *lpDesktop;
    char *lpTitle;
    uint32_t dwX;
    uint32_t dwY;
    uint32_t dwXSize;
    uint32_t dwYSize;
    uint32_t dwXCountChars;
    uint32_t dwYCountChars;
    uint32_t dwFillAttribute;
    uint32_t dwFlags;
    uint16_t wShowWindow;
    uint16_t cbReserved2;
    BYTE *lpReserved2;
    HANDLE hStdInput;
    HANDLE hStdOutput;
    HANDLE hStdError;
} STARTUPINFOA, *LPSTARTUPINFOA;
#endif

/* ===== PROCESS_INFORMATION ===== */
#ifndef PROCESS_INFORMATION_DEFINED
#define PROCESS_INFORMATION_DEFINED
typedef struct _PROCESS_INFORMATION {
    HANDLE hProcess;
    HANDLE hThread;
    uint32_t dwProcessId;
    uint32_t dwThreadId;
} PROCESS_INFORMATION, *LPPROCESS_INFORMATION;
#endif

/* ===== MESSAGE ===== */
#ifndef MSG_DEFINED
#define MSG_DEFINED
typedef struct tagMSG {
    HWND hwnd;
    uint32_t message;
    uintptr_t wParam;
    intptr_t lParam;
    uint32_t time;
    POINT pt;
} MSG, *PMSG, *LPMSG;
#endif

/* ===== WNDCLASS / WNDCLASSEX ===== */
#ifndef WNDCLASSA_DEFINED
#define WNDCLASSA_DEFINED
typedef struct tagWNDCLASSA {
    uint32_t style;
    void *lpfnWndProc;
    int32_t cbClsExtra;
    int32_t cbWndExtra;
    HINSTANCE hInstance;
    HICON hIcon;
    HCURSOR hCursor;
    HBRUSH hbrBackground;
    LPCSTR lpszMenuName;
    LPCSTR lpszClassName;
} WNDCLASSA, *PWNDCLASSA, *LPWNDCLASSA;
#endif

/* ===== HICON ===== */
#ifndef HICON_DEFINED
#define HICON_DEFINED
typedef void *HICON;
#endif

/* ===== HMENU ===== */
#ifndef HMENU_DEFINED
#define HMENU_DEFINED
typedef void *HMENU;
#endif

/* ===== HDC ===== */
#ifndef HDC_DEFINED
#define HDC_DEFINED
typedef void *HDC;
#endif

/* ===== HBITMAP ===== */
#ifndef HBITMAP_DEFINED
#define HBITMAP_DEFINED
typedef void *HBITMAP;
#endif

/* ===== HFONT ===== */
#ifndef HFONT_DEFINED
#define HFONT_DEFINED
typedef void *HFONT;
#endif

/* ===== HGDIOBJ ===== */
#ifndef HGDIOBJ_DEFINED
#define HGDIOBJ_DEFINED
typedef void *HGDIOBJ;
#endif

/* ===== HPEN ===== */
#ifndef HPEN_DEFINED
#define HPEN_DEFINED
typedef void *HPEN;
#endif

/* ===== HENHMETAFILE ===== */
#ifndef HENHMETAFILE_DEFINED
#define HENHMETAFILE_DEFINED
typedef void *HENHMETAFILE;
#endif

/* ===== HACCEL ===== */
#ifndef HACCEL_DEFINED
#define HACCEL_DEFINED
typedef void *HACCEL
#endif

/* ===== HDROP ===== */
#ifndef HDROP_DEFINED
#define HDROP_DEFINED
typedef void *HDROP
#endif

/* ===== HPEN ===== */
#ifndef HPEN_DEFINED
#define HPEN_DEFINED
typedef void *HPEN
#endif

/* ===== HENHMETAFILE ===== */
#ifndef HENHMETAFILE_DEFINED
#define HENHMETAFILE_DEFINED
typedef void *HENHMETAFILE;
#endif

/* ===== HACCEL ===== */
#ifndef HACCEL_DEFINED
#define HACCEL_DEFINED
typedef void *HACCEL;
#endif

/* ===== HGLOBAL ===== */
#ifndef HGLOBAL_DEFINED
#define HGLOBAL_DEFINED
typedef void *HGLOBAL;
#endif

/* ===== HLOCAL ===== */
#ifndef HLOCAL_DEFINED
#define HLOCAL_DEFINED
typedef void *HLOCAL;
#endif

/* ===== HRSRC ===== */
#ifndef HRSRC_DEFINED
#define HRSRC_DEFINED
typedef void *HRSRC;
#endif

/* ===== HINSTANCE ===== */
#ifndef HINSTANCE_DEFINED
#define HINSTANCE_DEFINED
typedef void *HINSTANCE;
#endif

/* ===== HTASK ===== */
#ifndef HTASK_DEFINED
#define HTASK_DEFINED
typedef void *HTASK;
#endif

/* ===== ATOM ===== */
#ifndef ATOM_DEFINED
#define ATOM_DEFINED
typedef uint16_t ATOM;
#endif

/* ===== WPARAM / LPARAM ===== */
#ifndef WPARAM_DEFINED
#define WPARAM_DEFINED
#ifdef __LP64__
typedef uint64_t WPARAM;
#else
typedef uint32_t WPARAM;
#endif
#endif

#ifndef LPARAM_DEFINED
#define LPARAM_DEFINED
#ifdef __LP64__
typedef int64_t LPARAM;
#else
typedef int32_t LPARAM;
#endif
#endif

#ifndef LRESULT_DEFINED
#define LRESULT_DEFINED
#ifdef __LP64__
typedef int64_t LRESULT;
#else
typedef int32_t LRESULT;
#endif
#endif

/* ===== Thread ID / Process ID ===== */
#ifndef DWORD_DEFINED
#define DWORD_DEFINED
typedef uint32_t DWORD;
#endif

/* ===== Memory allocation flags ===== */
#ifndef GMEM_FIXED
#define GMEM_FIXED 0x0000
#define GMEM_MOVEABLE 0x0002
#define GMEM_ZEROINIT 0x0040
#define GPTR (GMEM_FIXED | GMEM_ZEROINIT)
#define GHND (GMEM_MOVEABLE | GMEM_ZEROINIT)
#endif

#ifndef PAGE_READWRITE
#define PAGE_READWRITE 0x04
#define PAGE_NOACCESS 0x01
#define MEM_COMMIT 0x1000
#define MEM_RESERVE 0x2000
#define MEM_RELEASE 0x8000
#endif

#ifndef HEAP_ZERO_MEMORY
#define HEAP_ZERO_MEMORY 0x00000008
#endif

#ifndef GENERIC_READ
#define GENERIC_READ 0x80000000
#define GENERIC_WRITE 0x40000000
#define OPEN_EXISTING 3
#define CREATE_ALWAYS 2
#define FILE_SHARE_READ 1
#define FILE_ATTRIBUTE_NORMAL 0x80
#endif

#ifndef FILE_BEGIN
#define FILE_BEGIN 0
#define FILE_CURRENT 1
#define FILE_END 2
#endif

/* ===== Registry ===== */
#ifndef HKEY_CLASSES_ROOT
#define HKEY_CLASSES_ROOT ((HKEY)(intptr_t)0x80000000)
#define HKEY_CURRENT_USER ((HKEY)(intptr_t)0x80000001)
#define HKEY_LOCAL_MACHINE ((HKEY)(intptr_t)0x80000002)
#define HKEY_USERS ((HKEY)(intptr_t)0x80000003)
#define HKEY_CURRENT_CONFIG ((HKEY)(intptr_t)0x80000005)
#endif

/* ===== Error codes ===== */
#ifndef ERROR_SUCCESS
#define ERROR_SUCCESS 0
#define ERROR_FILE_NOT_FOUND 2
#define ERROR_PATH_NOT_FOUND 3
#define ERROR_ACCESS_DENIED 5
#define ERROR_INVALID_HANDLE 6
#define ERROR_NOT_ENOUGH_MEMORY 8
#define ERROR_BAD_FORMAT 11
#define ERROR_INVALID_DATA 13
#define ERROR_INSUFFICIENT_BUFFER 122
#define ERROR_MOD_NOT_FOUND 126
#define ERROR_PROC_NOT_FOUND 127
#define ERROR_BAD_EXE_FORMAT 193
#define ERROR_NO_MORE_FILES 18
#define ERROR_ALREADY_EXISTS 183
#define ERROR_FILENAME_EXCED_RANGE 206
#endif

/* ===== Window messages ===== */
#ifndef WM_CLOSE
#define WM_CLOSE 0x0010
#define WM_DESTROY 0x0002
#define WM_QUIT 0x0012
#define WM_PAINT 0x000F
#define WM_SIZE 0x0005
#define WM_MOVE 0x0003
#define WM_CREATE 0x0001
#define WM_COMMAND 0x0111
#define WM_KEYDOWN 0x0100
#define WM_KEYUP 0x0101
#define WM_CHAR 0x0102
#define WM_MOUSEMOVE 0x0200
#define WM_LBUTTONDOWN 0x0201
#define WM_LBUTTONUP 0x0202
#define WM_RBUTTONDOWN 0x0204
#define WM_RBUTTONUP 0x0205
#define WM_TIMER 0x0113
#define WM_INITDIALOG 0x0110
#define WM_SYSCOMMAND 0x0112
#define WM_SETFOCUS 0x0007
#define WM_KILLFOCUS 0x0008
#define WM_SETCURSOR 0x0020
#define WM_GETMINMAXINFO 0x0024
#define WM_NCCREATE 0x0081
#define WM_NCDESTROY 0x0082
#define WM_NCPAINT 0x0085
#define WM_NCCALCSIZE 0x0083
#endif

/* ===== Virtual key codes ===== */
#ifndef VK_LBUTTON
#define VK_LBUTTON 0x01
#define VK_RBUTTON 0x02
#define VK_CANCEL 0x03
#define VK_MBUTTON 0x04
#define VK_BACK 0x08
#define VK_TAB 0x09
#define VK_CLEAR 0x0C
#define VK_RETURN 0x0D
#define VK_SHIFT 0x10
#define VK_CONTROL 0x11
#define VK_MENU 0x12
#define VK_PAUSE 0x13
#define VK_CAPITAL 0x14
#define VK_ESCAPE 0x1B
#define VK_SPACE 0x20
#define VK_PRIOR 0x21
#define VK_NEXT 0x22
#define VK_END 0x23
#define VK_HOME 0x24
#define VK_LEFT 0x25
#define VK_UP 0x26
#define VK_RIGHT 0x27
#define VK_DOWN 0x28
#define VK_SELECT 0x29
#define VK_PRINT 0x2A
#define VK_EXECUTE 0x2B
#define VK_SNAPSHOT 0x2C
#define VK_INSERT 0x2D
#define VK_DELETE 0x2E
#define VK_HELP 0x2F
#define VK_NUMPAD0 0x60
#define VK_NUMPAD1 0x61
#define VK_NUMPAD2 0x62
#define VK_NUMPAD3 0x63
#define VK_NUMPAD4 0x64
#define VK_NUMPAD5 0x65
#define VK_NUMPAD6 0x66
#define VK_NUMPAD7 0x67
#define VK_NUMPAD8 0x68
#define VK_NUMPAD9 0x69
#define VK_MULTIPLY 0x6A
#define VK_ADD 0x6B
#define VK_SEPARATOR 0x6C
#define VK_SUBTRACT 0x6D
#define VK_DECIMAL 0x6E
#define VK_DIVIDE 0x6F
#define VK_F1 0x70
#define VK_F2 0x71
#define VK_F3 0x72
#define VK_F4 0x73
#define VK_F5 0x74
#define VK_F6 0x75
#define VK_F7 0x76
#define VK_F8 0x77
#define VK_F9 0x78
#define VK_F10 0x79
#define VK_F11 0x7A
#define VK_F12 0x7B
#endif

/* ===== WAVEFORMATEX ===== */
#ifndef WAVEFORMATEX_DEFINED
#define WAVEFORMATEX_DEFINED
typedef struct tWAVEFORMATEX {
    uint16_t wFormatTag;
    uint16_t nChannels;
    uint32_t nSamplesPerSec;
    uint32_t nAvgBytesPerSec;
    uint16_t nBlockAlign;
    uint16_t wBitsPerSample;
    uint16_t cbSize;
} WAVEFORMATEX, *PWAVEFORMATEX, *LPWAVEFORMATEX;
#endif

/* ===== DIB ===== */
#ifndef BITMAPINFOHEADER_DEFINED
#define BITMAPINFOHEADER_DEFINED
typedef struct tagBITMAPINFOHEADER {
    uint32_t biSize;
    int32_t  biWidth;
    int32_t  biHeight;
    uint16_t biPlanes;
    uint16_t biBitCount;
    uint32_t biCompression;
    uint32_t biSizeImage;
    int32_t  biXPelsPerMeter;
    int32_t  biYPelsPerMeter;
    uint32_t biClrUsed;
    uint32_t biClrImportant;
} BITMAPINFOHEADER;
#endif

/* ===== SECURITY_DESCRIPTOR ===== */
#ifndef SECURITY_DESCRIPTOR_DEFINED
#define SECURITY_DESCRIPTOR_DEFINED
typedef struct _SECURITY_DESCRIPTOR {
    uint8_t Revision;
    uint8_t Sbz1;
    int16_t Control;
    void *Owner;
    void *Group;
    void *Sacl;
    void *Dacl;
} SECURITY_DESCRIPTOR, *PISECURITY_DESCRIPTOR;
#endif

/* ===== ACL ===== */
#ifndef ACL_DEFINED
#define ACL_DEFINED
typedef struct _ACL {
    uint8_t AclRevision;
    uint8_t Sbz1;
    uint16_t AclSize;
    uint16_t AceCount;
    uint16_t Sbz2;
} ACL;
#endif

/* ===== SID ===== */
#ifndef SID_DEFINED
#define SID_DEFINED
typedef struct _SID {
    uint8_t Revision;
    uint8_t SubAuthorityCount;
    uint8_t IdentifierAuthority[6];
    uint32_t SubAuthority[1];
} SID, *PISID;
#endif

/* ===== TRUSTEE ===== */
#ifndef TRUSTEEA_DEFINED
#define TRUSTEEA_DEFINED
typedef struct _TRUSTEEA {
    void *pMultipleTrustee;
    uint32_t MultipleTrusteeOperation;
    uint32_t TrusteeForm;
    uint32_t TrusteeType;
    char *ptstrName;
} TRUSTEEA, *PTRUSTEEA;
#endif

/* ===== EXCEPTION_POINTERS ===== */
#ifndef EXCEPTION_POINTERS_DEFINED
#define EXCEPTION_POINTERS_DEFINED
typedef struct _EXCEPTION_RECORD {
    uint32_t ExceptionCode;
    uint32_t ExceptionFlags;
    struct _EXCEPTION_RECORD *ExceptionRecord;
    void *ExceptionAddress;
    uint32_t NumberParameters;
    uintptr_t ExceptionInformation[15];
} EXCEPTION_RECORD, *PEXCEPTION_RECORD;

typedef struct _EXCEPTION_POINTERS {
    PEXCEPTION_RECORD ExceptionRecord;
    void *ContextRecord;
} EXCEPTION_POINTERS, *PEXCEPTION_POINTERS;

typedef int32_t (WINAPI *PTOP_LEVEL_EXCEPTION_FILTER)(struct _EXCEPTION_POINTERS *);
typedef PTOP_LEVEL_EXCEPTION_FILTER LPTOP_LEVEL_EXCEPTION_FILTER;
#endif

/* ===== DirectInput device state used by value in the retail globals ===== */
#ifndef DIDEVCAPS_DEFINED
#define DIDEVCAPS_DEFINED
typedef struct DIDEVCAPS {
    uint32_t dwSize;
    uint32_t dwFlags;
    uint32_t dwDevType;
    uint32_t dwAxes;
    uint32_t dwButtons;
    uint32_t dwPOVs;
    uint32_t dwFFSamplePeriod;
    uint32_t dwFFMinTimeResolution;
    uint32_t dwFirmwareRevision;
    uint32_t dwHardwareRevision;
    uint32_t dwFFDriverVersion;
} DIDEVCAPS, *LPDIDEVCAPS;                      /* 44 bytes */
#endif

#ifndef DIJOYSTATE_DEFINED
#define DIJOYSTATE_DEFINED
typedef struct DIJOYSTATE {
    int32_t lX;
    int32_t lY;
    int32_t lZ;
    int32_t lRx;
    int32_t lRy;
    int32_t lRz;
    int32_t rglSlider[2];
    uint32_t rgdwPOV[4];
    uint8_t rgbButtons[32];
} DIJOYSTATE, *LPDIJOYSTATE;                    /* 80 bytes */
#endif

/* ===== CONTEXT ===== */
#ifndef CONTEXT_DEFINED
#define CONTEXT_DEFINED
typedef struct _CONTEXT {
    uint32_t ContextFlags;
    /* ARM64 context fields would go here; stubbed for compatibility */
} CONTEXT, *PCONTEXT;
#endif

/* ===== LoadLibrary / GetProcAddress types ===== */
#ifndef FARPROC_DEFINED
#define FARPROC_DEFINED
typedef intptr_t (WINAPI *FARPROC)();
#endif

#ifndef NEARPROC_DEFINED
#define NEARPROC_DEFINED
typedef intptr_t (WINAPI *NEARPROC)();
#endif

#ifndef PROC_DEFINED
#define PROC_DEFINED
typedef intptr_t (WINAPI *PROC)();
#endif

/* ===== Socket types ===== */
/* <sys/socket.h>, <netinet/in.h>, <arpa/inet.h> and <netdb.h> are included at the top of
   this file, so struct sockaddr / sockaddr_in are complete before the generated types use them. */

/* Windows WAVEFORMAT (14 bytes): the first members of WAVEFORMATEX. */
#ifndef WAVEFORMAT_DEFINED
#define WAVEFORMAT_DEFINED
typedef struct tagWAVEFORMAT {
    uint16_t wFormatTag;
    uint16_t nChannels;
    uint32_t nSamplesPerSec;
    uint32_t nAvgBytesPerSec;
    uint16_t nBlockAlign;
} WAVEFORMAT, *PWAVEFORMAT, *LPWAVEFORMAT;
#endif

/* PCMWAVEFORMAT: WAVEFORMAT (14 bytes) + wBitsPerSample = 16 bytes in the retail ABI.
   The generated header declares fields as "struct pcmwaveformat_tag", so the tag must be
   exactly pcmwaveformat_tag (the old tPCMWAVEFORMAT tag left it incomplete). */
#ifndef PCMWAVEFORMAT_DEFINED
#define PCMWAVEFORMAT_DEFINED
typedef struct pcmwaveformat_tag {
    uint16_t wFormatTag;
    uint16_t nChannels;
    uint32_t nSamplesPerSec;
    uint32_t nAvgBytesPerSec;
    uint16_t nBlockAlign;
    uint16_t wBitsPerSample;
} PCMWAVEFORMAT, *PPCMWAVEFORMAT, *LPPCMWAVEFORMAT, pcmwaveformat_tag;
#endif

/* MIXER structs - exact Windows SDK layouts for the 32-bit retail ABI. */
#ifndef MIXERCAPSA_DEFINED
#define MIXERCAPSA_DEFINED
typedef struct tagMIXERCAPSA {
    uint16_t wMid;
    uint16_t wPid;
    uint32_t vDriverVersion;
    char szPname[32];
    uint32_t fdwSupport;
    uint32_t cDestinations;
} MIXERCAPSA, *PMIXERCAPSA, *LPMIXERCAPSA;     /* 48 bytes */
#endif

#ifndef MIXERLINEA_DEFINED
#define MIXERLINEA_DEFINED
typedef struct tagMIXERLINEA {
    uint32_t cbStruct;
    uint32_t dwDestination;
    uint32_t dwSource;
    uint32_t dwLineID;
    uint32_t fdwLine;
    uint32_t dwUser;        /* DWORD_PTR in the SDK; 4 bytes in the 32-bit retail ABI */
    uint32_t dwComponentType;
    uint32_t cChannels;
    uint32_t cConnections;
    uint32_t cControls;
    char szShortName[16];
    char szName[64];
    struct {
        uint32_t dwType;
        uint32_t dwDeviceID;
        uint16_t wMid;
        uint16_t wPid;
        uint32_t vDriverVersion;
        char szPname[32];
    } Target;
} MIXERLINEA, *PMIXERLINEA, *LPMIXERLINEA;      /* 168 bytes */
#endif

#ifndef MIXERCONTROLA_DEFINED
#define MIXERCONTROLA_DEFINED
typedef struct tagMIXERCONTROLA {
    uint32_t cbStruct;
    uint32_t dwControlID;
    uint32_t dwControlType;
    uint32_t fdwControl;
    uint32_t cMultipleItems;
    char szShortName[16];
    char szName[64];
    union {
        struct {
            int32_t lMinimum;
            int32_t lMaximum;
        } Bounds;
        struct {
            uint32_t dwMinimum;
            uint32_t dwMaximum;
        } BoundsDW;
        uint32_t dwReserved[6];
    } Bounds;
    union {
        uint32_t cSteps;
        uint32_t cbCustomData;
        uint32_t dwReserved[6];
    } Metrics;
} MIXERCONTROLA, *PMIXERCONTROLA, *LPMIXERCONTROLA;  /* 20+16+64+24+24 = 148 bytes */
#endif

/* ===== Locking ===== */
#ifndef CRITICAL_SECTION_DEFINED
#define CRITICAL_SECTION_DEFINED
typedef RTL_CRITICAL_SECTION CRITICAL_SECTION;
typedef PRTL_CRITICAL_SECTION LPCRITICAL_SECTION;
#endif

/* ===== Condition variable / SRW Lock ===== */
#ifndef CONDITION_VARIABLE_DEFINED
#define CONDITION_VARIABLE_DEFINED
typedef void *CONDITION_VARIABLE;
typedef void *PSRWLOCK;
#endif

#ifndef SRWLOCK_DEFINED
#define SRWLOCK_DEFINED
typedef void *SRWLOCK;
#endif

/* ===== SLIST ===== */
#ifndef SLIST_HEADER_DEFINED
#define SLIST_HEADER_DEFINED
typedef struct _SLIST_HEADER {
    uintptr_t Alignment;
    uintptr_t Region;
} SLIST_HEADER;
#endif

/* ===== RTL_RUN_ONCE ===== */
#ifndef RTL_RUN_ONCE_DEFINED
#define RTL_RUN_ONCE_DEFINED
typedef void *RTL_RUN_ONCE;
#endif

/* ===== Time functions ===== */
/* time_t and clock_t are owned by Bionic <time.h>; include it at the top, never redefine. */

/* ===== errno ===== */
#ifndef errno
#define errno (*__errno())
int *__errno(void);
#endif

/* ===== SEH ===== */
#ifndef EXCEPTION_EXECUTE_HANDLER
#define EXCEPTION_EXECUTE_HANDLER 1
#define EXCEPTION_CONTINUE_SEARCH 0
#define EXCEPTION_CONTINUE_EXECUTION -1
#endif

/* ===== DLL import/export ===== */
#ifndef DLL_IMPORT
#define DLL_IMPORT
#endif

#ifndef DLL_EXPORT
#define DLL_EXPORT
#endif

/* ===== Inline ===== */
#ifndef FORCEINLINE
#define FORCEINLINE inline
#endif

#ifndef INLINE
#define INLINE inline
#endif

/* ===== Restrict ===== */
#ifndef RESTRICT
#define RESTRICT __restrict
#endif

/* ===== Volatile ===== */
#ifndef VOLATILE
#define VOLATILE volatile
#endif

/* ===== SAL annotations (stubbed) ===== */
#ifndef _In_
#define _In_
#define _Out_
#define _In_opt_
#define _Out_opt_
#define _Inout_
#define _Inout_opt_
#define _Pre_satisfies_(x)
#define _Post_satisfies_(x)
#define _When_(x, y)
#define _Check_return_
#define _Success_(x)
#define _On_failure_(x)
#define _Deref_in_
#define _Deref_out_
#define _Deref_inout_
#define _Field_size_(x)
#define _Field_size_bytes_(x)
#define _Field_size_part_(x, y)
#define _Field_size_full_(x)
#define _Null_terminated_

/* ===== End of platform_types.h ===== */
#endif /* platform_types.h */
/* ===== Win32 API shims for ARM64 Android (no-op / POSIX / logging) ===== */
#ifndef VirtualProtect
#define VirtualProtect(addr, size, prot, old) ((old) ? (*(old) = 0, 1) : 1)
#endif
#ifndef PAGE_EXECUTE_READWRITE
#define PAGE_EXECUTE_READWRITE 7
#endif
#ifndef ExitProcess
#define ExitProcess(x) exit((int)(x))
#endif
#ifndef GetLocalTime
#define GetLocalTime(st) (memset((st), 0, sizeof(*(st))))
#endif
#ifndef _snprintf
#define _snprintf snprintf
#endif
#ifndef _scprintf
#define _scprintf(fmt, ...) 0
#endif
#ifndef GetModuleFileNameA
#define GetModuleFileNameA(h, buf, sz) ((buf) && (sz) ? ((buf)[0] = '\0', 0) : 0)
#endif
#ifndef SetCurrentDirectoryA
#define SetCurrentDirectoryA(d) 0
#endif
#ifndef MessageBoxA
#define MessageBoxA(a, b, c, d) (fprintf(stderr, "%s: %s\n", (c) ? (c) : "msg", (b) ? (b) : ""), 0)
#endif
#ifndef ShowCursor
#define ShowCursor(x) 0
#endif
#ifndef SetWindowTextA
#define SetWindowTextA(w, t) 0
#endif
#ifndef GetModuleHandleA
#define GetModuleHandleA(n) NULL
#endif
#ifndef LoadLibraryA
#define LoadLibraryA(n) NULL
#endif
#ifndef GetProcAddress
#define GetProcAddress(m, n) NULL
#endif
#ifndef FreeLibrary
#define FreeLibrary(m) 0
#endif
#ifndef GetLastError
#define GetLastError() errno
#endif
#ifndef FormatMessageA
#define FormatMessageA(...) 0
#endif
#ifndef CreateFileA
#define CreateFileA(...) ((void *)-1)
#endif
#ifndef WriteFile
#define WriteFile(...) 0
#endif
#ifndef CloseHandle
#define CloseHandle(...) 0
#endif
#ifndef GetCurrentThread
#define GetCurrentThread() NULL
#endif
#ifndef VirtualQuery
#define VirtualQuery(...) 0
#endif
#ifndef SetUnhandledExceptionFilter
#define SetUnhandledExceptionFilter(f) (f)
#endif
#ifndef RegOpenKeyExA
#define RegOpenKeyExA(...) 2
#endif
#ifndef RegQueryValueExA
#define RegQueryValueExA(...) 2
#endif
#ifndef RegCloseKey
#define RegCloseKey(...) 0
#endif
#ifndef LPBYTE
#define LPBYTE unsigned char *
#endif
#ifndef GetFileVersionInfoSizeA
#define GetFileVersionInfoSizeA(f, sz) 0
#endif
#ifndef GetFileVersionInfoA
#define GetFileVersionInfoA(f, hd, sz, b) 0
#endif
#ifndef VerQueryValueA
#define VerQueryValueA(b, s, pp, lsz) 0
#endif
#ifndef _splitpath
#define _splitpath(p, drv, dir, fn, ext) ((drv) && (((char *)(drv))[0] = '\0'), (dir) && (((char *)(dir))[0] = '\0'), (fn) && (((char *)(fn))[0] = '\0'), (ext) && (((char *)(ext))[0] = '\0'), 0)
#endif
#ifndef CreateDirectoryA
#define CreateDirectoryA(path, sa) (mkdir((path), 0755) == 0 ? 1 : 0)
#endif
#ifndef GetFileAttributesA
#define GetFileAttributesA(path) (access((path), F_OK) == 0 ? 0 : 0xFFFFFFFFu)
#endif
#ifndef SetFileAttributesA
#define SetFileAttributesA(path, attrs) 0
#endif
#ifndef INVALID_FILE_ATTRIBUTES
#define INVALID_FILE_ATTRIBUTES 0xFFFFFFFFu
#endif
#ifndef _stricmp
#define _stricmp strcasecmp
#endif
#ifndef InternetOpenUrlA
#define InternetOpenUrlA(a,b,c,d,e,f) NULL
#endif
#ifndef InternetCloseHandle
#define InternetCloseHandle(h) 0
#endif
#ifndef InternetReadFile
#define InternetReadFile(h,b,n,r) 0
#endif
#ifndef InternetSetFilePointer
/* the retail code passes the fifth argument (dwFlags); the stub took four */
#define InternetSetFilePointer(h,o,m,f,fl) 0
#endif
#ifndef InternetOpenA
#define InternetOpenA(a,b,c,d,e) NULL
#endif
#ifndef GetSystemTime
#define GetSystemTime(st) (memset((st),0,sizeof(*(st))))
#endif
#ifndef SystemTimeToFileTime
#define SystemTimeToFileTime(s,t) 0
#endif

#endif /* IGI2_PLATFORM_TYPES_H */
