/* j/0/screens/introscreen.c -- decompiled from the retail exe; do not edit (see overrides/). */
#include "igi2.h"
#ifdef __ANDROID__
#include <android/log.h>
#endif

// source: j/0/screens/introscreen.c:103  [anchor-mhash]
int __cdecl Introscreen_WinProcCB(
        struct HWND__ *hWnd,
        unsigned int nMessage,
        unsigned int wParam,
        int lParam)
{
  if ( nMessage == 6 && HIWORD(wParam) && IntroScreen_ptIntroScreen )
    IntroScreen_ptIntroScreen->isBreak = true;
  return 1;
}

// source: j/0/screens/introscreen.c:132  [size]
void __cdecl IntroScreen_CreateHandler(struct QTask_s *ptQTask, void *pxContext)
{
  struct DisplayMode_s tDisplayMode;
  struct ClippingRect_s tClippingRect;
  struct IntroScreen_s *s = (struct IntroScreen_s *)ptQTask;
  struct IntroScreenCreateContext_s *ctx = (struct IntroScreenCreateContext_s *)pxContext;
  int v3;
  char *v4;
  char *v5;

  s->iMovie = 0;
  s->nMovies = ctx->nMovies;
  s->ppzMovieSequence = ctx->ppzMovieSequence;
  s->nBrightness = 0;
  s->nTime = 0;
  s->isBreak = false;
  s->isPlaying = false;
  IntroScreen_ptIntroScreen = s;
  s->eShowMode = ctx->eShowMode;
#ifdef __ANDROID__
  __android_log_print(ANDROID_LOG_INFO, "IGI2", "IntroScreen_CreateHandler: nMovies=%d eShowMode=%d", s->nMovies, (int)s->eShowMode);
#endif
  if ( ctx->eShowMode != INTROSCREENMODE_OUTRO )
  {
    v3 = 2752 * Config_tConfig.iActiveProfile + 7392072;
    memset(&tDisplayMode, 0, sizeof(tDisplayMode));
    v4 = (char *)(2752 * Config_tConfig.iActiveProfile + 7392400);
    tDisplayMode.nWidth = 640;
    tDisplayMode.nHeight = 480;
    tDisplayMode.nBitsPerPixel = 16;
    tDisplayMode.nBackBuffers = 1;
    tDisplayMode.eRenderMode = Direct3D_eRenderMode;
    tDisplayMode.isZBuffer = 1;
    tDisplayMode.isCleared = 1;
    if ( 2752 * Config_tConfig.iActiveProfile == -7392400 )
      v4 = (char *)&g_zInitialValue;
    strcpy(tDisplayMode.zDeviceDescription, v4);
    v5 = (char *)(v3 + 72);
    if ( v3 == -72 )
      v5 = (char *)&g_zInitialValue;
    strcpy(tDisplayMode.zDeviceIdentifier, v5);
    Display_SetMode(&tDisplayMode);
  }
  tClippingRect.vWidth = (float)Display_tActiveMode.nWidth;
  tClippingRect.vX = 0.0;
  tClippingRect.vY = 0.0;
  tClippingRect.vHeight = (float)Display_tActiveMode.nHeight;
  RenderContext_Alloc(&s->tRenderContext, 1);
  RenderContext_SetClippingRect(&s->tRenderContext, &tClippingRect);
  Main_RegisterWinProcCallback((int (__cdecl *)(struct HWND__ *, unsigned int, unsigned int, int))Introscreen_WinProcCB);
}

// source: j/0/screens/introscreen.c:199  [anchor-strings]
void __cdecl IntroScreen_RunHandler(struct QTask_s *ptQTask)
{
  struct IntroScreen_s *s = (struct IntroScreen_s *)ptQTask;
  int v1; // ebp
  int v2; // eax
  int v6; // edx
  struct StaticTilemap_s *v7; // eax
  char zPath[256]; // [esp+14h] [ebp-100h] BYREF

  v1 = 0;
  v2 = s->eShowMode != INTROSCREENMODE_INTRO ? 1230 : 90;
  if ( s->isPlaying )
  {
    PlayLoop();
    Real_nTempCW = igi2_fpu_or(0xC00u);
    if ( g_bContinue )
      goto LABEL_4;
    goto LABEL_3;
  }
  if ( s->ptPicture )
  {
    if ( s->nTime >= 30 )
    {
      if ( s->nTime < v2 )
      {
        s->nBrightness = 128;
LABEL_23:
        if ( s->nBrightness < 0 )
        {
          v1 = 1;
        }
        else
        {
          s->ptPicture->vR = (float)s->nBrightness;
          s->ptPicture->vG = (float)s->nBrightness;
          s->ptPicture->vB = (float)s->nBrightness;
        }
        ++s->nTime;
        goto LABEL_4;
      }
      v6 = ((v2 - s->nTime + 30) << 7) / 30;
    }
    else
    {
      v6 = (s->nTime << 7) / 30;
    }
    s->nBrightness = v6;
    goto LABEL_23;
  }
LABEL_3:
  v1 = 1;
LABEL_4:
  if ( (Keyboard_tKeyboard.anCurrentKey[1] & 0x80u) != 0 || s->isBreak )
    goto LABEL_32;
  if ( v1 )
  {
    if ( s->ptPicture )
    {
      /* TEMP TEST: skip Picture_Delete(s->ptPicture); */
      s->ptPicture = nullptr;
    }
    if ( s->isPlaying )
    {
      Movie_End();
      s->isPlaying = false;
    }
    if ( s->iMovie < s->nMovies )
    {
      sprintf(
        zPath,
        "%s%s/%s",
        "LOCAL:screens/intro/",
        (char *)(16 * Config_tConfig.atPlayerProfile[Config_tConfig.iActiveProfile].tGameOptions.eLanguage
                     + 6828784),
        s->ppzMovieSequence[s->iMovie]);
      if ( !Resource_Exists(zPath) )
        sprintf(
          zPath,
          "%s%s",
          "LOCAL:screens/intro/",
          s->ppzMovieSequence[s->iMovie]);
      Resource_Exists(zPath);
      if ( strstr(zPath, ".avi") )
      {
        s->isPlaying = Movie_Begin(zPath);
      }
      else
      {
        s->nTime = 0;
        s->nBrightness = 0;
        v7 = Picture_Load(zPath);
        s->ptPicture = v7;
#ifdef __ANDROID__
        __android_log_print(ANDROID_LOG_INFO, "IGI2", "IntroScreen: Picture_Load('%s') -> %p", zPath, (void *)v7);
#endif
        if ( v7 )
        {
          v7->vR = (float)s->nBrightness;
          v7->vG = (float)s->nBrightness;
          v7->vB = (float)s->nBrightness;
        }
      }
      ++s->iMovie;
    }
  }
  if ( !s->isPlaying && !s->ptPicture )
  {
LABEL_32:
#ifdef __ANDROID__
    __android_log_print(ANDROID_LOG_INFO, "IGI2", "IntroScreen finished -> requesting event %d", 8 * (s->eShowMode == INTROSCREENMODE_QUIT) + 3);
#endif
    Flow_ptFlow->eRequestedEvent = 8 * (s->eShowMode == INTROSCREENMODE_QUIT) + 3;
    QTask_Delete(ptQTask);
  }
}

// source: j/0/screens/introscreen.c:334  [anchor-mhash]
void __cdecl IntroScreen_DrawHandler(struct QTask_s *ptQTask)
{
  struct IntroScreen_s *s = (struct IntroScreen_s *)ptQTask;
  unsigned __int16 *pxObject; // eax
  float vY; // [esp+0h] [ebp-18h]
  float vWidth; // [esp+4h] [ebp-14h]

  qmemcpy(&RenderContext_tActiveRenderContext, &s->tRenderContext, sizeof(RenderContext_tActiveRenderContext));
  ++RenderContext_nActiveRenderContextTimeStamp;
  s->tRenderContext.ptPrev = nullptr;
  s->tRenderContext.ptNext = nullptr;
  List_AddTail(&s->tRenderContext.ptNext, (intptr_t)&RenderContext_tDrawList);
  if ( s->ptPicture )
  {
    vWidth = (float)Display_tActiveMode.nHeight;
    vY = (float)Display_tActiveMode.nWidth;
    Q3DPicture_RegisterSize(s->ptPicture, 0.0, 0.0, vY, vWidth, -1);
  }
  if ( Game_ptMissionScoreScreenQTaskRef )
  {
    pxObject = (unsigned __int16 *)Game_ptMissionScoreScreenQTaskRef->pxObject;
    if ( pxObject )
      ((void (__cdecl *)(unsigned __int16 *))QTask_aatQTaskFinalEvent[Screen_eDrawQTaskEvent][pxObject[18]].pfHandler)(pxObject);
  }
}

// source: j/0/screens/introscreen.c:364  [size]
void __cdecl IntroScreen_DeleteHandler(struct QTask_s *ptQTask)
{
  struct IntroScreen_s *s = (struct IntroScreen_s *)ptQTask;
  struct QTask_s *pxObject; // eax
  struct WinProcCBNode_s *ptHead; // eax
  struct WinProcCBNode_s *ptNext; // ecx

  if ( Game_ptMissionScoreScreenQTaskRef )
  {
    pxObject = (struct QTask_s *)Game_ptMissionScoreScreenQTaskRef->pxObject;
    if ( pxObject )
      QTask_Delete(pxObject);
  }
  RenderContext_DeAlloc(&s->tRenderContext);
  if ( s->ptPicture )
    Picture_Delete(s->ptPicture);
  if ( s->isPlaying )
  {
    if ( pMC )
      pMC->lpVtbl->Stop(pMC);
    g_bContinue = 0;
    CleanupInterfaces();
    Real_nTempCW = igi2_fpu_or(0xC00u);
  }
  ptHead = Main_tWinProcCBList.ptHead;
  ptNext = Main_tWinProcCBList.ptHead->ptNext;
  if ( Main_tWinProcCBList.ptHead->ptNext )
  {
    while ( (int (__cdecl *)(struct HWND__ *, unsigned int, unsigned int, int))ptHead->pfWinProcCB != Introscreen_WinProcCB )
    {
      ptHead = ptNext;
      ptNext = ptNext->ptNext;
      if ( !ptNext )
      {
        IntroScreen_ptIntroScreen = nullptr;
        return;
      }
    }
    Node_Remove(ptHead)[2] = nullptr;
  }
  IntroScreen_ptIntroScreen = nullptr;
}

// source: j/0/screens/introscreen.c:400  [anchor-hash]
void __cdecl IntroScreen_Open()
{
  unsigned __int16 BaseQTaskType; // ax
  unsigned __int16 v1; // si

  BaseQTaskType = QTask_GetBaseQTaskType();
  v1 = QTask_NewQTaskType("IntroScreen", sizeof(struct IntroScreen_s), BaseQTaskType, 0, 0);
  IntroScreen_eQTaskType = v1;
  QTask_LinkQTaskEventHandlerFn(v1, 0, IntroScreen_CreateHandler);
  QTask_LinkQTaskEventHandlerNoContextFn(v1, 1, IntroScreen_RunHandler);
  QTask_LinkQTaskEventHandlerNoContextFn(v1, 2, IntroScreen_DeleteHandler);
  QTask_LinkQTaskEventHandlerNoContextFn(v1, Screen_eDrawQTaskEvent, IntroScreen_DrawHandler);
}

// source: j/0/screens/introscreen.c:424  [size]
void __cdecl IntroScreen_Close()
{
  QTask_DeleteQTaskType(IntroScreen_eQTaskType);
}

// source: j/0/screens/introscreen.c:438  [size]
unsigned __int16 __cdecl IntroScreen_GetQTaskType()
{
  return IntroScreen_eQTaskType;
}

// source: j/0/screens/introscreen.c:452  [anchor-strings]
struct QTask_s *__cdecl IntroScreen_New(
        struct QTask_s *ptParent,
        enum IntroScreenMode_e eShowMode,
        char isLoop)
{
  struct IntroScreenCreateContext_s tIntroScreenCreateContext; // [esp+0h] [ebp-Ch] BYREF

  if ( eShowMode )
  {
    if ( eShowMode == INTROSCREENMODE_OUTRO )
    {
      tIntroScreenCreateContext.ppzMovieSequence = IntroScreen_azOutroMoviesToPlay;
      tIntroScreenCreateContext.nMovies = 1;
    }
    else
    {
      if ( eShowMode != INTROSCREENMODE_QUIT )
      {
        LDebug_Error("Invalid introscreen mode");
        abort();
      }
      tIntroScreenCreateContext.ppzMovieSequence = IntroScreen_azQuitMoviesToPlay;
      tIntroScreenCreateContext.nMovies = 1;
    }
  }
  else
  {
    tIntroScreenCreateContext.ppzMovieSequence = IntroScreen_azIntroMoviesToPlay;
    tIntroScreenCreateContext.nMovies = 2;
  }
  tIntroScreenCreateContext.eShowMode = eShowMode;
  return QTask_NewFn(ptParent, IntroScreen_eQTaskType, &tIntroScreenCreateContext);
}
