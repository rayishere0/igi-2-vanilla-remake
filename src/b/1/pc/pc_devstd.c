/* b/1/pc/pc_devstd.c -- decompiled from the retail exe; do not edit (see overrides/). */
#include "igi2.h"
#ifdef __ANDROID__
#include <android/log.h>
#include <unistd.h>
#include "android_d3d8.h"
#endif

// source: b/1/pc/pc_devstd.c:66  [size]
int __cdecl devSTD_CheckAndCreateDir(char *zDrive, char *zDir)
{
  char zPath[260];
  char zTempPath[260];
  struct _WIN32_FIND_DATAA tFindData;
  HANDLE FirstFileA;

  if ( !zDrive || !zDir )
    return 0;

  snprintf(zPath, sizeof(zPath), "%s%s", zDrive, zDir);
  size_t len = strlen(zPath);
  if ( len > 0 && zPath[len - 1] != '/' && zPath[len - 1] != '\\' )
  {
    strncat(zPath, "\\", sizeof(zPath) - strlen(zPath) - 1);
  }
  strncat(zPath, "*.*", sizeof(zPath) - strlen(zPath) - 1);

  FirstFileA = FindFirstFileA(zPath, &tFindData);
  if ( FirstFileA != (HANDLE)-1 && FirstFileA != INVALID_HANDLE_VALUE )
  {
    FindClose(FirstFileA);
    return 1;
  }

  int v14 = strlen(zDir);
  if ( v14 <= 0 )
    return 0;

  int v16 = v14 - 2;
  if ( v16 > 0 )
  {
    while ( v16 > 0 )
    {
      if ( zDir[v16] == '/' || zDir[v16] == '\\' )
        break;
      --v16;
    }
    ++v16;
  }
  if ( v16 < 0 )
    v16 = 0;

  strncpy(zTempPath, zDir, sizeof(zTempPath) - 1);
  zTempPath[sizeof(zTempPath) - 1] = '\0';
  if ( (size_t)v16 < sizeof(zTempPath) )
    zTempPath[v16] = 0;

  if ( devSTD_CheckAndCreateDir(zDrive, zTempPath) )
  {
    snprintf(zPath, sizeof(zPath), "%s%s", zDrive, zDir);
    struct _SECURITY_ATTRIBUTES tSecurityAttributes;
    tSecurityAttributes.lpSecurityDescriptor = nullptr;
    tSecurityAttributes.bInheritHandle = 0;
    tSecurityAttributes.nLength = sizeof(tSecurityAttributes);
    return CreateDirectoryA(zPath, &tSecurityAttributes);
  }
  return 0;
}

// source: b/1/pc/pc_devstd.c:141  [anchor-mhash]
void __cdecl devSTD_CreateDir(char *zFilename)
{
  #pragma pack(push, 1)
  union
  {
    struct { char zDrive[4]; };
    struct { char igi2_o1[4]; char zDir[256]; };
    char igi2_extent[260];
  } igi2_frame; // the original stack frame: every local at its own offset
  #pragma pack(pop)

  splitpath(zFilename, igi2_frame.zDrive, igi2_frame.zDir, nullptr, nullptr);
  devSTD_CheckAndCreateDir(igi2_frame.zDrive, igi2_frame.zDir);
}

// source: b/1/pc/pc_devstd.c:159  [anchor-caller]
void __cdecl devSTD_Remove(int eDevice, char *zFilename)
{
  remove(zFilename);
}

// source: b/1/pc/pc_devstd.c:180  [size]
int __cdecl devSTD_DirList(
        int eDeviceID,
        char *zPath,
        void (__cdecl *pfCallback)(struct FileDirListCallbackContext_s *, void *),
        void *pxContext)
{
  int nCount = 0;
  char zSearchPath[260];
  char zFilename[260];
  const char *zAppend;
  struct _WIN32_FIND_DATAA tFindData;
  struct FileDirListCallbackContext_s tContext;
  HANDLE hSearch;

  if ( !zPath )
    return 0;

  strncpy(zSearchPath, zPath, sizeof(zSearchPath) - 1);
  zSearchPath[sizeof(zSearchPath) - 1] = '\0';

  size_t len = strlen(zSearchPath);
  if ( len > 0 && (zSearchPath[len - 1] == '/' || zSearchPath[len - 1] == '\\') )
  {
    zAppend = "";
  }
  else
  {
    zAppend = "/";
  }

  strncat(zSearchPath, zAppend, sizeof(zSearchPath) - strlen(zSearchPath) - 1);
  strncat(zSearchPath, "*.*", sizeof(zSearchPath) - strlen(zSearchPath) - 1);

  hSearch = FindFirstFileA(zSearchPath, &tFindData);
  if ( hSearch == (HANDLE)-1 || hSearch == INVALID_HANDLE_VALUE )
    return 0;

  const char *zDevicename = File_atDevice[eDeviceID].zDevicename;
  if ( !zDevicename )
    zDevicename = "";

  do
  {
    if ( tFindData.cFileName[0] != '.' )
    {
      snprintf(zFilename, sizeof(zFilename), "%s%s%s%s", zDevicename, zPath, zAppend, tFindData.cFileName);
      tContext.zFilename = zFilename;
      tContext.nSize = tFindData.nFileSizeLow;
      tContext.isDirectory = (tFindData.dwFileAttributes & 0x10) ? true : false;

      if ( pfCallback )
        pfCallback(&tContext, pxContext);
      nCount++;
    }
  }
  while ( FindNextFileA(hSearch, &tFindData) );

  FindClose(hSearch);
  return nCount;
}

// source: b/1/pc/pc_devstd.c:256  [anchor-caller]
struct File_s *__cdecl devSTD_New(int eDeviceID, char *zFilename, int bOpenMode)
{
  char Drive[4];
  char Dir[256];
  int v3; // esi
  struct devSTDfile *v5; // esi
  char *v7; // edi
  FILE *v8; // eax

  v5 = nullptr;
  for ( v3 = 0; v3 < 16; ++v3 )
  {
    if ( !devSTD_atFile[v3].isUsed )
    {
      v5 = &devSTD_atFile[v3];
      break;
    }
  }
  if ( !v5 )
  {
#ifdef __ANDROID__
    Igi2_RendererBreadcrumbV5("devSTD_New: no free file slot");
#endif
    return nullptr;
  }
  if ( bOpenMode == 1 )
  {
    v7 = "rb";
  }
  else
  {
    if ( bOpenMode == 2 )
    {
      v7 = "wb";
    }
    else
    {
      if ( bOpenMode != 3 )
      {
        LDebug_Warning("devSTD_New: invalid openmode (%X) for file %s, returning NULL", bOpenMode, zFilename);
        return nullptr;
      }
      v7 = "w+b";
    }
    splitpath(zFilename, Drive, Dir, nullptr, nullptr);
    devSTD_CheckAndCreateDir(Drive, Dir);
  }
  v8 = fopen(zFilename, v7);
#ifdef __ANDROID__
  if (!v8) { char cwd[512] = {0}; getcwd(cwd, sizeof(cwd)); __android_log_print(ANDROID_LOG_WARN, "IGI2", "devSTD fopen failed path=\"%s\" mode=%s cwd=\"%s\" errno=%d", zFilename, v7, cwd, errno); }
#endif
  if ( !v8 )
    return nullptr;
  v5->bOpenMode = bOpenMode;
  v5->ptFILE = v8;
  v5->isUsed = 1;
  v5->eError = FILE_ERROR_NONE;
  v5->eStatus = FILE_STATUS_READY;
  return &v5->tFile;
}

// source: b/1/pc/pc_devstd.c:326  [size]
void __cdecl devSTD_Delete(int eDeviceID, struct File_s *ptFile)
{
  /* Retail IDA wrote this as ptFile[1].nAsyncBytesRead: on 32-bit that
   * offset (284 + 16) was devSTDfile.isUsed.  On LP64 File_s grows to 296
   * and the same expression lands on bOpenMode, so isUsed stayed set and
   * every closed file leaked one of the 16 devSTD slots for good. */
  ((struct devSTDfile *)ptFile)->isUsed = 0;
  fclose(((struct devSTDfile *)ptFile)->ptFILE);
}

// source: b/1/pc/pc_devstd.c:346  [anchor-mhash]
unsigned int __cdecl devSTD_Read(int eDeviceID, struct File_s *ptFile, void *pxBuffer, unsigned int nBytes)
{
  unsigned int result; // eax
  int i; // ebx

  result = 0;
  for ( i = 0; i < 10; ++i )
  {
    result = fread(pxBuffer, nBytes, 1u, ((struct devSTDfile *)ptFile)->ptFILE);
    if ( !result && (feof(((struct devSTDfile *)ptFile)->ptFILE)) != 0 )
      return 0;
    if ( result )
      return result;
  }
  return result;
}

// source: b/1/pc/pc_devstd.c:385  [anchor-mhash]
unsigned int __cdecl devSTD_Write(int eDeviceID, struct File_s *ptFile, void *pxBuffer, unsigned int nBytes)
{
  return fwrite(pxBuffer, nBytes, 1u, ((struct devSTDfile *)ptFile)->ptFILE);
}

// source: b/1/pc/pc_devstd.c:403  [anchor-strings]
int __cdecl devSTD_Seek(int eDeviceID, struct File_s *ptFile, int nOffset, int eOrigin)
{
  int v5; // [esp-4h] [ebp-4h]

  if ( eOrigin )
  {
    if ( eOrigin == 1 )
    {
      v5 = 1;
    }
    else
    {
      if ( eOrigin != 2 )
      {
        LDebug_Error("Unkown seek origin");
        abort();
      }
      v5 = 2;
    }
  }
  else
  {
    v5 = 0;
  }
  fseek(((struct devSTDfile *)ptFile)->ptFILE, nOffset, v5);
  return 0;
}

// source: b/1/pc/pc_devstd.c:441  [anchor-caller]
unsigned int __cdecl devSTD_GetSize(int eDeviceID, struct File_s *ptFile)
{
  FILE *v2; // esi
  int v3; // edi
  unsigned int v4; // ebx

  v2 = ((struct devSTDfile *)ptFile)->ptFILE;
  v3 = ftell(v2);
  fseek(v2, 0, 2);
  v4 = ftell(v2);
  fseek(v2, v3, 0);
  return v4;
}

// source: b/1/pc/pc_devstd.c:471  [anchor-caller]
int __cdecl devSTD_GetPos(int eDeviceID, struct File_s *ptFile)
{
  return ftell(((struct devSTDfile *)ptFile)->ptFILE);
}

// source: b/1/pc/pc_devstd.c:487  [size]
enum bool __cdecl devSTD_isEOF(int eDeviceID, struct File_s *ptFile)
{
  return feof(((struct devSTDfile *)ptFile)->ptFILE);
}

// source: b/1/pc/pc_devstd.c:503  [size]
enum FileStatus_e __cdecl devSTD_GetStatus(int eDeviceID, struct File_s *ptFile)
{
  return ((struct devSTDfile *)ptFile)->eStatus;
}

// source: b/1/pc/pc_devstd.c:519  [size]
enum FileError_e __cdecl devSTD_GetError(int eDeviceID, struct File_s *ptFile)
{
  return ((struct devSTDfile *)ptFile)->eError;
}

// source: b/1/pc/pc_devstd.c:535  [anchor-mhash]
int __cdecl devSTD_Sync(int eDeviceID, struct File_s *ptFile, enum FileSyncMode_e eSyncMode)
{
  if ( eSyncMode == FILE_SYNC_FLUSH )
    return fflush(((struct devSTDfile *)ptFile)->ptFILE);
  else
    return 0;
}

// source: b/1/pc/pc_devstd.c:565  [anchor-mhash]
int __cdecl devSTD_printf(int eDeviceID, struct File_s *ptFile, char *zFormat, char *arg)
{
  return vfprintf(((struct devSTDfile *)ptFile)->ptFILE, zFormat, *(va_list *)arg);
}

// source: b/1/pc/pc_devstd.c:587  [size]
int __cdecl devSTD_GetFileTime(int eDeviceID, struct FileTime_s *ptFileTime, char *zFilename)
{
  HANDLE FileA; // eax
  void *v4; // esi

  ptFileTime->tFileTime.dwLowDateTime = 0;
  ptFileTime->tFileTime.dwHighDateTime = 0;
  FileA = CreateFileA(zFilename, 0, 0, nullptr, 3u, 0x80u, nullptr);
  v4 = FileA;
  if ( FileA == (HANDLE)-1 )
    return -1;
  GetFileTime(FileA, nullptr, nullptr, &ptFileTime->tFileTime);
  CloseHandle(v4);
  return 0;
}

// source: b/1/pc/pc_devstd.c:617  [anchor-callee]
int __cdecl devSTD_NewDevice(char *zDevicename)
{
  int result; // eax
  int v3; // ecx

  result = File_eFreeDeviceID;
  File_atDevice[File_eFreeDeviceID].eDeviceID = File_eFreeDeviceID;
  File_eFreeDeviceID = result + 1;
  v3 = result;
  File_atDevice[v3].pfNewDevice = (int (*)(const char *))devSTD_NewDevice;
  File_atDevice[v3].pfDeleteDevice = (void (__cdecl *)(int))devSTD_DeleteDevice;
  File_atDevice[v3].pfNew = (struct File_s *(*)(int, const char *, int))devSTD_New;
  File_atDevice[v3].pfDelete = devSTD_Delete;
  File_atDevice[v3].pfRead = devSTD_Read;
  File_atDevice[v3].pfWrite = (unsigned int (*)(int, struct File_s *, const void *, unsigned int))devSTD_Write;
  File_atDevice[v3].pfSeek = devSTD_Seek;
  File_atDevice[v3].pfGetPos = devSTD_GetPos;
  File_atDevice[v3].pfGetSize = devSTD_GetSize;
  File_atDevice[v3].pfisEOF = (enum bool (__cdecl *)(int, struct File_s *))devSTD_isEOF;
  File_atDevice[v3].pfGetStatus = (enum FileStatus_e (__cdecl *)(int, struct File_s *))devSTD_GetStatus;
  File_atDevice[v3].pfGetError = (enum FileError_e (__cdecl *)(int, struct File_s *))devSTD_GetError;
  File_atDevice[v3].pfSync = devSTD_Sync;
  File_atDevice[v3].pfDirList = (int (*)(int, const char *, void (*)(struct FileDirListCallbackContext_s *, void *), void *))devSTD_DirList;
  File_atDevice[v3].pfGetFileTime = (int (*)(int, struct FileTime_s *, const char *))devSTD_GetFileTime;
  File_atDevice[v3].pfRemove = (void (*)(int, const char *))devSTD_Remove;
  File_atDevice[v3].pfPrintf = (int (*)(int, struct File_s *, const char *, char *))devSTD_printf;
  strcpy(File_atDevice[result].zDevicename, zDevicename);
  for ( int i = 0; i < 16; ++i )
    devSTD_atFile[i].isUsed = 0;
  return result;
}

// source: b/1/pc/pc_devstd.c:667  [size]
void __cdecl devSTD_DeleteDevice(int eDeviceID)
{
  ;
}
