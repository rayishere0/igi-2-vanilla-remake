/* Win32/POSIX compat for Android builds. Bionic provides POSIX APIs; this maps
   Win32 names/types used by decompiled code to Bionic equivalents or stubs.
   Do NOT reimplement sockets/files/timing - map to POSIX. */
#pragma once

#if defined(__ANDROID__) || defined(ANDROID)

#ifndef _GNU_SOURCE
#define _GNU_SOURCE
#endif

#include <sys/socket.h>
#include <sys/select.h>
#include <sys/time.h>
#include <sys/stat.h>
#include <sys/ioctl.h>
#include <sys/types.h>
#include <sys/system_properties.h>
#include <netinet/in.h>
#include <netinet/tcp.h>
#include <arpa/inet.h>
#include <netdb.h>
#include <unistd.h>
#include <fcntl.h>
#include <errno.h>
#include <dirent.h>
#include <time.h>
#include <strings.h>
#include <string.h>
#include <stdlib.h>
#include <stdio.h>
#include <stdint.h>
#include <ctype.h>

/* CRT _isctype compat */
#ifndef _UPPER
#define _UPPER 0x0001
#define _LOWER 0x0002
#define _DIGIT 0x0004
#define _SPACE 0x0008
#define _PUNCT 0x0010
#define _CONTROL 0x0020
#define _BLANK 0x0040
#define _HEX 0x0080
#define _LEADBYTE 0x8000
#define _ALPHA 0x0103
#endif

static inline int _isctype(int c, int desc) {
    if (c < 0 || c > 255) return 0;
    int ret = 0;
    if (isupper((unsigned char)c)) ret |= _UPPER;
    if (islower((unsigned char)c)) ret |= _LOWER;
    if (isdigit((unsigned char)c)) ret |= _DIGIT;
    if (isspace((unsigned char)c)) ret |= _SPACE;
    if (ispunct((unsigned char)c)) ret |= _PUNCT;
    if (iscntrl((unsigned char)c)) ret |= _CONTROL;
    if (c == ' ' || c == '\t')     ret |= _BLANK;
    if (isxdigit((unsigned char)c)) ret |= _HEX;
    if (isalpha((unsigned char)c)) ret |= 0x0100;
    return (ret & desc) != 0;
}

/* Decomp code uses `enum bool { false, true }`; NDK stdbool.h makes these macros. */
#ifdef bool
#undef bool
#endif
#ifdef true
#undef true
#endif
#ifdef false
#undef false
#endif

/* Undef platform_types.h stubs/macros that conflict with our definitions */
#ifdef GetModuleFileNameA
#undef GetModuleFileNameA
#endif
#ifdef MessageBoxA
#undef MessageBoxA
#endif
#ifdef CreateDirectoryA
#undef CreateDirectoryA
#endif
#ifdef GetFileAttributesA
#undef GetFileAttributesA
#endif
#ifdef SetFileAttributesA
#undef SetFileAttributesA
#endif
#ifdef OutputDebugStringA
#undef OutputDebugStringA
#endif
#ifdef DeleteFileA
#undef DeleteFileA
#endif
#ifdef MoveFileA
#undef MoveFileA
#endif
#ifdef RemoveDirectoryA
#undef RemoveDirectoryA
#endif
#ifdef CopyFileA
#undef CopyFileA
#endif
#ifdef FindFirstFileA
#undef FindFirstFileA
#endif
#ifdef FindNextFileA
#undef FindNextFileA
#endif
#ifdef FindClose
#undef FindClose
#endif
#ifdef CompareFileTime
#undef CompareFileTime
#endif
#ifdef GetTickCount
#undef GetTickCount
#endif
#ifdef Sleep
#undef Sleep
#endif
#ifdef strlwr
#undef strlwr
#endif
#ifdef strupr
#undef strupr
#endif
#ifdef GetLastError
#undef GetLastError
#endif
#ifdef CreateMutexA
#undef CreateMutexA
#endif
#ifdef RegOpenKeyExA
#undef RegOpenKeyExA
#endif
#ifdef RegQueryValueExA
#undef RegQueryValueExA
#endif
#ifdef RegCloseKey
#undef RegCloseKey
#endif
#ifdef RegCreateKeyExA
#undef RegCreateKeyExA
#endif
#ifdef RegSetValueExA
#undef RegSetValueExA
#endif
#ifdef GetComputerNameA
#undef GetComputerNameA
#endif
#ifdef timeGetTime
#undef timeGetTime
#endif

#ifdef __cplusplus
extern "C" {
#endif

/* ---- sockets ---- */
#ifndef SOCKET
typedef int SOCKET;
#endif
#ifndef INVALID_SOCKET
#define INVALID_SOCKET (-1)
#endif
#ifndef SOCKET_ERROR
#define SOCKET_ERROR (-1)
#endif
#ifndef WSAAPI
#define WSAAPI
#endif
#ifndef WINAPI
#define WINAPI
#endif
#ifndef PASCAL
#define PASCAL
#endif
#ifndef FAR
#define FAR
#endif

typedef struct WSAData {
    unsigned short wVersion;
    unsigned short wHighVersion;
    char szDescription[257];
    char szSystemStatus[129];
    unsigned short iMaxSockets;
    unsigned short iMaxUdpDg;
    char *lpVendorInfo;
} WSADATA, *LPWSADATA;

static inline int WSAStartup(unsigned short wVersionRequested, LPWSADATA lpWSAData) {
    (void)wVersionRequested;
    if (lpWSAData) { memset(lpWSAData, 0, sizeof(*lpWSAData)); lpWSAData->wVersion = wVersionRequested; }
    return 0;
}
static inline int WSACleanup(void) { return 0; }
static inline int WSAGetLastError(void) { return errno; }
static inline void WSASetLastError(int e) { errno = e; }

#ifndef closesocket
#define closesocket(fd) close(fd)
#endif
#ifndef ioctlsocket
#define ioctlsocket(fd, cmd, argp) ioctl((fd), (cmd), (argp))
#endif
#ifndef __WSAFDIsSet
#define __WSAFDIsSet(fd,set) FD_ISSET((fd),(set))
#endif
typedef struct sockaddr SOCKADDR;
typedef struct sockaddr_in SOCKADDR_IN;
typedef struct in_addr IN_ADDR;
typedef struct hostent HOSTENT;
typedef struct hostent *PHOSTENT;
typedef struct hostent FAR *LPHOSTENT;


#ifndef WSAEWOULDBLOCK
#define WSAEWOULDBLOCK EWOULDBLOCK
#endif
#ifndef WSAEINPROGRESS
#define WSAEINPROGRESS EINPROGRESS
#endif
#ifndef WSAECONNRESET
#define WSAECONNRESET ECONNRESET
#endif
#ifndef WSAENOTCONN
#define WSAENOTCONN ENOTCONN
#endif
#ifndef WSAECONNABORTED
#define WSAECONNABORTED ECONNABORTED
#endif
#ifndef WSAESHUTDOWN
#define WSAESHUTDOWN ESHUTDOWN
#endif
#ifndef WSAETIMEDOUT
#define WSAETIMEDOUT ETIMEDOUT
#endif
#ifndef WSAEADDRINUSE
#define WSAEADDRINUSE EADDRINUSE
#endif
#ifndef WSAEADDRNOTAVAIL
#define WSAEADDRNOTAVAIL EADDRNOTAVAIL
#endif
#ifndef WSAENETUNREACH
#define WSAENETUNREACH ENETUNREACH
#endif
#ifndef WSAEHOSTUNREACH
#define WSAEHOSTUNREACH EHOSTUNREACH
#endif
#ifndef WSAEMSGSIZE
#define WSAEMSGSIZE EMSGSIZE
#endif
#ifndef WSAEISCONN
#define WSAEISCONN EISCONN
#endif
#ifndef WSAEINVAL
#define WSAEINVAL EINVAL
#endif
#ifndef WSAEINTR
#define WSAEINTR EINTR
#endif
#ifndef WSAEAFNOSUPPORT
#define WSAEAFNOSUPPORT EAFNOSUPPORT
#endif

#ifndef INADDR_NONE
#define INADDR_NONE ((in_addr_t)0xffffffff)
#endif

/* Win32 winsock fd_set emulation */
struct fd_set {
    unsigned int fd_count;
    int fd_array[64];
};

static inline int _WSAFDIsSet(int fd, struct fd_set *set) {
    if (!set) return 0;
    for (unsigned int i = 0; i < set->fd_count; ++i) {
        if (set->fd_array[i] == fd) return 1;
    }
    return 0;
}
#ifndef __WSAFDIsSet
#define __WSAFDIsSet _WSAFDIsSet
#endif

static inline int win32_select(int nfds, struct fd_set *readfds, struct fd_set *writefds, struct fd_set *exceptfds, struct timeval *timeout) {
    fd_set rset, wset, eset;
    fd_set *pr = NULL, *pw = NULL, *pe = NULL;
    int maxfd = -1;
    if (readfds) {
        FD_ZERO(&rset);
        for (unsigned int i = 0; i < readfds->fd_count; i++) {
            int s = readfds->fd_array[i];
            if (s >= 0) {
                FD_SET(s, &rset);
                if (s > maxfd) maxfd = s;
            }
        }
        pr = &rset;
    }
    if (writefds) {
        FD_ZERO(&wset);
        for (unsigned int i = 0; i < writefds->fd_count; i++) {
            int s = writefds->fd_array[i];
            if (s >= 0) {
                FD_SET(s, &wset);
                if (s > maxfd) maxfd = s;
            }
        }
        pw = &wset;
    }
    if (exceptfds) {
        FD_ZERO(&eset);
        for (unsigned int i = 0; i < exceptfds->fd_count; i++) {
            int s = exceptfds->fd_array[i];
            if (s >= 0) {
                FD_SET(s, &eset);
                if (s > maxfd) maxfd = s;
            }
        }
        pe = &eset;
    }
    int res = select(maxfd + 1, pr, pw, pe, timeout);
    if (res > 0) {
        if (readfds) {
            unsigned int out_count = 0;
            for (unsigned int i = 0; i < readfds->fd_count; i++) {
                int s = readfds->fd_array[i];
                if (s >= 0 && FD_ISSET(s, &rset)) {
                    readfds->fd_array[out_count++] = s;
                }
            }
            readfds->fd_count = out_count;
        }
        if (writefds) {
            unsigned int out_count = 0;
            for (unsigned int i = 0; i < writefds->fd_count; i++) {
                int s = writefds->fd_array[i];
                if (s >= 0 && FD_ISSET(s, &wset)) {
                    writefds->fd_array[out_count++] = s;
                }
            }
            writefds->fd_count = out_count;
        }
        if (exceptfds) {
            unsigned int out_count = 0;
            for (unsigned int i = 0; i < exceptfds->fd_count; i++) {
                int s = exceptfds->fd_array[i];
                if (s >= 0 && FD_ISSET(s, &eset)) {
                    exceptfds->fd_array[out_count++] = s;
                }
            }
            exceptfds->fd_count = out_count;
        }
    }
    return res;
}
#define select win32_select

/* FIONBIO is in sys/ioctl.h on Bionic. */

/* Some Win32 code uses HOSTENT field names; Bionic provides them. */

/* ---- file/time Win32 helpers ---- */
#ifndef MAX_PATH
#define MAX_PATH 260
#endif

#ifndef IGI2_PLATFORM_TYPES_H
typedef struct _FILETIME {
    unsigned long dwLowDateTime;
    unsigned long dwHighDateTime;
} FILETIME, *LPFILETIME;
#endif

#ifndef IGI2_PLATFORM_TYPES_H
typedef struct _SECURITY_ATTRIBUTES {
    unsigned long nLength;
    void *lpSecurityDescriptor;
    int bInheritHandle;
} SECURITY_ATTRIBUTES, *LPSECURITY_ATTRIBUTES;
#endif

typedef struct _WIN32_FIND_DATAA {
    unsigned long dwFileAttributes;
    FILETIME ftCreationTime;
    FILETIME ftLastAccessTime;
    FILETIME ftLastWriteTime;
    unsigned long nFileSizeHigh;
    unsigned long nFileSizeLow;
    unsigned long dwReserved0;
    unsigned long dwReserved1;
    char cFileName[MAX_PATH];
    char cAlternateFileName[14];
} WIN32_FIND_DATAA, *LPWIN32_FIND_DATAA;

#ifndef FILE_ATTRIBUTE_DIRECTORY
#define FILE_ATTRIBUTE_DIRECTORY 0x10
#endif
#ifndef FILE_ATTRIBUTE_NORMAL
#define FILE_ATTRIBUTE_NORMAL 0x80
#endif
#ifndef FILE_ATTRIBUTE_READONLY
#define FILE_ATTRIBUTE_READONLY 0x01
#endif
#ifndef INVALID_FILE_ATTRIBUTES
#define INVALID_FILE_ATTRIBUTES ((unsigned long)-1)
#endif
#ifndef INVALID_HANDLE_VALUE
#define INVALID_HANDLE_VALUE ((void *)(intptr_t)-1)
#endif

typedef void *HANDLE;

static inline int GetFileTime(void *hFile, FILETIME *lpCreationTime, FILETIME *lpLastAccessTime, FILETIME *lpLastWriteTime) {
    if (lpCreationTime) { lpCreationTime->dwLowDateTime = 0; lpCreationTime->dwHighDateTime = 0; }
    if (lpLastAccessTime) { lpLastAccessTime->dwLowDateTime = 0; lpLastAccessTime->dwHighDateTime = 0; }
    if (lpLastWriteTime) { lpLastWriteTime->dwLowDateTime = 0; lpLastWriteTime->dwHighDateTime = 0; }
    return 1;
}

static inline int CompareFileTime(const FILETIME *a, const FILETIME *b) {
    if (a->dwHighDateTime < b->dwHighDateTime) return -1;
    if (a->dwHighDateTime > b->dwHighDateTime) return 1;
    if (a->dwLowDateTime < b->dwLowDateTime) return -1;
    if (a->dwLowDateTime > b->dwLowDateTime) return 1;
    return 0;
}

static inline int FileTimeToLocalFileTime(const FILETIME *lpFileTime, FILETIME *lpLocalFileTime) {
    if (lpFileTime && lpLocalFileTime) {
        *lpLocalFileTime = *lpFileTime;
    }
    return 1;
}

static inline int FileTimeToSystemTime(const FILETIME *lpFileTime, struct _SYSTEMTIME *lpSystemTime) {
    if (!lpFileTime || !lpSystemTime) return 0;
    unsigned long long ft = ((unsigned long long)lpFileTime->dwHighDateTime << 32) | lpFileTime->dwLowDateTime;
    time_t t = 0;
    if (ft >= 116444736000000000ULL) {
        t = (time_t)((ft - 116444736000000000ULL) / 10000000ULL);
    }
    struct tm tm_buf;
    gmtime_r(&t, &tm_buf);
    lpSystemTime->wYear = (uint16_t)(tm_buf.tm_year + 1900);
    lpSystemTime->wMonth = (uint16_t)(tm_buf.tm_mon + 1);
    lpSystemTime->wDayOfWeek = (uint16_t)tm_buf.tm_wday;
    lpSystemTime->wDay = (uint16_t)tm_buf.tm_mday;
    lpSystemTime->wHour = (uint16_t)tm_buf.tm_hour;
    lpSystemTime->wMinute = (uint16_t)tm_buf.tm_min;
    lpSystemTime->wSecond = (uint16_t)tm_buf.tm_sec;
    lpSystemTime->wMilliseconds = 0;
    return 1;
}

static inline int GetDateFormatA(unsigned int Locale, unsigned long dwFlags, const struct _SYSTEMTIME *lpDate, const char *lpFormat, char *lpDateStr, int cchDate) {
    if (!lpDateStr || cchDate <= 0) return 0;
    if (lpDate) {
        snprintf(lpDateStr, cchDate, "%04d-%02d-%02d", lpDate->wYear, lpDate->wMonth, lpDate->wDay);
    } else {
        lpDateStr[0] = '\0';
    }
    return (int)strlen(lpDateStr) + 1;
}

static inline int GetTimeFormatA(unsigned int Locale, unsigned long dwFlags, const struct _SYSTEMTIME *lpTime, const char *lpFormat, char *lpTimeStr, int cchTime) {
    if (!lpTimeStr || cchTime <= 0) return 0;
    if (lpTime) {
        snprintf(lpTimeStr, cchTime, "%02d:%02d:%02d", lpTime->wHour, lpTime->wMinute, lpTime->wSecond);
    } else {
        lpTimeStr[0] = '\0';
    }
    return (int)strlen(lpTimeStr) + 1;
}

static inline unsigned long GetTickCount(void) {
    struct timespec ts;
    clock_gettime(CLOCK_MONOTONIC, &ts);
    return (unsigned long)(ts.tv_sec * 1000u + ts.tv_nsec / 1000000u);
}

#ifndef Sleep
static inline void Sleep(unsigned long ms) {
    struct timespec ts;
    ts.tv_sec = ms / 1000u;
    ts.tv_nsec = (long)(ms % 1000u) * 1000000L;
    nanosleep(&ts, NULL);
}
#endif

#ifndef IGI2_PLATFORM_TYPES_H
typedef union _LARGE_INTEGER {
    struct { unsigned long LowPart; long HighPart; } u;
    struct { unsigned long LowPart; long HighPart; };
    long long QuadPart;
} LARGE_INTEGER;
#endif

static inline int QueryPerformanceCounter(LARGE_INTEGER *lp) {
    struct timespec ts;
    clock_gettime(CLOCK_MONOTONIC, &ts);
    lp->QuadPart = (long long)ts.tv_sec * 1000000000LL + ts.tv_nsec;
    return 1;
}
static inline int QueryPerformanceFrequency(LARGE_INTEGER *lp) {
    lp->QuadPart = 1000000000LL;
    return 1;
}

/* ---- registry stubs ---- */
typedef void *HKEY;
#ifndef HKEY_LOCAL_MACHINE
#define HKEY_LOCAL_MACHINE ((HKEY)(intptr_t)0x80000002L)
#endif
#ifndef HKEY_CURRENT_USER
#define HKEY_CURRENT_USER ((HKEY)(intptr_t)0x80000001L)
#endif
#ifndef KEY_READ
#define KEY_READ 0x20019
#endif
#ifndef KEY_WRITE
#define KEY_WRITE 0x20006
#endif
#ifndef REG_SZ
#define REG_SZ 1
#endif
#ifndef REG_DWORD
#define REG_DWORD 4
#endif
#ifndef ERROR_SUCCESS
#define ERROR_SUCCESS 0
#endif
#ifndef ERROR_FILE_NOT_FOUND
#define ERROR_FILE_NOT_FOUND 2
#endif

static inline long RegOpenKeyExA(HKEY h, const char *sub, unsigned long opts, unsigned long sam, HKEY *out) {
    (void)h; (void)sub; (void)opts; (void)sam; if (out) *out = NULL; return ERROR_FILE_NOT_FOUND;
}
static inline long RegQueryValueExA(HKEY h, const char *name, unsigned long *res, unsigned long *type, unsigned char *data, unsigned long *len) {
    (void)h; (void)name; (void)res; (void)type; (void)data; (void)len; return ERROR_FILE_NOT_FOUND;
}
static inline long RegCloseKey(HKEY h) { (void)h; return ERROR_SUCCESS; }
static inline long RegCreateKeyExA(HKEY h, const char *sub, unsigned long res, char *cls, unsigned long opts, unsigned long sam, void *sec, HKEY *out, unsigned long *disp) {
    (void)h; (void)sub; (void)res; (void)cls; (void)opts; (void)sam; (void)sec; if (out) *out = NULL; if (disp) *disp = 0; return ERROR_FILE_NOT_FOUND;
}
static inline long RegSetValueExA(HKEY h, const char *name, unsigned long res, unsigned long type, const unsigned char *data, unsigned long len) {
    (void)h; (void)name; (void)res; (void)type; (void)data; (void)len; return ERROR_FILE_NOT_FOUND;
}

/* ---- misc Win32 stubs ---- */
#ifndef HWND_BROADCAST
#define HWND_BROADCAST ((void*)0xffff)
#endif
#ifndef MB_OK
#define MB_OK 0
#endif
#ifndef MB_ICONERROR
#define MB_ICONERROR 0x10
#endif
#ifndef WM_USER
#define WM_USER 0x0400
#endif

#ifndef IGI2_PLATFORM_TYPES_H
typedef struct _SYSTEM_INFO {
    unsigned long dwOemId;
    unsigned long dwPageSize;
    void *lpMinimumApplicationAddress;
    void *lpMaximumApplicationAddress;
    unsigned long *dwActiveProcessorMask;
    unsigned long dwNumberOfProcessors;
    unsigned long dwProcessorType;
    unsigned long dwAllocationGranularity;
    unsigned short wProcessorLevel;
    unsigned short wProcessorRevision;
} SYSTEM_INFO, *LPSYSTEM_INFO;
#endif

static inline void GetSystemInfo(LPSYSTEM_INFO si) {
    if (si) { memset(si, 0, sizeof(*si)); si->dwPageSize = 4096; si->dwNumberOfProcessors = 1; }
}
static inline unsigned long GetModuleFileNameA(void *h, char *buf, unsigned long sz) {
    (void)h;
    if (!buf || !sz) return 0;
    ssize_t n = readlink("/proc/self/exe", buf, sz - 1);
    if (n < 0) { buf[0] = '\0'; return 0; }
    buf[n] = '\0';
    return (unsigned long)n;
}
static inline unsigned long GetLongPathNameA(const char *shortp, char *longp, unsigned long sz) {
    if (!shortp || !longp || !sz) return 0;
    strncpy(longp, shortp, sz - 1); longp[sz - 1] = '\0'; return (unsigned long)strlen(longp);
}
static inline unsigned int GetDriveTypeA(const char *root) { (void)root; return 3; /* DRIVE_FIXED */ }
static inline int GetVolumeInformationA(const char *root, char *vol, unsigned long volsz, unsigned long *serial, unsigned long *maxcomp, unsigned long *flags, char *fs, unsigned long fssz) {
    (void)root; if (vol && volsz) vol[0] = '\0'; if (serial) *serial = 0; if (maxcomp) *maxcomp = 255; if (flags) *flags = 0; if (fs && fssz) { strncpy(fs, "ext4", fssz-1); fs[fssz-1]='\0'; } return 1;
}
static inline int MessageBoxA(void *hwnd, const char *text, const char *caption, unsigned int type) {
    (void)hwnd; (void)type;
    fprintf(stderr, "MessageBoxA[%s]: %s\n", caption ? caption : "", text ? text : "");
    return 1;
}
static inline void OutputDebugStringA(const char *s) { if (s) fprintf(stderr, "%s", s); }
static inline void *CreateMutexA(void *attr, int initial, const char *name) { (void)attr; (void)initial; (void)name; return (void*)(intptr_t)1; }
static inline unsigned long GetLastError(void) { return (unsigned long)errno; }
static inline void *LoadIconA(void *inst, const char *name) { (void)inst; (void)name; return NULL; }
static inline unsigned int RegisterWindowMessageA(const char *s) { (void)s; return 0xC000; }
static inline int PostMessageA(void *hwnd, unsigned int msg, uintptr_t wp, intptr_t lp) { (void)hwnd; (void)msg; (void)wp; (void)lp; return 0; }
static inline int GetKeyboardState(unsigned char *state) { if (state) memset(state, 0, 256); return 1; }
static inline unsigned long timeGetTime(void) { return GetTickCount(); }

/* ---- file API stubs/mappings ---- */
typedef struct { DIR *d; char pattern[MAX_PATH]; char dir[MAX_PATH]; WIN32_FIND_DATAA data; int first; } IGI2_FIND_HANDLE;
static inline HANDLE FindFirstFileA(const char *pattern, WIN32_FIND_DATAA *fd) {
    if (!pattern || !fd) return INVALID_HANDLE_VALUE;
    memset(fd, 0, sizeof(*fd));
    IGI2_FIND_HANDLE *h = (IGI2_FIND_HANDLE*)calloc(1, sizeof(*h));
    if (!h) return INVALID_HANDLE_VALUE;
    strncpy(h->pattern, pattern, MAX_PATH-1);
    const char *slash = strrchr(pattern, '/');
    const char *bslash = strrchr(pattern, '\\');
    const char *sep = slash > bslash ? slash : bslash;
    if (sep) { size_t n = (size_t)(sep - pattern); if (n >= MAX_PATH) n = MAX_PATH-1; memcpy(h->dir, pattern, n); h->dir[n] = '\0'; }
    else { strcpy(h->dir, "."); }
    h->d = opendir(h->dir[0] ? h->dir : ".");
    if (!h->d) { free(h); return INVALID_HANDLE_VALUE; }
    struct dirent *de;
    while ((de = readdir(h->d)) != NULL) {
        if (strcmp(de->d_name, ".") == 0 || strcmp(de->d_name, "..") == 0) continue;
        strncpy(fd->cFileName, de->d_name, MAX_PATH-1);
        fd->dwFileAttributes = (de->d_type == DT_DIR) ? FILE_ATTRIBUTE_DIRECTORY : FILE_ATTRIBUTE_NORMAL;
        h->data = *fd;
        return (HANDLE)h;
    }
    closedir(h->d); free(h); return INVALID_HANDLE_VALUE;
}
static inline int FindNextFileA(HANDLE hh, WIN32_FIND_DATAA *fd) {
    IGI2_FIND_HANDLE *h = (IGI2_FIND_HANDLE*)hh;
    if (!h || !h->d || !fd) return 0;
    struct dirent *de;
    while ((de = readdir(h->d)) != NULL) {
        if (strcmp(de->d_name, ".") == 0 || strcmp(de->d_name, "..") == 0) continue;
        memset(fd, 0, sizeof(*fd));
        strncpy(fd->cFileName, de->d_name, MAX_PATH-1);
        fd->dwFileAttributes = (de->d_type == DT_DIR) ? FILE_ATTRIBUTE_DIRECTORY : FILE_ATTRIBUTE_NORMAL;
        h->data = *fd;
        return 1;
    }
    return 0;
}
static inline int FindClose(HANDLE hh) {
    IGI2_FIND_HANDLE *h = (IGI2_FIND_HANDLE*)hh;
    if (!h) return 0;
    if (h->d) closedir(h->d);
    free(h);
    return 1;
}
static inline int DeleteFileA(const char *path) { return path ? unlink(path) == 0 : 0; }
static inline int MoveFileA(const char *src, const char *dst) { return (src && dst) ? rename(src, dst) == 0 : 0; }
static inline int CreateDirectoryA(const char *path, void *sec) { (void)sec; return path ? mkdir(path, 0755) == 0 : 0; }
static inline int RemoveDirectoryA(const char *path) { return path ? rmdir(path) == 0 : 0; }
static inline int SetFileAttributesA(const char *path, unsigned long attrs) {
    if (!path) return 0;
    if (attrs & FILE_ATTRIBUTE_READONLY) return chmod(path, 0444) == 0;
    return chmod(path, 0644) == 0;
}
static inline unsigned long GetFileAttributesA(const char *fpath) {
    struct stat st;
    if (!fpath || stat(fpath, &st) != 0) return INVALID_FILE_ATTRIBUTES;
    unsigned long a = FILE_ATTRIBUTE_NORMAL;
    if (S_ISDIR(st.st_mode)) a |= FILE_ATTRIBUTE_DIRECTORY;
    if (access(fpath, W_OK) != 0) a |= FILE_ATTRIBUTE_READONLY;
    return a;
}
static inline int CopyFileA(const char *src, const char *dst, int failIfExists) {
    if (!src || !dst) return 0;
    if (failIfExists) { struct stat st; if (stat(dst, &st) == 0) return 0; }
    FILE *in = fopen(src, "rb"); if (!in) return 0;
    FILE *out = fopen(dst, "wb"); if (!out) { fclose(in); return 0; }
    char buf[4096]; size_t n; int ok = 1;
    while ((n = fread(buf, 1, sizeof(buf), in)) > 0) { if (fwrite(buf, 1, n, out) != n) { ok = 0; break; } }
    fclose(in); fclose(out);
    return ok;
}
static inline int GetComputerNameA(char *buf, unsigned long *sz) {
    if (!buf || !sz || *sz == 0) return 0;
    if (gethostname(buf, *sz) != 0) { strncpy(buf, "android", *sz-1); buf[*sz-1]='\0'; }
    *sz = (unsigned long)strlen(buf);
    return 1;
}

/* ---- string helpers ---- */
static inline char *strlwr(char *s) { if (s) for (char *p=s; *p; ++p) *p = (char)tolower((unsigned char)*p); return s; }
static inline char *strupr(char *s) { if (s) for (char *p=s; *p; ++p) *p = (char)toupper((unsigned char)*p); return s; }

/* ---- MSVC intrinsics & misc Win32 ---- */
static inline unsigned char _BitScanReverse(unsigned int *index, unsigned int mask) {
    if (!mask) return 0;
    *index = 31 - __builtin_clz(mask);
    return 1;
}

static inline unsigned char _BitScanForward(unsigned int *index, unsigned int mask) {
    if (!mask) return 0;
    *index = (unsigned int)__builtin_ctz(mask);
    return 1;
}

static inline uint32_t mciSendCommandA(uint32_t mciId, uint32_t uMsg, uintptr_t dwParam1, uintptr_t dwParam2) {
    return 0;
}

/* ---- Win32 Window / Message stubs ---- */
static inline int GetSystemMetrics(int nIndex) { (void)nIndex; return 0; }
static inline long GetWindowLongA(void *hWnd, int nIndex) { (void)hWnd; (void)nIndex; return 0; }
static inline int UpdateWindow(void *hWnd) { (void)hWnd; return 1; }
static inline void *SetFocus(void *hWnd) { (void)hWnd; return nullptr; }
struct tagMSG;
struct tagRECT;
static inline int PeekMessageA(struct tagMSG *lpMsg, void *hWnd, unsigned int wMsgFilterMin, unsigned int wMsgFilterMax, unsigned int wRemoveMsg) { return 0; }
static inline int GetMessageA(struct tagMSG *lpMsg, void *hWnd, unsigned int wMsgFilterMin, unsigned int wMsgFilterMax) { return 0; }
static inline LRESULT DefWindowProcA(void *hWnd, unsigned int msg, WPARAM wParam, LPARAM lParam) { return 0; }
static inline int TranslateMessage(const struct tagMSG *lpMsg) { return 0; }
static inline long DispatchMessageA(const struct tagMSG *lpMsg) { return 0; }
static inline int GetWindowRect(void *hWnd, struct tagRECT *lpRect) { if (lpRect) memset(lpRect, 0, sizeof(*lpRect)); return 1; }
static inline int GetClientRect(void *hWnd, struct tagRECT *lpRect) { (void)hWnd; if (lpRect) memset(lpRect, 0, sizeof(*lpRect)); return 1; }
static inline long SetWindowLongA(void *hWnd, int nIndex, long dwNewLong) { return 0; }
static inline int AdjustWindowRect(struct tagRECT *lpRect, unsigned int dwStyle, int bMenu) { return 1; }
static inline int SetWindowPos(void *hWnd, void *hWndInsertAfter, int X, int Y, int cx, int cy, unsigned int uFlags) { return 1; }
static inline int InvalidateRect(void *hWnd, const struct tagRECT *lpRect, int bErase) { return 1; }
static inline int32_t CoCreateInstance(const void *rclsid, void *pUnkOuter, uint32_t dwClsContext, const void *riid, void **ppv) {
    (void)rclsid; (void)pUnkOuter; (void)dwClsContext; (void)riid;
    if (ppv) *ppv = NULL;
    return E_NOINTERFACE;
}
static inline int GetLocaleInfoA(uint32_t locale, uint32_t lcType, char *lpLCData, int cchData) {
    (void)locale; (void)lcType; (void)lpLCData; (void)cchData;
    return 0;
}

/* ---- DirectInput 8 COM interfaces ---- */
struct _DIACTIONFORMATA;
struct _DICONFIGUREDEVICESPARAMSA;
struct _DIDEVICEOBJECTINSTANCEA;
struct DIDEVICEINSTANCEA;
struct DIDEVCAPS;
struct DIPROPHEADER;
struct DIDEVICEOBJECTDATA;
struct _DIDATAFORMAT;
struct DIEFFECT;
struct IDirectInputEffect;
struct DIEFFECTINFOA;
struct DIEFFESCAPE;
struct _DIFILEEFFECT;
struct _DIDEVICEIMAGEINFOHEADERA;

struct IDirectInputDevice8A;
struct IDirectInput8A;

struct IDirectInput8AVtbl {
    int (*QueryInterface)(struct IDirectInput8A *, const struct _GUID *const, void **);
    unsigned long (*AddRef)(struct IDirectInput8A *);
    unsigned long (*Release)(struct IDirectInput8A *);
    int (*CreateDevice)(struct IDirectInput8A *, const struct _GUID *, struct IDirectInputDevice8A **, struct IUnknown *);
    int (*EnumDevices)(struct IDirectInput8A *, unsigned int, int (*)(const struct DIDEVICEINSTANCEA *, void *), void *, unsigned int);
    int (*GetDeviceStatus)(struct IDirectInput8A *, const struct _GUID *);
    int (*RunControlPanel)(struct IDirectInput8A *, struct HWND__ *, unsigned int);
    int (*Initialize)(struct IDirectInput8A *, struct HINSTANCE__ *, unsigned int);
    int (*FindDevice)(struct IDirectInput8A *, const struct _GUID *, const char *, struct _GUID *);
    int (*EnumDevicesBySemantics)(struct IDirectInput8A *, const char *, struct _DIACTIONFORMATA *, int (*)(const struct DIDEVICEINSTANCEA *, struct IDirectInputDevice8A *, unsigned int, unsigned int, void *), void *, unsigned int);
    int (*ConfigureDevices)(struct IDirectInput8A *, int (*)(struct IUnknown *, void *), struct _DICONFIGUREDEVICESPARAMSA *, unsigned int, void *);
};

struct IDirectInput8A {
    struct IDirectInput8AVtbl *lpVtbl;
};

struct IDirectInputDevice8AVtbl {
    int (*QueryInterface)(struct IDirectInputDevice8A *, const struct _GUID *const, void **);
    unsigned long (*AddRef)(struct IDirectInputDevice8A *);
    unsigned long (*Release)(struct IDirectInputDevice8A *);
    int (*GetCapabilities)(struct IDirectInputDevice8A *, struct DIDEVCAPS *);
    int (*EnumObjects)(struct IDirectInputDevice8A *, int (*)(const struct _DIDEVICEOBJECTINSTANCEA *, void *), void *, unsigned int);
    int (*GetProperty)(struct IDirectInputDevice8A *, const struct _GUID *, struct DIPROPHEADER *);
    int (*SetProperty)(struct IDirectInputDevice8A *, const struct _GUID *, const struct DIPROPHEADER *);
    int (*Acquire)(struct IDirectInputDevice8A *);
    int (*Unacquire)(struct IDirectInputDevice8A *);
    int (*GetDeviceState)(struct IDirectInputDevice8A *, unsigned int, void *);
    int (*GetDeviceData)(struct IDirectInputDevice8A *, unsigned int, struct DIDEVICEOBJECTDATA *, unsigned int *, unsigned int);
    int (*SetDataFormat)(struct IDirectInputDevice8A *, const struct _DIDATAFORMAT *);
    int (*SetEventNotification)(struct IDirectInputDevice8A *, void *);
    int (*SetCooperativeLevel)(struct IDirectInputDevice8A *, struct HWND__ *, unsigned int);
    int (*GetObjectInfo)(struct IDirectInputDevice8A *, struct _DIDEVICEOBJECTINSTANCEA *, unsigned int, unsigned int);
    int (*GetDeviceInfo)(struct IDirectInputDevice8A *, struct DIDEVICEINSTANCEA *);
    int (*RunControlPanel)(struct IDirectInputDevice8A *, struct HWND__ *, unsigned int);
    int (*Initialize)(struct IDirectInputDevice8A *, struct HINSTANCE__ *, unsigned int, const struct _GUID *);
    int (*CreateEffect)(struct IDirectInputDevice8A *, const struct _GUID *, const struct DIEFFECT *, struct IDirectInputEffect **, struct IUnknown *);
    int (*EnumEffects)(struct IDirectInputDevice8A *, int (*)(const struct DIEFFECTINFOA *, void *), void *, unsigned int);
    int (*GetEffectInfo)(struct IDirectInputDevice8A *, struct DIEFFECTINFOA *, const struct _GUID *);
    int (*GetForceFeedbackState)(struct IDirectInputDevice8A *, unsigned int *);
    int (*SendForceFeedbackCommand)(struct IDirectInputDevice8A *, unsigned int);
    int (*EnumCreatedEffectObjects)(struct IDirectInputDevice8A *, int (*)(struct IDirectInputEffect *, void *), void *, unsigned int);
    int (*Escape)(struct IDirectInputDevice8A *, struct DIEFFESCAPE *);
    int (*Poll)(struct IDirectInputDevice8A *);
    int (*SendDeviceData)(struct IDirectInputDevice8A *, unsigned int, const struct DIDEVICEOBJECTDATA *, unsigned int *, unsigned int);
    int (*EnumEffectsInFile)(struct IDirectInputDevice8A *, const char *, int (*)(const struct _DIFILEEFFECT *, void *), void *, unsigned int);
    int (*WriteEffectToFile)(struct IDirectInputDevice8A *, const char *, unsigned int, struct _DIFILEEFFECT *, unsigned int);
    int (*BuildActionMap)(struct IDirectInputDevice8A *, struct _DIACTIONFORMATA *, const char *, unsigned int);
    int (*SetActionMap)(struct IDirectInputDevice8A *, struct _DIACTIONFORMATA *, const char *, unsigned int);
    int (*GetImageInfo)(struct IDirectInputDevice8A *, struct _DIDEVICEIMAGEINFOHEADERA *);
};

struct IDirectInputDevice8A {
    struct IDirectInputDevice8AVtbl *lpVtbl;
};

#ifdef __cplusplus
}
#endif

#endif /* __ANDROID__ */
