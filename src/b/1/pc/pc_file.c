/* b/1/pc/pc_file.c -- decompiled from the retail exe; do not edit (see overrides/). */
#include "igi2.h"
#ifdef __ANDROID__
#include <android/log.h>
#endif

// source: b/1/pc/pc_file.c:29  [anchor-hash]
void __cdecl File_RegisterDevices()
{
  int v0; // eax
  int v1; // eax
  bool v2; // zf
  int v3; // eax

  /* Device IDs start at 1 and a failed constructor returns -1 (devNET
   * always does here: InternetOpenA is a NULL stub), so test > 0, not
   * nonzero.  The retail nonzero test wrote File_atDevice[-1].isInitialised,
   * 52 bytes before the table -- harmless path-buffer bytes while the table
   * sat in the retail image, but the high word of a neighbouring host BSS
   * pointer once the table moved host-side, faulting at 0x100000000.
   * devNET still consumes ID 2, so LOCAL:/RAM: keep their IDs. */
  v0 = devSTD_NewDevice((char *)IGI2_ADDR(0x6A0F5C));
  if ( v0 > 0 )
    File_atDevice[v0].isInitialised = true;
  File_eDefaultDevice = v0 > 0 ? v0 : 0;
#ifdef __ANDROID__
  if (v0 > 0)
    File_SetDeviceName(v0, "LOCAL:");
#endif
  v1 = devNET_NewDevice("REMOTE:");
  if ( v1 > 0 )
  {
    v2 = File_eDefaultDevice == 0;
    File_atDevice[v1].isInitialised = true;
    if ( v2 )
      File_eDefaultDevice = v1;
  }
  v3 = DevMem_NewDevice("RAM:");
  if ( v3 > 0 )
  {
    File_atDevice[v3].isInitialised = true;
    if ( !File_eDefaultDevice )
      File_eDefaultDevice = v3;
  }
#ifdef __ANDROID__
  __android_log_print(ANDROID_LOG_INFO, "IGI2-D3D8",
                      "IGI2_RENDERER_V10 devices local=%d remote=%d ram=%d default=%d free=%d name=%.16s",
                      v0, v1, v3, File_eDefaultDevice, File_eFreeDeviceID,
                      v0 > 0 ? File_atDevice[v0].zDevicename : "(none)");
#endif
}

// source: b/1/pc/pc_file.c:59  [size]
int __cdecl File_CompareFileTime(struct FileTime_s *ptFileTime1, struct FileTime_s *ptFileTime2)
{
  return CompareFileTime(&ptFileTime1->tFileTime, &ptFileTime2->tFileTime);
}
