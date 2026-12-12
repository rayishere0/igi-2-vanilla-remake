/* b/1/pc/pc_devnet.c -- decompiled from the retail exe; do not edit (see overrides/). */
#include "igi2.h"

// source: b/1/pc/pc_devnet.c:71  [anchor-mhash]
struct File_s *__cdecl devNET_New(int eDeviceID, char *zFilename, int bOpenMode)
{
  int v3; // esi
  int *p_isUsed; // eax
  struct devNETfile *ptSTDfile; // [esp+4h] [ebp-4h]
  struct devNETfile *v5 = nullptr;

  for (v3 = 0; v3 < 16; ++v3)
  {
    if ( !devNET_atFile[v3].isUsed )
    {
      v5 = &devNET_atFile[v3];
      break;
    }
  }
  if ( !v5 )
    v5 = ptSTDfile;
LABEL_6:
  if ( !v5 )
    return nullptr;
  v5->hFile = InternetOpenUrlA(devNET_hInternetConnection, zFilename, nullptr, 0, 0x40000000u, 0);
  if ( !v5->hFile )
    return nullptr;
  v5->bOpenMode = bOpenMode;
  v5->isUsed = 1;
  v5->eError = 0;
  v5->eStatus = 0;
  v5->nPosition = 0;
  return (struct File_s *)v5;
}

// source: b/1/pc/pc_devnet.c:120  [anchor-mhash]
void __cdecl devNET_Delete(int eDeviceID, struct File_s *ptFile)
{
  struct devNETfile *pt = (struct devNETfile *)ptFile;
  InternetCloseHandle((HINTERNET)pt->hFile);
  pt->hFile = nullptr;
}

// source: b/1/pc/pc_devnet.c:138  [anchor-mhash]
unsigned int __cdecl devNET_Read(int eDeviceID, struct File_s *ptFile, void *pxBuffer, unsigned int nBytes)
{
  struct devNETfile *pt = (struct devNETfile *)ptFile;
  unsigned int v4; // edi
  unsigned int result; // eax

  v4 = nBytes;
  InternetReadFile((HINTERNET)pt->hFile, pxBuffer, nBytes, &nBytes);
  result = nBytes;
  if ( nBytes < v4 )
    pt->tFile.isAsyncReadComplete = true;
  pt->tFile.nAsyncBytesRead += result;
  return result;
}

// source: b/1/pc/pc_devnet.c:165  [anchor-strings]
__declspec(noreturn) void devNET_Write()
{
  LDebug_Error("UNABLE TO WRITE TO FILE");
  abort();
}

// source: b/1/pc/pc_devnet.c:179  [anchor-mhash]
int __cdecl devNET_Seek(int eDeviceID, struct File_s *ptFile, int nOffset, int eOrigin)
{
  struct devNETfile *pt = (struct devNETfile *)ptFile;
  if ( eOrigin )
  {
    if ( eOrigin == 1 )
    {
      pt->tFile.nAsyncBytesRead = InternetSetFilePointer((HINTERNET)pt->hFile, nOffset, nullptr, 1u, 0);
      return 0;
    }
    if ( eOrigin == 2 )
    {
      pt->tFile.nAsyncBytesRead = InternetSetFilePointer((HINTERNET)pt->hFile, nOffset, nullptr, 2u, 0);
      return 0;
    }
  }
  else
  {
    pt->tFile.nAsyncBytesRead = InternetSetFilePointer((HINTERNET)pt->hFile, nOffset, nullptr, 0, 0);
  }
  return 0;
}

// source: b/1/pc/pc_devnet.c:209  [anchor-mhash]
int __cdecl devNET_GetSize(int eDeviceID, struct File_s *ptFile)
{
  struct devNETfile *pt = (struct devNETfile *)ptFile;
  LONG nAsyncBytesRead; // ebx
  DWORD v3; // edi

  nAsyncBytesRead = pt->tFile.nAsyncBytesRead;
  v3 = InternetSetFilePointer((HINTERNET)pt->hFile, 0, nullptr, 2u, 0);
  pt->tFile.nAsyncBytesRead = v3;
  pt->tFile.nAsyncBytesRead = InternetSetFilePointer((HINTERNET)pt->hFile, nAsyncBytesRead, nullptr, 0, 0);
  return v3;
}

// source: b/1/pc/pc_devnet.c:237  [size]
int __cdecl devNET_GetPos(int eDeviceID, struct File_s *ptFile)
{
  return ((struct devNETfile *)ptFile)->tFile.nAsyncBytesRead;
}

// source: b/1/pc/pc_devnet.c:253  [anchor-mhash]
enum bool __cdecl devNET_isEOF(int eDeviceID, struct File_s *ptFile)
{
  struct devNETfile *pt = (struct devNETfile *)ptFile;
  signed int nAsyncBytesRead; // esi

  nAsyncBytesRead = pt->tFile.nAsyncBytesRead;
  return nAsyncBytesRead >= devNET_GetSize(eDeviceID, ptFile);
}

// source: b/1/pc/pc_devnet.c:269  [size]
enum FileStatus_e __cdecl devNET_GetStatus(int eDeviceID, struct File_s *ptFile)
{
  return ptFile[1].isAsync;
}

// source: b/1/pc/pc_devnet.c:285  [size]
enum FileError_e __cdecl devNET_GetError(int eDeviceID, struct File_s *ptFile)
{
  return ((struct devNETfile *)ptFile)->eError;
}

// source: b/1/pc/pc_devnet.c:301  [size]
int __cdecl devNET_Sync(int eDeviceID, struct File_s *ptFile, enum FileSyncMode_e eSyncMode)
{
  return 0;
}

// source: b/1/pc/pc_devnet.c:329  [anchor-strings]
int __cdecl devNET_NewDevice(char *zDevicename)
{
  int v1; // eax
  int v2; // esi
  const char *v4; // ecx
  int v5; // eax
  char v6; // al
  int *p_isUsed; // eax

  v1 = File_eFreeDeviceID;
  File_atDevice[File_eFreeDeviceID].eDeviceID = File_eFreeDeviceID;
  File_eFreeDeviceID = v1 + 1;
  v2 = v1;
  devNET_hInternetConnection = InternetOpenA("CONNECTION NAME", 0, nullptr, nullptr, 0);
  if ( !devNET_hInternetConnection )
    return -1;
  v4 = zDevicename;
  v5 = v2;
  File_atDevice[v5].pfNewDevice = (int (*)(const char *))devNET_NewDevice;
  File_atDevice[v5].pfDeleteDevice = devNET_DeleteDevice;
  File_atDevice[v5].pfNew = (struct File_s *(*)(int, const char *, int))devNET_New;
  File_atDevice[v5].pfDelete = devNET_Delete;
  File_atDevice[v5].pfRead = devNET_Read;
  File_atDevice[v5].pfWrite = (unsigned int (*)(int, struct File_s *, const void *, unsigned int))devNET_Write;
  File_atDevice[v5].pfSeek = devNET_Seek;
  File_atDevice[v5].pfGetPos = (int32_t (*)(int, struct File_s *))devNET_GetPos;
  File_atDevice[v5].pfGetSize = (unsigned int (*)(int, struct File_s *))devNET_GetSize;
  File_atDevice[v5].pfisEOF = devNET_isEOF;
  File_atDevice[v5].pfGetStatus = (enum FileStatus_e (*)(int, struct File_s *))devNET_GetStatus;
  File_atDevice[v5].pfGetError = (enum FileError_e (*)(int, struct File_s *))devNET_GetError;
  File_atDevice[v5].pfSync = (int (*)(int, struct File_s *, enum FileSyncMode_e))devNET_Sync;
  strncpy(File_atDevice[v2].zDevicename, zDevicename, sizeof(File_atDevice[v2].zDevicename) - 1);
  File_atDevice[v2].zDevicename[sizeof(File_atDevice[v2].zDevicename) - 1] = '\0';
  for (int i = 0; i < 16; ++i)
    devNET_atFile[i].isUsed = 0;
  return v2;
}

// source: b/1/pc/pc_devnet.c:387  [anchor-hash]
void __cdecl devNET_DeleteDevice(int eDeviceID)
{
  int *p_isUsed; // esi

  if ( devNET_hInternetConnection )
  {
    for (int i = 0; i < 16; ++i)
    {
      if ( devNET_atFile[i].isUsed )
      {
        InternetCloseHandle((HINTERNET)devNET_atFile[i].hFile);
        devNET_atFile[i].isUsed = 0;
      }
    }
    InternetCloseHandle(devNET_hInternetConnection);
  }
}
