/* j/0/menusystem/menumanager.c -- decompiled from the retail exe; do not edit (see overrides/). */
#include "igi2.h"

// source: j/0/menusystem/menumanager.c:261  [size]
void __cdecl MenuManager_PlayMusic(struct QTask_s *ptQTask)
{
  struct QHashTable_s *v1; // edi
  unsigned int v2; // eax
  unsigned int v3; // eax

  struct MenuManager_s *ptMenu = (struct MenuManager_s *)ptQTask;

  if ( !ptMenu->tSoundSysRequest.nSoundID )
  {
    v1 = Sound_ptSampleHashTable;
    v2 = Sound_ptSampleHashTable->tPrivate.pfHashFunction(
           Sound_ptSampleHashTable->tPrivate.nHashTableSize,
           &g_zFileName.aptSelectableItems[25]);
    ptMenu->tSoundSysRequest.ptSample = (struct Sample_s *)((void *(__cdecl *)(struct QHashTable_s *, unsigned int, const void *))Sound_ptSampleHashTable->tPrivate.pfFindElement)(v1, v2, (const void *)(&g_zFileName.aptSelectableItems[25]));
    ptMenu->tSoundSysRequest.bFlags = 48;
    Sound_DefaultSoundModify(&ptMenu->tSoundSysRequest.tModify);
  }
  if ( !SoundSys_isSoundDisabled )
  {
    if ( !ptMenu->tSoundSysRequest.nSoundID )
    {
      v3 = SoundSys_nCurrentID;
      ptMenu->tSoundSysRequest.nSoundID = SoundSys_nCurrentID;
      SoundSys_nCurrentID = v3 + 1;
    }
    SoundSys_AddSoundToRequestlist(
      ptMenu->tSoundSysRequest.nSoundID,
      ptMenu->tSoundSysRequest.ptSample,
      ptMenu->tSoundSysRequest.bFlags,
      &ptMenu->tSoundSysRequest.tModify);
  }
}

// source: j/0/menusystem/menumanager.c:286  [anchor-mhash]
struct QTask_s *__cdecl MenuManager_FormatScreen(
        struct MenuManager_s *ptMenuManager,
        struct QTask_s *ptActiveMenuScreen)
{
  if ( ptActiveMenuScreen )
    return ((struct QTask_s *(__cdecl *)(struct QTask_s *))QTask_aatQTaskFinalEvent[MenuWindow_eFormatEvent][ptActiveMenuScreen->eQTaskType].pfHandler)(ptActiveMenuScreen);
  return ptActiveMenuScreen;
}

// source: j/0/menusystem/menumanager.c:303  [anchor-callee]
int __cdecl MenuManager_UpdateLanguage(struct MenuManager_s *ptMenuManager, int isUpdateAll)
{
  struct QTask_s *ptHead; // ecx
  int v3; // edx
  struct QTask_s *v4; // eax
  int v5; // esi
  void (__cdecl *pfHandler)(struct QTask_s *); // eax
  int v7; // edx
  void (__cdecl *v8)(struct QTask_s *); // ecx
  int result; // eax

  if ( isUpdateAll )
  {
    ptHead = ptMenuManager->tQTask.tQTaskChildren.ptHead;
    if ( ptHead->ptNext && ptHead )
    {
      v3 = QTask_nProtectedQTaskStackOffset;
      do
      {
        if ( ptHead->ptNext )
          v4 = ptHead->ptNext->ptNext != nullptr ? ptHead->ptNext : nullptr;
        else
          v4 = nullptr;
        v5 = MenuWindow_eChangeLanguageEvent;
        QTask_atProtectedQTaskStack[v3].ptQTask = v4;
        pfHandler = (void (__cdecl *)(struct QTask_s *))QTask_aatQTaskFinalEvent[v5][ptHead->eQTaskType].pfHandler;
        v7 = v3 + 1;
        QTask_nProtectedQTaskStackOffset = v7;
        if ( pfHandler )
        {
          pfHandler(ptHead);
          v7 = QTask_nProtectedQTaskStackOffset;
        }
        ptHead = QTask_atProtectedQTaskStack[v7 - 1].ptQTask;
        v3 = v7 - 1;
        QTask_nProtectedQTaskStackOffset = v3;
      }
      while ( ptHead );
    }
  }
  else
  {
    v8 = (void (__cdecl *)(struct QTask_s *))QTask_aatQTaskFinalEvent[MenuWindow_eChangeLanguageEvent][ptMenuManager->ptActiveMenuScreen->eQTaskType].pfHandler;
    if ( v8 )
      v8(ptMenuManager->ptActiveMenuScreen);
  }
  if ( ptMenuManager->ptActiveMenuScreen )
    return ((int (__cdecl *)(struct QTask_s *))QTask_aatQTaskFinalEvent[MenuWindow_eFormatEvent][ptMenuManager->ptActiveMenuScreen->eQTaskType].pfHandler)(ptMenuManager->ptActiveMenuScreen);
  return 0;
}

// source: j/0/menusystem/menumanager.c:328  [anchor-caller]
struct MenuManager_s *__cdecl MenuManager_ReadDataFromActiveWindow(struct MenuManager_s *ptMenuManager)
{
  int iActiveProfile; // ecx
  enum GameLanguage_e eLanguage; // esi
  struct QTask_s *ptActiveMenuScreen; // eax
  void (__cdecl *pfHandler)(struct QTask_s *); // edx
  struct MenuManager_s *result; // eax

  iActiveProfile = Config_tConfig.iActiveProfile;
  eLanguage = Config_tConfig.atPlayerProfile[Config_tConfig.iActiveProfile].tGameOptions.eLanguage;
  ptActiveMenuScreen = ptMenuManager->ptActiveMenuScreen;
  if ( ptActiveMenuScreen )
  {
    pfHandler = (void (__cdecl *)(struct QTask_s *))QTask_aatQTaskFinalEvent[MenuWindow_eChangeDataEvent][ptActiveMenuScreen->eQTaskType].pfHandler;
    if ( pfHandler )
    {
      pfHandler(ptActiveMenuScreen);
      iActiveProfile = Config_tConfig.iActiveProfile;
    }
  }
  Config_tConfig.atPlayerProfile[iActiveProfile].tGameOptions.eLanguage = ptMenuManager->eGameLanguage;
  Config_SetConfig();
  if ( ptMenuManager->eGameLanguage != eLanguage )
    return (struct MenuManager_s *)MenuManager_UpdateLanguage(ptMenuManager, 1);
  return result;
}

// source: j/0/menusystem/menumanager.c:355  [anchor-callee]
struct MenuManager_s *__cdecl MenuManager_WriteDataToActiveWindow(struct MenuManager_s *ptMenuManager)
{
  struct QTask_s *ptActiveMenuScreen; // eax
  struct MenuManager_s *eGameLanguage; // esi
  void (__cdecl *pfHandler)(struct QTask_s *); // ecx
  struct MenuManager_s *result; // eax

  ptActiveMenuScreen = ptMenuManager->ptActiveMenuScreen;
  eGameLanguage = (struct MenuManager_s *)ptMenuManager->eGameLanguage;
  pfHandler = (void (__cdecl *)(struct QTask_s *))QTask_aatQTaskFinalEvent[MenuWindow_eInitDataEvent][ptActiveMenuScreen->eQTaskType].pfHandler;
  if ( pfHandler )
    pfHandler(ptActiveMenuScreen);
  result = (struct MenuManager_s *)Config_tConfig.atPlayerProfile[Config_tConfig.iActiveProfile].tGameOptions.eLanguage;
  ptMenuManager->eGameLanguage = (enum GameLanguage_e)result;
  if ( result != eGameLanguage )
    return (struct MenuManager_s *)MenuManager_UpdateLanguage(ptMenuManager, 1);
  return result;
}

// source: j/0/menusystem/menumanager.c:379  [anchor-callee]
void __cdecl MenuManager_WalkTaskTree(struct MenuManager_s *ptMenuManager, struct QTask_s *ptQTask)
{
  struct QTask_s *ptHead; // esi

  if ( QTask_IsQTaskTypeDerived(ptQTask->eQTaskType, MenuWindow_eQTaskType) && ((struct MenuWindow_t *)ptQTask)->isSelectableByKeyboard )
  {
    ptMenuManager->aptSelectableItems[ptMenuManager->nNumKeyboardItems++] = (struct MenuWindow_t *)ptQTask;
  }
  else
  {
    ptHead = ptQTask->tQTaskChildren.ptHead;
    if ( ptHead->ptNext && ptHead )
    {
      do
      {
        MenuManager_WalkTaskTree(ptMenuManager, ptHead);
        ptHead = ptHead->ptNext;
      }
      while ( ptHead && ptHead->ptNext );
    }
  }
}

// source: j/0/menusystem/menumanager.c:415  [anchor-callee]
void __cdecl MenuManager_WalkTaskTreeTAB(struct MenuManager_s *ptMenuManager, struct QTask_s *ptQTask)
{
  struct QTask_s *ptHead; // edx
  struct QTask_s *v3; // esi

  if ( QTask_IsQTaskTypeDerived(ptQTask->eQTaskType, MenuWindow_eQTaskType) && ((struct MenuWindow_t *)ptQTask)->isSelectableByTAB )
  {
    ptMenuManager->aptSelectableTABItems[ptMenuManager->nNumTABItems] = (struct MenuWindow_t *)ptQTask;
    ((struct MenuWindow_t *)ptQTask)->isSelectedByTAB = 0;
    ++ptMenuManager->nNumTABItems;
  }
  ptHead = ptQTask->tQTaskChildren.ptHead;
  if ( ptHead->ptNext )
  {
    v3 = ptQTask->tQTaskChildren.ptHead;
    if ( ptHead )
    {
      do
      {
        MenuManager_WalkTaskTreeTAB(ptMenuManager, v3);
        v3 = v3->ptNext;
      }
      while ( v3 && v3->ptNext );
    }
  }
}

// source: j/0/menusystem/menumanager.c:451  [anchor-mhash]
struct MenuManager_s *__cdecl MenuManager_SelectMenuItem(
        struct MenuManager_s *ptMenuManager,
        int iItem)
{
  struct MenuWindow_t *ptActiveKeyboardItem; // ecx
  struct MenuWindow_t *v3; // ecx

  ptActiveKeyboardItem = ptMenuManager->ptActiveKeyboardItem;
  if ( ptActiveKeyboardItem )
    ptActiveKeyboardItem->isSelectedByKeyboard = 0;
  ptMenuManager->iActiveKeyboardItem = iItem;
  v3 = ptMenuManager->aptSelectableItems[iItem];
  ptMenuManager->ptActiveKeyboardItem = v3;
  if ( v3 )
    v3->isSelectedByKeyboard = 1;
  return ptMenuManager;
}

// source: j/0/menusystem/menumanager.c:476  [anchor-hash]
void __cdecl MenuManager_UpdateKeyboardHandling(struct MenuManager_s *ptMenuManager)
{
  struct QTask_s *ptActivePopupScreen; // eax
  struct MenuWindow_t *ptActiveKeyboardItem; // eax
  struct MenuWindow_t *v3; // eax

  ptActivePopupScreen = ptMenuManager->ptActivePopupScreen;
  ptMenuManager->aptSelectableItems[0] = nullptr;
  ptMenuManager->nNumKeyboardItems = 0;
  if ( ptActivePopupScreen || (ptActivePopupScreen = ptMenuManager->ptActiveMenuScreen) != nullptr )
    MenuManager_WalkTaskTree(ptMenuManager, ptActivePopupScreen);
  ptActiveKeyboardItem = ptMenuManager->ptActiveKeyboardItem;
  if ( ptActiveKeyboardItem && !ptActiveKeyboardItem->isSelectableByKeyboard )
  {
    ptActiveKeyboardItem->isSelectedByKeyboard = 0;
    ptMenuManager->iActiveKeyboardItem = 0;
    v3 = ptMenuManager->aptSelectableItems[0];
    ptMenuManager->ptActiveKeyboardItem = v3;
    if ( v3 )
      v3->isSelectedByKeyboard = 1;
  }
}

// source: j/0/menusystem/menumanager.c:508  [anchor-callee]
void __cdecl MenuManager_InitKeyboardHandling(
        struct MenuManager_s *ptMenuManager,
        struct QTask_s *ptActiveMenuScreen)
{
  struct QReference_s *ptCaptureKeyboardQTaskRef; // eax
  struct MenuWindow_t *ptActiveKeyboardItem; // eax
  struct MenuWindow_t *v4; // eax

  ptMenuManager->iActiveKeyboardItem = 0;
  ptMenuManager->iActiveTABItem = 0;
  ptMenuManager->aptSelectableItems[0] = nullptr;
  ptMenuManager->nNumKeyboardItems = 0;
  ptMenuManager->nNumTABItems = 0;
  ptCaptureKeyboardQTaskRef = ptMenuManager->ptCaptureKeyboardQTaskRef;
  if ( ptCaptureKeyboardQTaskRef )
  {
    QReference_Delete(ptCaptureKeyboardQTaskRef, &QTask_tQTaskRefPool);
    ptMenuManager->ptCaptureKeyboardQTaskRef = nullptr;
  }
  if ( ptMenuManager->ptActiveMenuScreen )
  {
    MenuManager_WalkTaskTree(ptMenuManager, ptActiveMenuScreen);
    MenuManager_WalkTaskTreeTAB(ptMenuManager, ptActiveMenuScreen);
  }
  ptActiveKeyboardItem = ptMenuManager->ptActiveKeyboardItem;
  if ( ptActiveKeyboardItem )
    ptActiveKeyboardItem->isSelectedByKeyboard = 0;
  ptMenuManager->iActiveKeyboardItem = 0;
  v4 = ptMenuManager->aptSelectableItems[0];
  ptMenuManager->ptActiveKeyboardItem = v4;
  if ( v4 )
    v4->isSelectedByKeyboard = 1;
}

// source: j/0/menusystem/menumanager.c:537  [size~]
void __cdecl MenuManager_HandleKeyboard(struct MenuManager_s *ptMenuManager)
{
  int iActiveKeyboardItem; // edi
  struct QReference_s *ptCaptureKeyboardQTaskRef; // eax
  int i; // edx
  int v4; // eax
  struct QTask_s *ptActivePopupScreen; // edx
  struct MenuWindow_t *v6; // eax
  struct MenuWindow_t *v7; // eax
  struct MenuWindow_t *ptActiveKeyboardItem; // ecx

  iActiveKeyboardItem = ptMenuManager->iActiveKeyboardItem;
  ptMenuManager->tMenuInputContext.isPressedEscape = 0;
  if ( (Mouse_tMouse.bButton & 0x100) != 0 )
    ptMenuManager->tMenuInputContext.nWheelMouseStatus = -1;
  else
    ptMenuManager->tMenuInputContext.nWheelMouseStatus = (Mouse_tMouse.bButton >> 9) & 1;
  ptCaptureKeyboardQTaskRef = ptMenuManager->ptCaptureKeyboardQTaskRef;
  if ( !ptCaptureKeyboardQTaskRef || !ptCaptureKeyboardQTaskRef->pxObject )
  {
    for ( i = tKeyboardBuffer.nBuffer; tKeyboardBuffer.nBuffer; i = tKeyboardBuffer.nBuffer )
    {
      v4 = 0;
      if ( i )
      {
        v4 = tKeyboardBuffer.anBuffer[tKeyboardBuffer.iBufferIndex++];
        if ( tKeyboardBuffer.iBufferIndex == 32 )
          tKeyboardBuffer.iBufferIndex = 0;
        tKeyboardBuffer.nBuffer = i - 1;
      }
      if ( ptMenuManager->isEnableNavigation || v4 == -8 )
      {
        ptActivePopupScreen = ptMenuManager->ptActivePopupScreen;
        if ( ptActivePopupScreen && ((struct DialogWindow_t *)ptActivePopupScreen)->isUseLeftRight )
        {
          switch ( v4 )
          {
            case -4:
              v4 = -2;
              break;
            case -3:
              v4 = -1;
              break;
            case -2:
              v4 = -4;
              break;
            case -1:
              v4 = -3;
              break;
            default:
              break;
          }
        }
        switch ( v4 )
        {
          case -11:
            if ( !ptActivePopupScreen )
              MenuManager_GotoNextTAB(&ptMenuManager->tQTask);
            break;
          case -8:
            ptMenuManager->tMenuInputContext.isPressedEscape = 1;
            break;
          case -7:
          case -2:
          case -1:
            ptActiveKeyboardItem = ptMenuManager->ptActiveKeyboardItem;
            if ( ptActiveKeyboardItem )
              ptActiveKeyboardItem->nKeyPress = v4;
            break;
          case -4:
            if ( ++iActiveKeyboardItem >= ptMenuManager->nNumKeyboardItems )
              iActiveKeyboardItem = 0;
            goto LABEL_25;
          case -3:
            if ( --iActiveKeyboardItem < 0 )
              iActiveKeyboardItem = ptMenuManager->nNumKeyboardItems - 1;
LABEL_25:
            v6 = ptMenuManager->ptActiveKeyboardItem;
            if ( v6 )
              v6->isSelectedByKeyboard = 0;
            ptMenuManager->iActiveKeyboardItem = iActiveKeyboardItem;
            v7 = ptMenuManager->aptSelectableItems[iActiveKeyboardItem];
            ptMenuManager->ptActiveKeyboardItem = v7;
            if ( v7 )
              v7->isSelectedByKeyboard = 1;
            SoundSys_PlaySimpleSoundFn((char *)&g_zFileName.aptSelectableItems[22], 0, nullptr);
            break;
          default:
            continue;
        }
      }
    }
  }
}

// source: j/0/menusystem/menumanager.c:653  [anchor-callee]
int __cdecl MenuManager_ActivateScreen(
        struct QTask_s *ptQTask,
        int nActiveMenuScreenID,
        enum bool isDataExchange)
{
  struct MenuManager_s *ptMenu = (struct MenuManager_s *)ptQTask;
  struct QReference_s *v4; // eax
  struct QTask_s *ptScreen; // eax
  int result = 0;

  ptMenu->nActiveMenuScreenID = nActiveMenuScreenID;
  if ( (unsigned int)nActiveMenuScreenID < 0x1000 && (v4 = Level_atLevelQTaskID[nActiveMenuScreenID]) != nullptr )
    ptScreen = (struct QTask_s *)v4->pxObject;
  else
    ptScreen = nullptr;
  ptMenu->ptActiveMenuScreen = ptScreen;
  if ( ptScreen )
  {
    ((void (__cdecl *)(struct QTask_s *))QTask_aatQTaskFinalEvent[MenuWindow_eFormatEvent][ptScreen->eQTaskType].pfHandler)(ptScreen);
    if ( isDataExchange )
      MenuManager_WriteDataToActiveWindow(ptMenu);
    MenuManager_InitKeyboardHandling(ptMenu, ptMenu->ptActiveMenuScreen);
    ptScreen = ptMenu->ptActiveMenuScreen;
    ptMenu->tMenuInputContext.isPressed = 0;
    ptMenu->tMenuInputContext.isReleased = 0;
    ptMenu->tMenuInputContext.isButtonDown = 0;
    ptMenu->tMenuInputContext.isFirstFrame = 1;
    result = ((int (__cdecl *)(struct QTask_s *))QTask_aatQTaskFinalEvent[1][ptScreen->eQTaskType].pfHandler)(ptScreen);
    ptMenu->tMenuInputContext.isFirstFrame = 0;
  }
  return result;
}

// source: j/0/menusystem/menumanager.c:698  [anchor-callee]
struct MenuManager_s *__cdecl MenuManager_ActivatePopupScreen(struct MenuManager_s *ptMenuManager)
{
  unsigned int nActivePopupScreenID; // eax
  struct QReference_s *v3; // eax
  struct MenuManager_s *result; // eax
  void (__cdecl *pfHandler)(struct MenuManager_s *); // ecx
  struct QTask_s *ptActivePopupScreen; // eax
  int nNumKeyboardItems; // eax
  struct MenuWindow_t *ptActiveKeyboardItem; // ecx
  int v9; // eax
  struct MenuWindow_t *v10; // eax
  struct QTask_s *v11; // eax

  nActivePopupScreenID = ptMenuManager->nActivePopupScreenID;
  if ( nActivePopupScreenID < 0x1000 && (v3 = Level_atLevelQTaskID[nActivePopupScreenID]) != nullptr )
    result = (struct MenuManager_s *)v3->pxObject;
  else
    result = nullptr;
  ptMenuManager->ptActivePopupScreen = &result->tQTask;
  if ( result )
  {
    pfHandler = (void (__cdecl *)(struct MenuManager_s *))QTask_aatQTaskFinalEvent[MenuWindow_eInitDataEvent][result->tQTask.eQTaskType].pfHandler;
    if ( pfHandler )
      pfHandler(result);
    ptActivePopupScreen = ptMenuManager->ptActivePopupScreen;
    if ( ptActivePopupScreen )
      ((void (__cdecl *)(struct QTask_s *))QTask_aatQTaskFinalEvent[MenuWindow_eFormatEvent][ptActivePopupScreen->eQTaskType].pfHandler)(ptMenuManager->ptActivePopupScreen);
    MenuManager_InitKeyboardHandling(ptMenuManager, ptMenuManager->ptActivePopupScreen);
    nNumKeyboardItems = ptMenuManager->nNumKeyboardItems;
    if ( nNumKeyboardItems )
    {
      ptActiveKeyboardItem = ptMenuManager->ptActiveKeyboardItem;
      v9 = nNumKeyboardItems - 1;
      if ( ptActiveKeyboardItem )
        ptActiveKeyboardItem->isSelectedByKeyboard = 0;
      ptMenuManager->iActiveKeyboardItem = v9;
      v10 = ptMenuManager->aptSelectableItems[v9];
      ptMenuManager->ptActiveKeyboardItem = v10;
      if ( v10 )
        v10->isSelectedByKeyboard = 1;
    }
    v11 = ptMenuManager->ptActivePopupScreen;
    ptMenuManager->tMenuInputContext.isPressed = 0;
    ptMenuManager->tMenuInputContext.isReleased = 0;
    ptMenuManager->tMenuInputContext.isButtonDown = 0;
    ptMenuManager->tMenuInputContext.isFirstFrame = 1;
    result = (struct MenuManager_s *)((int (__cdecl *)(struct QTask_s *))QTask_aatQTaskFinalEvent[1][v11->eQTaskType].pfHandler)(v11);
    ptMenuManager->tMenuInputContext.isFirstFrame = 0;
  }
  return result;
}

// source: j/0/menusystem/menumanager.c:733  [anchor-hash]
struct MenuManager_s *__cdecl MenuManager_DeactivatePopupScreen(struct MenuManager_s *ptMenuManager)
{
  struct MenuManager_s *result; // eax

  result = (struct MenuManager_s *)ptMenuManager->ptActivePopupScreen;
  if ( result )
  {
    result = (struct MenuManager_s *)ptMenuManager->ptActiveMenuScreen;
    ptMenuManager->ptActivePopupScreen = nullptr;
    if ( result )
    {
      ((void (__cdecl *)(struct MenuManager_s *))QTask_aatQTaskFinalEvent[MenuWindow_eFormatEvent][result->tQTask.eQTaskType].pfHandler)(result);
      MenuManager_InitKeyboardHandling(ptMenuManager, ptMenuManager->ptActiveMenuScreen);
    }
  }
  return result;
}

// source: j/0/menusystem/menumanager.c:760  [anchor-mhash]
struct Result_s *__cdecl MenuManager_RequestScreenCB(
        struct Result_s *retstr,
        void *pxData,
        struct ArgList_s *ptArgList)
{
  struct ArgList_s *v3; // edi
  struct ArgList_s *v4; // eax
  struct ArgList_s *v5; // eax
  struct Result_s Rs; // [esp+8h] [ebp-18h] BYREF

  v3 = ptArgList;
  if ( ptArgList->isQVM )
  {
    ptArgList = nullptr;
    QVM_EvalArg(&ptArgList, 4, v3, 1, 1);
    v4 = ptArgList;
  }
  else
  {
    v4 = (struct ArgList_s *)Expression_EvalInt(ptArgList->aptExpression[1]);
  }
  if ( v4 )
    MenuManager_ReadDataFromActiveWindow((struct MenuManager_s *)pxData);
  if ( v3->isQVM )
  {
    ptArgList = nullptr;
    QVM_EvalArg(&ptArgList, 4, v3, 0, 1);
    v5 = ptArgList;
  }
  else
  {
    v5 = (struct ArgList_s *)Expression_EvalInt(*v3->aptExpression);
  }
  ((struct MenuManager_s *)pxData)->nActiveMenuScreenID = (long)(intptr_t)v5;
  ((struct MenuManager_s *)pxData)->eStatus = 7;
  ((struct MenuManager_s *)pxData)->eNextStatus = 0;
  Rs.nResult = 1;
  Rs.vResult = 1.0;
  Rs.zResult = (char *)&g_zInitialValue;
  qmemcpy(retstr, &Rs, sizeof(struct Result_s));
  return retstr;
}

// source: j/0/menusystem/menumanager.c:790  [anchor-mhash]
void __cdecl MenuManager_PushScreen(int nActiveMenuScreenID, int eStatus, int eNextStatus)
{
  struct MenuManager_s *ptMenu = (struct MenuManager_s *)MenuManager_ptQTask;

  ptMenu->anMenuStack[ptMenu->iMenuStack++] = ptMenu->nActiveMenuScreenID;
  ptMenu->nActiveMenuScreenID = nActiveMenuScreenID;
  ptMenu->eStatus = eStatus;
  ptMenu->eNextStatus = eNextStatus;
}

// source: j/0/menusystem/menumanager.c:816  [anchor-mhash]
struct Result_s *__cdecl MenuManager_PushScreenCB(
        struct Result_s *retstr,
        void *pxData,
        struct ArgList_s *ptArgList)
{
  struct ArgList_s *v3; // edi
  struct ArgList_s *v4; // eax
  struct MenuManager_s *ptMenu;
  struct Result_s Rs; // [esp+8h] [ebp-18h] BYREF

  v3 = ptArgList;
  if ( ptArgList->isQVM )
  {
    ptArgList = nullptr;
    QVM_EvalArg(&ptArgList, 4, v3, 0, 1);
    v4 = ptArgList;
  }
  else
  {
    v4 = (struct ArgList_s *)Expression_EvalInt(*ptArgList->aptExpression);
  }
  ptMenu = (struct MenuManager_s *)MenuManager_ptQTask;
  ptMenu->anMenuStack[ptMenu->iMenuStack++] = ptMenu->nActiveMenuScreenID;
  ptMenu->nActiveMenuScreenID = (long)(intptr_t)v4;
  ptMenu->eNextStatus = 0;
  ptMenu->eStatus = 7;
  Rs.nResult = 1;
  Rs.vResult = 1.0;
  Rs.zResult = (char *)&g_zInitialValue;
  qmemcpy(retstr, &Rs, sizeof(struct Result_s));
  return retstr;
}

// source: j/0/menusystem/menumanager.c:840  [anchor-mhash]
struct Result_s *__cdecl MenuManager_PopScreenCB(
        struct Result_s *retstr,
        void *pxData,
        struct ArgList_s *ptArgList)
{
  struct ArgList_s *v3; // edi
  struct ArgList_s *v4; // eax
  struct MenuManager_s *ptMenu = (struct MenuManager_s *)pxData;
  struct Result_s Rs; // [esp+8h] [ebp-18h] BYREF

  v3 = ptArgList;
  if ( ptArgList->isQVM )
  {
    ptArgList = nullptr;
    QVM_EvalArg(&ptArgList, 4, v3, 0, 1);
    v4 = ptArgList;
  }
  else
  {
    v4 = (struct ArgList_s *)Expression_EvalInt(*ptArgList->aptExpression);
  }
  if ( v4 )
    MenuManager_ReadDataFromActiveWindow(ptMenu);
  ptMenu->nActiveMenuScreenID = ptMenu->anMenuStack[--ptMenu->iMenuStack];
  ptMenu->eStatus = 7;
  ptMenu->eNextStatus = 1;
  Rs.nResult = 1;
  Rs.vResult = 1.0;
  Rs.zResult = (char *)&g_zInitialValue;
  qmemcpy(retstr, &Rs, sizeof(struct Result_s));
  return retstr;
}

// source: j/0/menusystem/menumanager.c:871  [size]
struct Result_s *__cdecl MenuManager_ClearStackCB(
        struct Result_s *retstr,
        void *pxData,
        struct ArgList_s *ptArgList)
{
  struct Result_s Rs; // [esp+8h] [ebp-18h] BYREF

  ((struct MenuManager_s *)pxData)->iMenuStack = 0;
  Rs.nResult = 1;
  Rs.vResult = 1.0;
  Rs.zResult = (char *)&g_zInitialValue;
  qmemcpy(retstr, &Rs, sizeof(struct Result_s));
  return retstr;
}

// source: j/0/menusystem/menumanager.c:894  [anchor-callee]
enum bool __cdecl MenuManager_LeaveMenues(
        int nActiveMenuScreenID,
        int eNextStatus,
        enum bool isDoDataExchange)
{
  struct MenuManager_s *ptMenu = (struct MenuManager_s *)MenuManager_ptQTask;

  if ( isDoDataExchange )
    MenuManager_ReadDataFromActiveWindow(ptMenu);
  if ( ptMenu->iMenuStack > 0 )
  {
    ptMenu->nActiveMenuScreenID = ptMenu->anMenuStack[--ptMenu->iMenuStack];
    ptMenu->eStatus = 7;
    ptMenu->eNextStatus = 1;
    return true;
  }
  if ( !LevelFlow_ptLevelFlow || !LevelFlow_ptLevelFlow->isFailed || eNextStatus != 10 || Game_eGameMode )
  {
    ptMenu->nActiveMenuScreenID = nActiveMenuScreenID;
    ptMenu->eNextStatus = eNextStatus;
    if ( ptMenu->isDisableFading )
    {
      ptMenu->eStatus = 10;
      ptMenu->nFadeCount = 0;
      ptMenu->isDisableFading = 0;
      ptMenu->isEnableNavigation = 0;
      return true;
    }
    ptMenu->eStatus = 7;
    ptMenu->isEnableNavigation = 0;
  }
  return true;
}

// source: j/0/menusystem/menumanager.c:954  [anchor-caller]
struct Result_s *__cdecl MenuManager_LeaveMenusCB(
        struct Result_s *retstr,
        void *pxData,
        struct ArgList_s *ptArgList)
{
  struct ArgList_s *v3; // edi
  struct ArgList_s *v4; // ebp
  struct ArgList_s *v5; // esi
  char v6; // al
  struct Result_s Rs; // [esp+Ch] [ebp-18h] BYREF

  v3 = ptArgList;
  if ( ptArgList->isQVM )
  {
    ptArgList = nullptr;
    QVM_EvalArg(&ptArgList, 4, v3, 0, 1);
    v4 = ptArgList;
  }
  else
  {
    v4 = (struct ArgList_s *)Expression_EvalInt(*ptArgList->aptExpression);
  }
  if ( v3->isQVM )
  {
    ptArgList = nullptr;
    QVM_EvalArg(&ptArgList, 4, v3, 1, 1);
    v5 = ptArgList;
  }
  else
  {
    v5 = (struct ArgList_s *)Expression_EvalInt(v3->aptExpression[1]);
  }
  if ( v3->isQVM )
  {
    ptArgList = nullptr;
    QVM_EvalArg(&ptArgList, 4, v3, 2, 1);
    v6 = (char)ptArgList;
  }
  else
  {
    v6 = Expression_EvalInt(v3->aptExpression[2]);
  }
  Rs.nResult = (char)MenuManager_LeaveMenues((int)v4, (int)v5, (enum bool)v6);
  Rs.vResult = (double)Rs.nResult;
  Rs.zResult = (char *)&g_zInitialValue;
  qmemcpy(retstr, &Rs, sizeof(struct Result_s));
  return retstr;
}

// source: j/0/menusystem/menumanager.c:982  [anchor-mhash]
struct Result_s *__cdecl MenuManager_SetLanguageCB(
        struct Result_s *retstr,
        void *pxData,
        struct ArgList_s *ptArgList)
{
  struct MenuManager_s *ptMenu = (struct MenuManager_s *)pxData;
  struct ArgList_s *v4 = ptArgList;
  void *v5;
  struct Result_s Rs;

  ptMenu->eStatus = 7;
  ptMenu->eNextStatus = 5;
  if ( v4->isQVM )
  {
    pxData = nullptr;
    QVM_EvalArg(&pxData, 4, v4, 0, 1);
    v5 = pxData;
  }
  else
  {
    v5 = (void *)Expression_EvalInt(*v4->aptExpression);
  }
  ptMenu->eGameLanguage = (enum GameLanguage_e)(int)(intptr_t)v5;
  Rs.nResult = 1;
  Rs.vResult = 1.0;
  Rs.zResult = (char *)&g_zInitialValue;
  qmemcpy(retstr, &Rs, sizeof(struct Result_s));
  return retstr;
}

// source: j/0/menusystem/menumanager.c:1004  [anchor-mhash]
struct Result_s *__cdecl MenuManager_ForceUpdateWindowCB(
        struct Result_s *retstr,
        void *pxData,
        struct ArgList_s *ptArgList)
{
  struct ArgList_s *v3; // edi
  struct ArgList_s *v4; // eax
  struct QReference_s *v5; // eax
  unsigned __int16 *pxObject; // eax
  void (__cdecl *pfHandler)(struct QTask_s *); // ecx
  struct Result_s Rs; // [esp+8h] [ebp-18h] BYREF

  v3 = ptArgList;
  if ( ptArgList->isQVM )
  {
    ptArgList = nullptr;
    QVM_EvalArg(&ptArgList, 4, v3, 0, 1);
    v4 = ptArgList;
  }
  else
  {
    v4 = (struct ArgList_s *)Expression_EvalInt(*ptArgList->aptExpression);
  }
  if ( (unsigned int)(uintptr_t)v4 < 0x1000 )
  {
    v5 = Level_atLevelQTaskID[(uint32_t)(uintptr_t)v4];
    if ( v5 )
    {
      struct QTask_s *pxObject = (struct QTask_s *)v5->pxObject;
      if ( pxObject )
      {
        pfHandler = (void (__cdecl *)(struct QTask_s *))QTask_aatQTaskFinalEvent[MenuWindow_eInitDataEvent][pxObject->eQTaskType].pfHandler;
        if ( pfHandler )
          pfHandler(pxObject);
      }
    }
  }
  Rs.nResult = 1;
  Rs.vResult = 1.0;
  Rs.zResult = (char *)&g_zInitialValue;
  qmemcpy(retstr, &Rs, sizeof(struct Result_s));
  return retstr;
}

// source: j/0/menusystem/menumanager.c:1029  [anchor-mhash]
struct Result_s *__cdecl MenuManager_ActivatePopupScreenCB(
        struct Result_s *retstr,
        void *pxData,
        struct ArgList_s *ptArgList)
{
  struct ArgList_s *v3; // edi
  struct ArgList_s *v4; // eax
  struct Result_s Rs; // [esp+8h] [ebp-18h] BYREF

  v3 = ptArgList;
  if ( ptArgList->isQVM )
  {
    ptArgList = nullptr;
    QVM_EvalArg(&ptArgList, 4, v3, 0, 1);
    v4 = ptArgList;
  }
  else
  {
    v4 = (struct ArgList_s *)Expression_EvalInt(*ptArgList->aptExpression);
  }
  ((struct MenuManager_s *)pxData)->nActivePopupScreenID = (long)(intptr_t)v4;
  ((struct MenuManager_s *)pxData)->eStatus = 16;
  Rs.nResult = 1;
  Rs.vResult = 1.0;
  Rs.zResult = (char *)&g_zInitialValue;
  qmemcpy(retstr, &Rs, sizeof(struct Result_s));
  return retstr;
}

// source: j/0/menusystem/menumanager.c:1051  [anchor-mhash]
struct Result_s *__cdecl MenuManager_DeactivatePopupScreenCB(
        struct Result_s *retstr,
        void *pxData,
        struct ArgList_s *ptArgList)
{
  struct Result_s Rs; // [esp+8h] [ebp-18h] BYREF

  ((struct MenuManager_s *)pxData)->eStatus = 9;
  ((struct MenuManager_s *)pxData)->eNextStatus = 17;
  Rs.nResult = 1;
  Rs.vResult = 1.0;
  Rs.zResult = (char *)&g_zInitialValue;
  qmemcpy(retstr, &Rs, sizeof(struct Result_s));
  return retstr;
}

// source: j/0/menusystem/menumanager.c:1073  [anchor-mhash]
struct Result_s *__cdecl MenuManager_EnableCB(
        struct Result_s *retstr,
        void *pxData,
        struct ArgList_s *ptArgList)
{
  struct ArgList_s *v3; // edi
  struct ArgList_s *v4; // eax
  struct Result_s Rs; // [esp+8h] [ebp-18h] BYREF

  v3 = ptArgList;
  if ( ptArgList->isQVM )
  {
    ptArgList = nullptr;
    QVM_EvalArg(&ptArgList, 4, v3, 0, 1);
    v4 = ptArgList;
  }
  else
  {
    v4 = (struct ArgList_s *)Expression_EvalInt(*ptArgList->aptExpression);
  }
  ((struct MenuManager_s *)pxData)->eStatus = 19 - (v4 != (struct ArgList_s *)1);
  Rs.nResult = 1;
  Rs.vResult = 1.0;
  Rs.zResult = (char *)&g_zInitialValue;
  qmemcpy(retstr, &Rs, sizeof(struct Result_s));
  return retstr;
}

// source: j/0/menusystem/menumanager.c:1102  [anchor-strings]
void __cdecl MenuManager_FreeResources(struct MenuManager_s *ptMenuManager)
{
  int v1; // edi
  struct QSprite_s *p_tSprite; // ebx
  int v3; // edi
  struct StaticTilemap_s **p_ptPicture; // ebp
  int v5; // edi
  struct QSprite_s **p_ptFont; // ebp
  bool v7; // zf
  void *pxMenusResource; // edx
  struct Resource_s *ptHead; // ecx
  struct Resource_s *ptNext; // eax
  unsigned int nType; // eax
  void *pxMenusResource2; // edx
  struct Resource_s *v13; // ecx
  struct Resource_s *v14; // eax
  unsigned int v15; // eax
  int v16; // ebp
  void **apxLanguageResource; // edi
  struct Resource_s *v18; // ecx
  struct Resource_s *v19; // eax
  unsigned int v20; // eax

  v1 = 0;
  if ( ptMenuManager->nSpriteResources > 0 )
  {
    p_tSprite = &ptMenuManager->atSpriteResources[0].tSprite;
    do
    {
      QSprite_DeAlloc(p_tSprite);
      ++v1;
      p_tSprite = (struct QSprite_s *)((char *)p_tSprite + 88);
    }
    while ( v1 < ptMenuManager->nSpriteResources );
  }
  v3 = 0;
  if ( ptMenuManager->nPictureResources > 0 )
  {
    p_ptPicture = &ptMenuManager->atPictureResources[0].ptPicture;
    do
    {
      Picture_Delete(*p_ptPicture);
      ++v3;
      p_ptPicture += 17;
    }
    while ( v3 < ptMenuManager->nPictureResources );
  }
  v5 = 0;
  if ( ptMenuManager->nFontResources > 0 )
  {
    p_ptFont = &ptMenuManager->atFontResources[0].ptFont;
    do
    {
      FontManager_DeleteFont(*p_ptFont);
      ++v5;
      p_ptFont += 17;
    }
    while ( v5 < ptMenuManager->nFontResources );
  }
  v7 = ptMenuManager->isSoundLoaded == 0;
  ptMenuManager->nSpriteResources = 0;
  ptMenuManager->nPictureResources = 0;
  ptMenuManager->nFontResources = 0;
  if ( !v7 )
  {
    SoundSys_UnloadSoundResource((char *)&g_zFileName.aptSelectableItems[13]);
    ptMenuManager->isSoundLoaded = 0;
  }
  pxMenusResource = ptMenuManager->pxMenusResource;
  if ( pxMenusResource )
  {
    ptHead = Resource_tResourceList.ptHead;
    ptNext = Resource_tResourceList.ptHead->ptNext;
    if ( Resource_tResourceList.ptHead->ptNext )
    {
      while ( ptHead->pxData != pxMenusResource )
      {
        ptHead = ptNext;
        ptNext = ptNext->ptNext;
        if ( !ptNext )
          goto LABEL_20;
      }
      nType = ptHead->nType;
      if ( nType != 3 && nType != 1 )
        Resource_Remove(ptHead);
    }
LABEL_20:
    ptMenuManager->pxMenusResource = nullptr;
  }
  pxMenusResource2 = ptMenuManager->pxMenusResource2;
  if ( pxMenusResource2 )
  {
    v13 = Resource_tResourceList.ptHead;
    v14 = Resource_tResourceList.ptHead->ptNext;
    if ( Resource_tResourceList.ptHead->ptNext )
    {
      while ( v13->pxData != pxMenusResource2 )
      {
        v13 = v14;
        v14 = v14->ptNext;
        if ( !v14 )
          goto LABEL_29;
      }
      v15 = v13->nType;
      if ( v15 != 3 && v15 != 1 )
        Resource_Remove(v13);
    }
LABEL_29:
    ptMenuManager->pxMenusResource2 = nullptr;
  }
  v16 = 0;
  if ( ptMenuManager->nLanguageResource > 0 )
  {
    apxLanguageResource = ptMenuManager->apxLanguageResource;
    do
    {
      v18 = Resource_tResourceList.ptHead;
      v19 = Resource_tResourceList.ptHead->ptNext;
      if ( Resource_tResourceList.ptHead->ptNext )
      {
        while ( v18->pxData != *apxLanguageResource )
        {
          v18 = v19;
          v19 = v19->ptNext;
          if ( !v19 )
            goto LABEL_39;
        }
        v20 = v18->nType;
        if ( v20 != 3 && v20 != 1 )
          Resource_Remove(v18);
      }
LABEL_39:
      *apxLanguageResource = nullptr;
      ++v16;
      ++apxLanguageResource;
    }
    while ( v16 < ptMenuManager->nLanguageResource );
  }
  ptMenuManager->nLanguageResource = 0;
}

// source: j/0/menusystem/menumanager.c:1173  [size]
void __cdecl MenuManager_EnumerateFontsCallback(
        struct EnumFontsContext_s *ptEnumFontsContext,
        struct MenuManager_s *ptMenuManager)
{
  struct FontResource_s *v2; // ebx

  v2 = &ptMenuManager->atFontResources[ptMenuManager->nFontResources];
  File_GetFilenameNoPath(v2->zResourceFilename, 0x40u, ptEnumFontsContext->pzFilename);
  v2->ptFont = FontManager_LoadFont(ptEnumFontsContext->pzFilename);
  ++ptMenuManager->nFontResources;
}

// source: j/0/menusystem/menumanager.c:1191  [anchor-mhash]
void __cdecl MenuManager_ResourceCallbackHandler(
        struct FileDirListCallbackContext_s *ptDirListCallbackContext,
        void *pxContext)
{
  struct MenuManager_s *ptMenu = (struct MenuManager_s *)pxContext;
  char *zFilename = ptDirListCallbackContext->zFilename;
  struct SpriteResource_s *ptSpriteRes = &ptMenu->atSpriteResources[ptMenu->nSpriteResources];
  char *v5 = &ptDirListCallbackContext->zFilename[strlen(ptDirListCallbackContext->zFilename) - 3];
  struct PictureResource_s *ptCurrentPictureResource = &ptMenu->atPictureResources[ptMenu->nPictureResources];
  struct FontResource_s *ptFontRes = &ptMenu->atFontResources[ptMenu->nFontResources];
  int v6;
  signed int i;
  char v8;

  if ( !_stricmp(v5, (char *)&g_zFileName.aptSelectableItems[12]) )
  {
    v6 = 0;
  }
  else if ( !_stricmp(v5, (char *)&g_zFileName.aptSelectableItems[11])
         || !_stricmp(v5, (char *)&g_zFileName.aptSelectableItems[10]) )
  {
    v6 = 1;
  }
  else
  {
    if ( _stricmp(v5, (char *)&g_zFileName.aptSelectableItems[9]) )
      return;
    v6 = 2;
  }
  for ( i = strlen(zFilename) - 1; i > 0; --i )
  {
    v8 = zFilename[i - 1];
    if ( v8 == 47 )
      break;
    if ( v8 == 58 )
      break;
    if ( v8 == 92 )
      break;
  }
  if ( v6 )
  {
    if ( v6 == 1 )
    {
      strcpy(ptCurrentPictureResource->zResourceFilename, &ptDirListCallbackContext->zFilename[i]);
      ptCurrentPictureResource->ptPicture = Picture_Load(zFilename);
      ++ptMenu->nPictureResources;
    }
    else
    {
      strcpy(ptFontRes->zResourceFilename, &ptDirListCallbackContext->zFilename[i]);
      ptFontRes->ptFont = FontManager_LoadFont(zFilename);
      ++ptMenu->nFontResources;
    }
  }
  else
  {
    strcpy(ptSpriteRes->zResourceFilename, &ptDirListCallbackContext->zFilename[i]);
    QSprite_Load(&ptSpriteRes->tSprite, zFilename);
    ++ptMenu->nSpriteResources;
  }
}

// source: j/0/menusystem/menumanager.c:1309  [anchor-strings]
void __cdecl MenuManager_LoadLanguageResourceFile(struct MenuManager_s *ptMenuManager, char *zFileName)
{
  #pragma pack(push, 1)
  union
  {
    struct { char v8[4]; };
    struct { char igi2_o1[4]; char zFilename[4]; };
    struct { char igi2_o2[8]; char zTemp[256]; };
    char igi2_extent[264];
  } igi2_frame; // the original stack frame: every local at its own offset
  #pragma pack(pop)
  struct Resource_s *ptResourceV12; unsigned int nResourceSizeV12;
  char *v2; // ebp
  unsigned int i; // edi
  char *v4; // ecx
  int v5; // eax
  void *v6; // eax
  void *v7; // eax

  v2 = Config_azGameLanguage;
  for ( i = 0; i < 0x60; i += 16 )
  {
    sprintf(igi2_frame.zTemp, (char *const)&g_zFileName.aptSelectableItems[3], v2, zFileName);
    if ( Resource_IsLoadedInternal(igi2_frame.zTemp, &ptResourceV12) )
    {
            ptResourceV12->isReferenced = 1;
      v6 = (void *)ptResourceV12->pxData;
    }
    else
    {
      Game_MPRunNetwork(igi2_frame.zTemp);
      v7 = File_Load(igi2_frame.zTemp, &nResourceSizeV12);
      if ( !v7 )
      {
        LDebug_Error("Failed to load resource: '%s'", igi2_frame.zTemp);
        abort();
      }
      v6 = Resource_ParseFile(File_zLastSubstitutedPath, v7, nResourceSizeV12);
    }
    ptMenuManager->apxLanguageResource[ptMenuManager->nLanguageResource] = v6;
    v2 += 16;
    ++ptMenuManager->nLanguageResource;
  }
}

// source: j/0/menusystem/menumanager.c:1335  [anchor-strings]
struct MenuManager_s *__cdecl MenuManager_LoadResources(struct MenuManager_s *ptMenuManager)
{
  #pragma pack(push, 1)
  union
  {
    struct { char zFilename[4]; };
    struct { char igi2_o1[4]; char zMenuResourceDir[256]; };
    char igi2_extent[260];
  } igi2_frame; // the original stack frame: every local at its own offset
  #pragma pack(pop)
  struct Resource_s *ptResourceV12; unsigned int nResourceSizeV12;
  char *zMenuResourcePath; // ebx
  char *v3; // eax
  char v4; // cl
  char *v5; // eax
  char *v6; // ecx
  int v7; // eax
  void *v8; // eax
  void *v9; // eax
  char *v10; // ecx
  unsigned int v11; // eax
  void *v12; // eax
  void *v13; // eax
  char *v14; // edi
  struct MenuManager_s *result; // eax

  zMenuResourcePath = ptMenuManager->zMenuResourcePath;
  strcpy(igi2_frame.zMenuResourceDir, zMenuResourcePath);
  v5 = strrchr(igi2_frame.zMenuResourceDir, 47);
  if ( v5 )
    *v5 = 0;
  MenuManager_FreeResources(ptMenuManager);
  if ( AppContext_tAppContext.isServer == false )
  {
    SoundSys_LoadSoundResource((char *)&g_zFileName.aptSelectableItems[13]);
    ptMenuManager->isSoundLoaded = 1;
  }
  if ( Resource_IsLoadedInternal(zMenuResourcePath, &ptResourceV12) )
  {
        ptResourceV12->isReferenced = 1;
    v8 = (void *)ptResourceV12->pxData;
  }
  else
  {
    Game_MPRunNetwork(zMenuResourcePath);
    v9 = File_Load(zMenuResourcePath, &nResourceSizeV12);
    if ( !v9 )
    {
      LDebug_Error("Failed to load resource: '%s'", zMenuResourcePath);
      goto LABEL_11;
    }
    v8 = Resource_ParseFile(File_zLastSubstitutedPath, v9, nResourceSizeV12);
  }
  ptMenuManager->pxMenusResource = v8;
  Resource_DirList(igi2_frame.zMenuResourceDir, MenuManager_ResourceCallbackHandler, ptMenuManager);
  FontManager_EnumerateFonts(
    (void (__cdecl *)(struct EnumFontsContext_s *, void *))MenuManager_EnumerateFontsCallback,
    ptMenuManager);
  if ( Resource_IsLoadedInternal((char *)&g_zFileName.eHideTempStatus, &ptResourceV12) == false )
  {
    Game_MPRunNetwork((char *)&g_zFileName.eHideTempStatus);
    v13 = File_Load((char *)&g_zFileName.eHideTempStatus, &nResourceSizeV12);
    if ( v13 )
    {
      v12 = Resource_ParseFile(File_zLastSubstitutedPath, v13, nResourceSizeV12);
      goto LABEL_18;
    }
    LDebug_Error("Failed to load resource: '%s'", (char *)&g_zFileName.eHideTempStatus);
LABEL_11:
    abort();
  }
    ptResourceV12->isReferenced = 1;
  v12 = (void *)ptResourceV12->pxData;
LABEL_18:
  ptMenuManager->pxMenusResource2 = v12;
  v14 = &igi2_frame.zFilename[3];
  while ( *++v14 )
    ;
  strcpy(v14, "/missionsprites");
  Resource_DirList(igi2_frame.zMenuResourceDir, MenuManager_ResourceCallbackHandler, ptMenuManager);
  MenuManager_LoadLanguageResourceFile(ptMenuManager, (char *)&g_zFileName.tQTask.tQTaskChildren.ptTail);
  MenuManager_LoadLanguageResourceFile(ptMenuManager, (char *)&g_zFileName);
  return result;
}

// source: j/0/menusystem/menumanager.c:1403  [anchor-caller]
void __cdecl MenuManager_CreateHandler(struct QTask_s *ptQTask, void *pxContext)
{
  enum InputPortDevice_e v2; // ecx
  unsigned __int16 v3; // ax
  struct QTask_s *v4; // eax
  struct ClippingRect_s tClippingRect; // [esp+10h] [ebp-18h] BYREF

  MenuManager_ptQTask = ptQTask;
  Symbol_Register(
    "MenuManager_RequestScreen",
    MenuManager_RequestScreenCB,
    ptQTask,
    2,
    QSCRIPT_SYMBOLCLASS_FUNCTION,
    QSCRIPT_SYMBOLTYPE_VOID,
    QSCRIPT_SYMBOLLIFESPAN_INFINITE);
  Symbol_Register(
    "MenuManager_LeaveMenus",
    MenuManager_LeaveMenusCB,
    ptQTask,
    3,
    QSCRIPT_SYMBOLCLASS_FUNCTION,
    QSCRIPT_SYMBOLTYPE_VOID,
    QSCRIPT_SYMBOLLIFESPAN_INFINITE);
  Symbol_Register(
    "MenuManager_ClearStack",
    (struct Result_s *(__cdecl *)(struct Result_s *__struct_ptr, void *, struct ArgList_s *))MenuManager_ClearStackCB,
    ptQTask,
    1,
    QSCRIPT_SYMBOLCLASS_FUNCTION,
    QSCRIPT_SYMBOLTYPE_VOID,
    QSCRIPT_SYMBOLLIFESPAN_INFINITE);
  Symbol_Register(
    "MenuManager_SetLanguage",
    MenuManager_SetLanguageCB,
    ptQTask,
    1,
    QSCRIPT_SYMBOLCLASS_FUNCTION,
    QSCRIPT_SYMBOLTYPE_VOID,
    QSCRIPT_SYMBOLLIFESPAN_INFINITE);
  Symbol_Register(
    "MenuManager_PushScreen",
    MenuManager_PushScreenCB,
    ptQTask,
    1,
    QSCRIPT_SYMBOLCLASS_FUNCTION,
    QSCRIPT_SYMBOLTYPE_VOID,
    QSCRIPT_SYMBOLLIFESPAN_INFINITE);
  Symbol_Register(
    "MenuManager_PopScreen",
    MenuManager_PopScreenCB,
    ptQTask,
    1,
    QSCRIPT_SYMBOLCLASS_FUNCTION,
    QSCRIPT_SYMBOLTYPE_VOID,
    QSCRIPT_SYMBOLLIFESPAN_INFINITE);
  Symbol_Register(
    "MenuManager_ForceUpdateWindow",
    MenuManager_ForceUpdateWindowCB,
    ptQTask,
    1,
    QSCRIPT_SYMBOLCLASS_FUNCTION,
    QSCRIPT_SYMBOLTYPE_VOID,
    QSCRIPT_SYMBOLLIFESPAN_INFINITE);
  Symbol_Register(
    "MenuManager_ActivatePopupScreen",
    MenuManager_ActivatePopupScreenCB,
    ptQTask,
    1,
    QSCRIPT_SYMBOLCLASS_FUNCTION,
    QSCRIPT_SYMBOLTYPE_VOID,
    QSCRIPT_SYMBOLLIFESPAN_INFINITE);
  Symbol_Register(
    "MenuManager_DeactivatePopuScreen",
    (struct Result_s *(__cdecl *)(struct Result_s *__struct_ptr, void *, struct ArgList_s *))MenuManager_DeactivatePopupScreenCB,
    ptQTask,
    0,
    QSCRIPT_SYMBOLCLASS_FUNCTION,
    QSCRIPT_SYMBOLTYPE_VOID,
    QSCRIPT_SYMBOLLIFESPAN_INFINITE);
  Symbol_Register(
    "MenuManager_SetEnabled",
    MenuManager_EnableCB,
    ptQTask,
    1,
    QSCRIPT_SYMBOLCLASS_FUNCTION,
    QSCRIPT_SYMBOLTYPE_VOID,
    QSCRIPT_SYMBOLLIFESPAN_INFINITE);
  Symbol_Register(
    "MENUMANAGER_QUIT",
    (struct Result_s *(__cdecl *)(struct Result_s *__struct_ptr, void *, struct ArgList_s *))Script_ConstInt,
    (void *)0xB,
    4,
    QSCRIPT_SYMBOLCLASS_CONSTANT,
    QSCRIPT_SYMBOLTYPE_INT,
    QSCRIPT_SYMBOLLIFESPAN_INFINITE);
  Symbol_Register(
    "MENUMANAGER_QUITTOMAINMENU",
    (struct Result_s *(__cdecl *)(struct Result_s *__struct_ptr, void *, struct ArgList_s *))Script_ConstInt,
    (void *)0xC,
    4,
    QSCRIPT_SYMBOLCLASS_CONSTANT,
    QSCRIPT_SYMBOLTYPE_INT,
    QSCRIPT_SYMBOLLIFESPAN_INFINITE);
  Symbol_Register(
    "MENUMANAGER_STARTGAME",
    (struct Result_s *(__cdecl *)(struct Result_s *__struct_ptr, void *, struct ArgList_s *))Script_ConstInt,
    (void *)0xE,
    4,
    QSCRIPT_SYMBOLCLASS_CONSTANT,
    QSCRIPT_SYMBOLTYPE_INT,
    QSCRIPT_SYMBOLLIFESPAN_INFINITE);
  Symbol_Register(
    "MENUMANAGER_JOINGAME",
    (struct Result_s *(__cdecl *)(struct Result_s *__struct_ptr, void *, struct ArgList_s *))Script_ConstInt,
    (void *)0xF,
    4,
    QSCRIPT_SYMBOLCLASS_CONSTANT,
    QSCRIPT_SYMBOLTYPE_INT,
    QSCRIPT_SYMBOLLIFESPAN_INFINITE);
  Symbol_Register(
    "MENUMANAGER_IDLE",
    (struct Result_s *(__cdecl *)(struct Result_s *__struct_ptr, void *, struct ArgList_s *))Script_ConstInt,
    (void *)0xA,
    4,
    QSCRIPT_SYMBOLCLASS_CONSTANT,
    QSCRIPT_SYMBOLTYPE_INT,
    QSCRIPT_SYMBOLLIFESPAN_INFINITE);
  Symbol_Register(
    (char *)&g_zSpriteName.tQTaskChildren.ptMiddle,
    (struct Result_s *(__cdecl *)(struct Result_s *__struct_ptr, void *, struct ArgList_s *))Script_ConstInt,
    (void *)0xD,
    4,
    QSCRIPT_SYMBOLCLASS_CONSTANT,
    QSCRIPT_SYMBOLTYPE_INT,
    QSCRIPT_SYMBOLLIFESPAN_INFINITE);
  /* Retail offset 9750: 243 * 40-byte QTask + ref-list tail + 2. */
  ((struct MenuManager_s *)ptQTask)->isCloseKeyboard = 0;
  if ( Keyboard_tKeyboard.isConnected )
  {
    v2 = INPUTPORT_DEVICE_NONE;
    if ( Mouse_tMouse.isConnected )
      v2 = INPUTPORT_DEVICE_MOUSE;
    InputPort_Init(
      INPUTPORT_0,
      Config_tConfig.atPlayerProfile[Config_tConfig.iActiveProfile].tInputOptions.nRemapButton,
      Config_tConfig.atPlayerProfile[Config_tConfig.iActiveProfile].tInputOptions.atRemapButtonTable,
      v2,
      0.05000000074505806,
      0.0033333334140479565,
      0.0033333334140479565,
      0.25,
      0.0033333334140479565,
      0.0033333334140479565,
      0.05000000074505806,
      0.0033333334140479565,
      0.0033333334140479565,
      0.25,
      0.0033333334140479565,
      0.0033333334140479565);
    InputPort_atInputPort[0].isActive = true;
  }
  tKeyboardBuffer.iBufferIndex = 0;
  tKeyboardBuffer.nBuffer = 0;
  tKeyboardBuffer.isKeyboardActive = 1;
  tKeyboardBuffer.isFreezeEscape = 0;
  Main_RegisterWinProcCallback(KeyInterface_WinProcHandler);
  struct MenuManager_s *ptMenu = (struct MenuManager_s *)ptQTask;

  ptMenu->isCloseKeyboard = 1;
  tClippingRect.vWidth = (float)Display_tActiveMode.nWidth;
  tClippingRect.vX = 0.0;
  tClippingRect.vY = 0.0;
  tClippingRect.vHeight = (float)Display_tActiveMode.nHeight;
  RenderContext_Alloc(&ptMenu->tRenderContext, 1);
  RenderContext_SetClippingRect(&ptMenu->tRenderContext, &tClippingRect);
  v3 = Cursor_eQTaskType;
  ptMenu->nActiveMenuScreenID = -1;
  ptMenu->nActivePopupScreenID = -1;
  ptMenu->zDefaultMenuExpression = nullptr;
  ptMenu->ptActiveMenuScreen = nullptr;
  ptMenu->ptActivePopupScreen = nullptr;
  ptMenu->isSave = 0;
  ptMenu->isSymbolsCreated = 0;
  ptMenu->tMenuInputContext.isButtonDown = 0;
  ptMenu->zMenuResourcePath[0] = 0;
  ptMenu->pxMenusResource = nullptr;
  ptMenu->pxMenusResource2 = nullptr;
  ptMenu->nLanguageResource = 0;
  ptMenu->nSpriteResources = 0;
  ptMenu->nFontResources = 0;
  ptMenu->isSoundLoaded = 0;
  ptMenu->ptActiveKeyboardItem = nullptr;
  ptMenu->nPictureResources = 0;
  v4 = QTask_NewFn(nullptr, v3, ptQTask);
  ptMenu->ptBackgroundFX = nullptr;
  ptMenu->iMenuStack = 0;
  ptMenu->zEnableDemoExpression = nullptr;
  ptMenu->ptCaptureMouseWheelQTaskRef = nullptr;
  ptMenu->ptCaptureKeyboardQTaskRef = nullptr;
  ptMenu->eHideTempStatus = -1;
  ptMenu->isDisableFading = 0;
  ptMenu->ptCursor = v4;
  ptMenu->isEnableNavigation = 1;
}

// source: j/0/menusystem/menumanager.c:1523  [anchor-caller]
void __cdecl MenuManager_DeleteHandler(struct QTask_s *ptQTask)
{
  struct MenuManager_s *ptMenu = (struct MenuManager_s *)ptQTask;
  struct QReference_s *ptParent;
  struct QReference_s *v2;
  int v3; // ecx
  struct QReference_s *v4; // eax
  void (__cdecl *pfHandler)(struct QTask_s *); // eax
  unsigned __int8 tOldBackgroundColor; // [esp+10h] [ebp-Ch]
  unsigned __int8 tOldBackgroundColor_4; // [esp+14h] [ebp-8h]
  unsigned __int8 tOldBackgroundColor_8; // [esp+18h] [ebp-4h]

  ptParent = ptMenu->ptCaptureKeyboardQTaskRef;
  if ( ptParent )
  {
    QReference_Delete(ptParent, &QTask_tQTaskRefPool);
    ptMenu->ptCaptureKeyboardQTaskRef = nullptr;
  }
  v2 = ptMenu->ptCaptureMouseWheelQTaskRef;
  if ( v2 )
  {
    QReference_Delete(v2, &QTask_tQTaskRefPool);
    ptMenu->ptCaptureMouseWheelQTaskRef = nullptr;
  }
  if ( ptMenu->isPlayMusic )
    SoundSys_ClearPlayList();
  if ( ptMenu->isCloseKeyboard )
  {
    KeyInterface_Close();
    ptMenu->isCloseKeyboard = 0;
  }
  QTask_Delete(ptMenu->ptCursor);
  MenuManager_FreeResources(ptMenu);
  RenderContext_DeAlloc(&ptMenu->tRenderContext);
  if ( ptMenu->nOldFlowFrequency > -1 )
  {
    tOldBackgroundColor_8 = Display_tBackgroundColor.nZ;
    tOldBackgroundColor = Display_tBackgroundColor.nX;
    tOldBackgroundColor_4 = Display_tBackgroundColor.nY;
    Display_tBackgroundColor.nX = 0;
    Display_tBackgroundColor.nY = 0;
    Display_tBackgroundColor.nZ = 0;
    if ( Display_isModeSet )
      RenderMode_tActiveRenderMode.apfRenderModeMethod[Display_eClearMethod](nullptr);
    Display_tBackgroundColor.nX = tOldBackgroundColor;
    Display_tBackgroundColor.nY = tOldBackgroundColor_4;
    Display_tBackgroundColor.nZ = tOldBackgroundColor_8;
    Flow_SetFrequency(ptMenu->nOldFlowFrequency);
  }
  v3 = 0;
  while ( 1 )
  {
    v4 = Level_atLevelQTaskID[v3];
    if ( v4 )
    {
      if ( v4->pxObject == ptQTask )
        break;
    }
    if ( ++v3 >= 4096 )
      goto LABEL_21;
  }
  if ( v3 >= 0 )
  {
    pfHandler = (void (__cdecl *)(struct QTask_s *))QTask_aatQTaskFinalEvent[Level_eRemoveLevelScriptSymbolsEvent][ptQTask->eQTaskType].pfHandler;
    if ( pfHandler )
      pfHandler(ptQTask);
  }
LABEL_21:
  if ( ptMenu->zDefaultMenuExpression )
  {
    Mem_DeAllocFn(ptMenu->zDefaultMenuExpression);
    ptMenu->zDefaultMenuExpression = nullptr;
  }
  if ( ptMenu->zEnableDemoExpression )
  {
    Mem_DeAllocFn(ptMenu->zEnableDemoExpression);
    ptMenu->zEnableDemoExpression = nullptr;
  }
  Symbol_Remove("MenuManager_RequestScreen");
  Symbol_Remove("MenuManager_LeaveMenus");
  Symbol_Remove("MenuManager_SetLanguage");
  Symbol_Remove("MenuManager_ClearStack");
  Symbol_Remove("MenuManager_PushScreen");
  Symbol_Remove("MenuManager_PopScreen");
  Symbol_Remove("MenuManager_ForceUpdateWindow");
  Symbol_Remove("MenuManager_ActivatePopupScreen");
  Symbol_Remove("MenuManager_DeactivatePopuScreen");
  Symbol_Remove("MenuManager_SetEnabled");
  Symbol_Remove("MENUMANAGER_QUIT");
  Symbol_Remove("MENUMANAGER_QUITTOMAINMENU");
  Symbol_Remove("MENUMANAGER_IDLE");
  Symbol_Remove((char *)&g_zSpriteName.tQTaskChildren.ptMiddle);
  Symbol_Remove("MENUMANAGER_STARTGAME");
  Symbol_Remove("MENUMANAGER_JOINGAME");
  MenuManager_ptQTask = nullptr;
}

// source: j/0/menusystem/menumanager.c:1617  [anchor-caller]
void __cdecl MenuManager_UpdateInternalDataHandler(struct QTask_s *ptQTask, void *pxContext)
{
  struct MenuManager_s *ptMenu = (struct MenuManager_s *)ptQTask;
  struct QReference_s *v3;
  struct QTask_s *pxObject;

  if ( (unsigned int)ptMenu->nActiveMenuScreenID < 0x1000 && (v3 = Level_atLevelQTaskID[ptMenu->nActiveMenuScreenID]) != nullptr )
    pxObject = (struct QTask_s *)v3->pxObject;
  else
    pxObject = nullptr;
  ptMenu->ptActiveMenuScreen = pxObject;
  if ( pxContext && *(_DWORD *)pxContext )
  {
    MenuManager_LoadResources(ptMenu);
  }
  else if ( pxObject )
  {
    ((void (__cdecl *)(struct QTask_s *))QTask_aatQTaskFinalEvent[MenuWindow_eFormatEvent][pxObject->eQTaskType].pfHandler)(pxObject);
  }
  ((struct Cursor_t *)ptMenu->ptCursor)->ptQSprite = MenuManager_GetSprite(ptQTask, (char *)&g_zSpriteName);
  ptMenu->eGameLanguage = Config_tConfig.atPlayerProfile[Config_tConfig.iActiveProfile].tGameOptions.eLanguage;
}

// source: j/0/menusystem/menumanager.c:1666  [anchor-callee]
int __cdecl MenuManager_GetDefaultMenuID(struct QTask_s *ptQTask)
{
  struct MenuManager_s *ptMenu = (struct MenuManager_s *)ptQTask;
  int result; // eax
  struct QReference_s *v3; // ecx

  if ( !ptMenu->zDefaultMenuExpression )
    return -1;
  if ( !strlen(ptMenu->zDefaultMenuExpression) )
    return -1;
  result = Script_ParseLineInt32(ptMenu->zDefaultMenuExpression);
  if ( (unsigned int)result >= 0x1000 )
    return -1;
  v3 = Level_atLevelQTaskID[result];
  if ( !v3 || !v3->pxObject )
    return -1;
  return result;
}

// source: j/0/menusystem/menumanager.c:1690  [anchor-caller]
void __cdecl MenuManager_UpdateInternalDataAfterLoadHandler(struct QTask_s *ptQTask)
{
  struct MenuManager_s *ptMenu = (struct MenuManager_s *)ptQTask;
  int DefaultMenuID; // eax
  struct QReference_s *v2; // eax

  DefaultMenuID = MenuManager_GetDefaultMenuID(ptQTask);
  if ( DefaultMenuID >= 0 )
  {
    ptMenu->nActiveMenuScreenID = DefaultMenuID;
    if ( DefaultMenuID < 4096 && (v2 = Level_atLevelQTaskID[DefaultMenuID]) != nullptr )
      ptMenu->ptActiveMenuScreen = (struct QTask_s *)v2->pxObject;
    else
      ptMenu->ptActiveMenuScreen = nullptr;
  }
}

// source: j/0/menusystem/menumanager.c:1714  [size]
void __cdecl MenuManager_GetParameterListHandler(struct QTask_s *ptQTask, void *pxContext)
{
  *(struct ParameterList_s **)pxContext = MenuManager_ptParameterList;
}

// source: j/0/menusystem/menumanager.c:1730  [anchor-mhash]
struct Result_s *__cdecl MenuManager_GetActiveMenuScreen(
        struct Result_s *retstr,
        void *pxContext,
        struct ArgList_s *ptArgList)
{
  struct QTask_s *ptHead;
  int v4; // ecx
  struct QReference_s *v5; // eax
  int v6; // ecx
  struct QReference_s *v7; // eax
  struct Result_s Rs; // [esp+Ch] [ebp-18h] BYREF

  if ( MenuManager_ptQTask && (ptHead = ((struct MenuManager_s *)MenuManager_ptQTask)->ptActiveMenuScreen) != nullptr )
  {
    v4 = 0;
    while ( 1 )
    {
      v5 = Level_atLevelQTaskID[v4];
      if ( v5 )
      {
        if ( v5->pxObject == ptHead )
          break;
      }
      if ( ++v4 >= 4096 )
      {
        Rs.nResult = -1;
        goto LABEL_8;
      }
    }
    Rs.nResult = v4;
LABEL_8:
    v6 = 0;
    while ( 1 )
    {
      v7 = Level_atLevelQTaskID[v6];
      if ( v7 )
      {
        if ( v7->pxObject == ptHead )
          break;
      }
      if ( ++v6 >= 4096 )
      {
        Rs.vResult = (double)-1;
        goto LABEL_16;
      }
    }
    Rs.vResult = (double)v6;
  }
  else
  {
    Rs.nResult = -1;
    Rs.vResult = -1.0;
  }
LABEL_16:
  Rs.zResult = (char *)&g_zInitialValue;
  qmemcpy(retstr, &Rs, sizeof(struct Result_s));
  return retstr;
}

// source: j/0/menusystem/menumanager.c:1750  [anchor-caller]
void __cdecl MenuManager_RunHandler(struct QTask_s *ptQTask)
{
  struct MenuManager_s *ptMenu = (struct MenuManager_s *)ptQTask;
  static struct MenuInputContext_t s_tPrevDemoInput;
  static void *s_ptPrevDemoScreen = nullptr;
  static void *s_ptPrevDemoSelected = nullptr;
  struct QTask_s *ptNext; // eax
  BOOL v5; // edx

  if ( AppContext_tAppContext.isDebugged && ptMenu->eStatus != 20 )
  {
    if ( ptMenu->ptActiveMenuScreen )
      MenuManager_UpdateKeyboardHandling(ptMenu);
    if ( ptMenu->isPlayMusic && ptMenu->isSoundLoaded )
      MenuManager_PlayMusic(ptQTask);
    ptNext = ptMenu->ptBackgroundFX;
    if ( ptNext )
      ((void (__cdecl *)(struct QTask_s *))QTask_aatQTaskFinalEvent[1][ptNext->eQTaskType].pfHandler)(ptNext);
    ((void (__cdecl *)(struct QTask_s *))QTask_aatQTaskFinalEvent[1][ptMenu->ptCursor->eQTaskType].pfHandler)(ptMenu->ptCursor);
    if ( ptMenu->isDemoMode )
    {
      if ( memcmp(&ptMenu->tMenuInputContext, &s_tPrevDemoInput, sizeof(struct MenuInputContext_t))
        || ptMenu->ptActiveKeyboardItem != s_ptPrevDemoSelected
        || ptMenu->ptActiveMenuScreen != s_ptPrevDemoScreen
        || tKeyboardBuffer.nBuffer
        || ptMenu->isResetDemoModeTimer
        || ptMenu->iMenuStack )
      {
        dword_717CDC = 0;
      }
      else
      {
        if ( ptMenu->zEnableDemoExpression && Script_ParseLineInt32(ptMenu->zEnableDemoExpression) && dword_717CDC > 3600 )
        {
          QTask_Delete(ptQTask);
          Flow_ptFlow->eRequestedEvent = 9;
          dword_717CDC = 0;
          return;
        }
        ++dword_717CDC;
      }
      qmemcpy(&s_tPrevDemoInput, &ptMenu->tMenuInputContext, sizeof(struct MenuInputContext_t));
      s_ptPrevDemoScreen = ptMenu->ptActiveMenuScreen;
      s_ptPrevDemoSelected = ptMenu->ptActiveKeyboardItem;
      ptMenu->isResetDemoModeTimer = 0;
    }
    if ( ptMenu->eStatus != 10 )
      dword_717D00 = 0;
    switch ( (unsigned int)ptMenu->eStatus )
    {
      case 0u:
      case 1u:
        MenuManager_ActivateScreen(ptQTask, ptMenu->nActiveMenuScreenID, (enum bool)(ptMenu->eStatus == 0));
        ptMenu->eStatus = 6;
        ptMenu->nFadeCount = 0;
        ptMenu->nRenderFadeCount = 0;
        ptMenu->nPrevRenderFadeCount = 0;
        return;
      case 2u:
        MenuManager_ActivateScreen(ptQTask, ptMenu->nActiveMenuScreenID, true);
        ptMenu->eStatus = 6;
        ptMenu->nFadeCount = 16;
        ptMenu->nRenderFadeCount = 16;
        ptMenu->nPrevRenderFadeCount = 16;
        return;
      case 3u:
        MenuManager_HandleKeyboard(ptMenu);
        if ( ptMenu->isEnableNavigation )
        {
          struct Cursor_t *ptCursor = (struct Cursor_t *)ptMenu->ptCursor;
          char isPrevDown = ptCursor->isPrevButtonDown;
          char isDown = ptCursor->isButtonDown;
          char isChanged = (isDown != isPrevDown);
          ptMenu->tMenuInputContext.isPressed = (unsigned char)isDown & (unsigned char)isChanged;
          ptMenu->tMenuInputContext.isButtonDown = isDown;
          ptMenu->tMenuInputContext.isReleased = (unsigned char)isChanged & (isDown == 0);
          ptMenu->tMenuInputContext.nX = ptCursor->nX + 320 - (Display_tActiveMode.nWidth >> 1);
          ptMenu->tMenuInputContext.nY = 240 - (Display_tActiveMode.nHeight >> 1) + ptCursor->nY;
        }
        goto LABEL_63;
      case 4u:
        ptMenu->tMenuInputContext.isPressed = 0;
        ptMenu->tMenuInputContext.isReleased = 0;
        ptMenu->tMenuInputContext.isButtonDown = 0;
        goto LABEL_63;
      case 5u:
        MenuManager_UpdateLanguage(ptMenu, 0);
        ptMenu->eStatus = 6;
        ptMenu->nFadeCount = 0;
        ptMenu->nRenderFadeCount = 0;
        ptMenu->nPrevRenderFadeCount = 0;
        return;
      case 6u:
      case 8u:
        if ( ptMenu->nFadeCount != 16 )
          ptMenu->nFadeCount += (ptMenu->isOwnDisplay == 0) + 1;
        if ( ptMenu->nPrevRenderFadeCount == 16 )
        {
          ptMenu->eStatus = 3;
          tKeyboardBuffer.iBufferIndex = 0;
          tKeyboardBuffer.nBuffer = 0;
        }
        return;
      case 7u:
      case 9u:
        if ( ptMenu->nFadeCount )
          ptMenu->nFadeCount -= (ptMenu->isOwnDisplay == 0) + 1;
        if ( !ptMenu->nPrevRenderFadeCount )
        {
          ptMenu->eStatus = ptMenu->eNextStatus;
          MenuManager_DeactivatePopupScreen(ptMenu);
        }
        return;
      case 0xAu:
        v5 = (Keyboard_tKeyboard.anCurrentKey[1] & 0x80u) != 0 && (Keyboard_tKeyboard.anPreviousKey[1] & 0x80) == 0;
        if ( LevelFlow_LevelFailed() == false || LOBYTE(Game_GetPlayerQTask(0)[29].tQTaskRefList.ptHead) )
          goto LABEL_37;
        if ( dword_717D00 > 150 )
        {
          dword_717D00 = 0;
LABEL_38:
          ptMenu->ptActiveMenuScreen = nullptr;
          ((struct MenuManager_s *)MenuManager_ptQTask)->isEnableNavigation = 1;
          ((struct MenuManager_s *)MenuManager_ptQTask)->nActiveMenuScreenID = MenuManager_GetDefaultMenuID(ptQTask);
          ((struct MenuManager_s *)MenuManager_ptQTask)->eStatus = 0;
          if ( Game_IsPaused() == false )
            Game_SetPaused(true);
          return;
        }
        ++dword_717D00;
LABEL_37:
        if ( v5 )
          goto LABEL_38;
        if ( Game_IsPaused() )
          Game_SetPaused(false);
        break;
      case 0xBu:
        QTask_Delete(ptQTask);
        Flow_ptFlow->eRequestedEvent = 1;
        return;
      case 0xCu:
        NetManager_LeaveGame();
        NetManager_Quit();
        ptMenu->eStatus = 10;
        return;
      case 0xDu:
        Flow_ptFlow->eRequestedEvent = 5;
        ptMenu->eStatus = 10;
        return;
      case 0xEu:
        QTask_Delete(ptQTask);
        Flow_ptFlow->eRequestedEvent = 4;
        return;
      case 0xFu:
        QTask_Delete(ptQTask);
        Flow_ptFlow->eRequestedEvent = 10;
        return;
      case 0x10u:
        MenuManager_ActivatePopupScreen(ptMenu);
        ptMenu->eStatus = 8;
        ptMenu->nFadeCount = 0;
        ptMenu->nPrevRenderFadeCount = 0;
        ptMenu->nRenderFadeCount = 0;
        return;
      case 0x11u:
        ptMenu->eStatus = 3;
        ptMenu->nFadeCount = 16;
        ptMenu->nPrevRenderFadeCount = 16;
        ptMenu->nRenderFadeCount = 16;
        return;
      case 0x12u:
        return;
      case 0x13u:
        ptMenu->eStatus = 10;
        return;
      default:
LABEL_63:
        if ( ptMenu->ptActivePopupScreen )
        {
          ((void (__cdecl *)(struct QTask_s *))QTask_aatQTaskFinalEvent[1][ptMenu->ptActivePopupScreen->eQTaskType].pfHandler)(ptMenu->ptActivePopupScreen);
          ((struct Cursor_t *)ptMenu->ptCursor)->isMoved = 0;
        }
        else
        {
          if ( ptMenu->ptActiveMenuScreen )
            ((void (__cdecl *)(struct QTask_s *))QTask_aatQTaskFinalEvent[1][ptMenu->ptActiveMenuScreen->eQTaskType].pfHandler)(ptMenu->ptActiveMenuScreen);
          ((struct Cursor_t *)ptMenu->ptCursor)->isMoved = 0;
        }
        return;
    }
  }
}

// source: j/0/menusystem/menumanager.c:2071  [anchor-mhash]
void __cdecl MenuManager_DrawHandler(struct QTask_s *ptQTask)
{
  struct MenuManager_s *ptMenu = (struct MenuManager_s *)ptQTask;

  if ( ptMenu->eStatus != 20 )
  {
    if ( ptMenu->ptActiveMenuScreen && ptMenu->eStatus != 10 )
    {
      qmemcpy(
        &RenderContext_tActiveRenderContext,
        &ptMenu->tRenderContext,
        sizeof(RenderContext_tActiveRenderContext));
      ++RenderContext_nActiveRenderContextTimeStamp;
      ptMenu->tRenderContext.ptNext = nullptr;
      ptMenu->tRenderContext.ptPrev = nullptr;
      List_AddTail(&ptMenu->tRenderContext, (intptr_t)&RenderContext_tDrawList);
      if ( ptMenu->eStatus == 3 && ptMenu->isEnableNavigation )
        ((void (__cdecl *)(struct QTask_s *))QTask_aatQTaskFinalEvent[Screen_eDrawQTaskEvent][ptMenu->ptCursor->eQTaskType].pfHandler)(ptMenu->ptCursor);
      if ( ptMenu->ptActivePopupScreen )
      {
        ptMenu->nRealFadeCount = ptMenu->nFadeCount;
        ((void (__cdecl *)(struct QTask_s *))QTask_aatQTaskFinalEvent[Screen_eDrawQTaskEvent][ptMenu->ptActivePopupScreen->eQTaskType].pfHandler)(ptMenu->ptActivePopupScreen);
      }
      if ( ptMenu->ptActiveMenuScreen )
      {
        if ( ptMenu->eStatus == 8 || ptMenu->eStatus == 9 || ptMenu->eStatus == 17 )
          ptMenu->nRealFadeCount = 16;
        else
          ptMenu->nRealFadeCount = ptMenu->nFadeCount;
        ((void (__cdecl *)(struct QTask_s *))QTask_aatQTaskFinalEvent[Screen_eDrawQTaskEvent][ptMenu->ptActiveMenuScreen->eQTaskType].pfHandler)(ptMenu->ptActiveMenuScreen);
      }
    }
    ptMenu->nPrevRenderFadeCount = ptMenu->nRenderFadeCount;
    ptMenu->nRenderFadeCount = ptMenu->nFadeCount;
  }
}

// source: j/0/menusystem/menumanager.c:2133  [size]
void __cdecl MenuManager_RegisterScriptSymbolsHandler(struct QTask_s *ptQTask)
{
  struct MenuManager_s *ptMenu = (struct MenuManager_s *)ptQTask;
  if ( !ptMenu->isSymbolsCreated )
    ptMenu->isSymbolsCreated = 1;
}

// source: j/0/menusystem/menumanager.c:2152  [size]
void __cdecl MenuManager_RemoveScriptSymbolsHandler(struct QTask_s *ptQTask)
{
  struct MenuManager_s *ptMenu = (struct MenuManager_s *)ptQTask;
  if ( ptMenu->isSymbolsCreated )
    ptMenu->isSymbolsCreated = 0;
}

// source: j/0/menusystem/menumanager.c:2175  [size]
void __cdecl MenuManager_Delete(struct QTask_s *ptQTask)
{
  QTask_Delete(ptQTask);
}

// source: j/0/menusystem/menumanager.c:2189  [anchor-callee]
struct StaticTilemap_s *__cdecl MenuManager_GetPicture(
        struct QTask_s *ptQTask,
        char *zPictureName)
{
  struct MenuManager_s *ptMenu = (struct MenuManager_s *)ptQTask;
  int v2; // esi

  for ( v2 = 0; v2 < ptMenu->nPictureResources; ++v2 )
  {
    if ( !_stricmp(zPictureName, ptMenu->atPictureResources[v2].zResourceFilename) )
      return ptMenu->atPictureResources[v2].ptPicture;
  }
  return nullptr;
}

// source: j/0/menusystem/menumanager.c:2221  [anchor-callee]
struct QSprite_s *__cdecl MenuManager_GetSprite(struct QTask_s *ptQTask, char *zSpriteName)
{
  struct MenuManager_s *ptMenu = (struct MenuManager_s *)ptQTask;
  int v2; // esi

  for ( v2 = 0; v2 < ptMenu->nSpriteResources; ++v2 )
  {
    if ( !_stricmp(zSpriteName, ptMenu->atSpriteResources[v2].zResourceFilename) )
      return &ptMenu->atSpriteResources[v2].tSprite;
  }
  return nullptr;
}

// source: j/0/menusystem/menumanager.c:2253  [anchor-callee]
struct QSprite_s *__cdecl MenuManager_GetFont(struct QTask_s *ptQTask, char *zFontName)
{
  struct MenuManager_s *ptMenu = (struct MenuManager_s *)ptQTask;
  int v2; // esi

  for ( v2 = 0; v2 < ptMenu->nFontResources; ++v2 )
  {
    if ( !_stricmp(zFontName, ptMenu->atFontResources[v2].zResourceFilename) )
      return ptMenu->atFontResources[v2].ptFont;
  }
  return nullptr;
}

// source: j/0/menusystem/menumanager.c:2285  [size]
struct MenuInputContext_t *__cdecl MenuManager_GetInputContext(struct QTask_s *ptQTask)
{
  return &((struct MenuManager_s *)ptQTask)->tMenuInputContext;
}

// source: j/0/menusystem/menumanager.c:2301  [size]
struct QTask_s *__cdecl MenuManager_Pause(struct QTask_s *ptQTask)
{
  ((struct MenuManager_s *)ptQTask)->eStatus = 4;
  return ptQTask;
}

// source: j/0/menusystem/menumanager.c:2317  [size]
struct QTask_s *__cdecl MenuManager_Unpause(struct QTask_s *ptQTask)
{
  ((struct MenuManager_s *)ptQTask)->eStatus = 3;
  return ptQTask;
}

// source: j/0/menusystem/menumanager.c:2333  [size]
void __cdecl MenuManager_SetSelectedWindow(struct QTask_s *ptQTask, struct QTask_s *ptSelectedWindow)
{
  struct MenuManager_s *ptMenu = (struct MenuManager_s *)ptQTask;
  struct MenuWindow_t *ptSel = (struct MenuWindow_t *)ptSelectedWindow;
  int v3; // ecx
  struct MenuWindow_t *ptTail; // edx
  struct QHashTable_s *v7; // esi
  unsigned int v8; // eax
  struct Sample_s *v9; // edx
  unsigned int v10; // ecx
  struct SoundModify_t ptModify; // [esp+8h] [ebp-64h] BYREF

  v3 = 0;
  if ( ptMenu->nNumKeyboardItems > 0 )
  {
    for ( ; ptMenu->aptSelectableItems[v3] != ptSel; )
    {
      if ( ++v3 >= ptMenu->nNumKeyboardItems )
        return;
    }
    ptTail = ptMenu->ptActiveKeyboardItem;
    if ( ptTail != ptSel )
    {
      if ( ptTail )
        ptTail->isSelectedByKeyboard = 0;
      ptMenu->iActiveKeyboardItem = v3;
      ptMenu->ptActiveKeyboardItem = ptMenu->aptSelectableItems[v3];
      if ( ptMenu->ptActiveKeyboardItem )
        ptMenu->ptActiveKeyboardItem->isSelectedByKeyboard = 1;
      if ( !SoundSys_isSoundDisabled )
      {
        v7 = Sound_ptSampleHashTable;
        v8 = Sound_ptSampleHashTable->tPrivate.pfHashFunction(
               Sound_ptSampleHashTable->tPrivate.nHashTableSize,
               &g_zFileName.aptSelectableItems[22]);
        v9 = (struct Sample_s *)((void *(__cdecl *)(struct QHashTable_s *, unsigned int, const void *))Sound_ptSampleHashTable->tPrivate.pfFindElement)(v7, v8, (const void *)(&g_zFileName.aptSelectableItems[22]));
        Sound_DefaultSoundModify(&ptModify);
        v10 = SoundSys_nCurrentID++;
        SoundSys_AddSoundToRequestlist(v10, v9, 1u, &ptModify);
      }
    }
  }
}

// source: j/0/menusystem/menumanager.c:2364  [size]
int __cdecl MenuManager_GetFadeCount(struct QTask_s *ptQTask)
{
  return ((struct MenuManager_s *)ptQTask)->nRealFadeCount;
}

// source: j/0/menusystem/menumanager.c:2377  [size]
struct QTask_s *__cdecl MenuManager_GetBackgroundFXTask(struct QTask_s *ptQTask)
{
  return ((struct MenuManager_s *)ptQTask)->ptBackgroundFX;
}

// source: j/0/menusystem/menumanager.c:2392  [size]
void __cdecl MenuManager_SetActiveMenuAndState(
        int nMenuID,
        enum MenuManagerStatus_e eState)
{
  struct MenuManager_s *v2 = (struct MenuManager_s *)MenuManager_ptQTask;

  v2->nActiveMenuScreenID = nMenuID;
  v2->eStatus = eState;
}

// source: j/0/menusystem/menumanager.c:2415  [size]
void __cdecl MenuManager_SetActiveMenu(int nMenuID)
{
  struct MenuManager_s *v1 = (struct MenuManager_s *)MenuManager_ptQTask;

  v1->nActiveMenuScreenID = nMenuID;
  v1->eStatus = 0;
}

// source: j/0/menusystem/menumanager.c:2428  [size]
int __cdecl MenuManager_GetActiveMenu()
{
  return ((struct MenuManager_s *)MenuManager_ptQTask)->nActiveMenuScreenID;
}

// source: j/0/menusystem/menumanager.c:2446  [anchor-hash]
enum bool __cdecl MenuManager_IsInGameMenuEnabled()
{
  return MenuManager_ptQTask && ((struct MenuManager_s *)MenuManager_ptQTask)->eStatus != 10;
}

// source: j/0/menusystem/menumanager.c:2473  [size]
int __cdecl MenuManager_RunLevelExpressionInt(
        struct LevelExpression_s *ptLevelExpression,
        struct QTask_s *ptQTask)
{
  struct QExpression_s *ptExpression; // ecx
  int result; // eax

  ptExpression = ptLevelExpression->ptExpression;
  result = 0;
  if ( ptExpression )
    return Expression_EvalInt(ptExpression);
  return result;
}

// source: j/0/menusystem/menumanager.c:2496  [anchor-hash]
struct QTask_s *__cdecl MenuManager_FormatActiveScreen(struct QTask_s *ptQTask)
{
  struct QTask_s *result; // eax

  result = ((struct MenuManager_s *)ptQTask)->ptActiveMenuScreen;
  if ( result )
    return (struct QTask_s *)((int (__cdecl *)(struct QTask_s *))QTask_aatQTaskFinalEvent[MenuWindow_eFormatEvent][result->eQTaskType].pfHandler)(result);
  return result;
}

// source: j/0/menusystem/menumanager.c:2515  [size]
struct QTask_s *__cdecl MenuManager_GetCaptureKeyboardQTask(struct QTask_s *ptQTask)
{
  struct QReference_s *ptParent = ((struct MenuManager_s *)ptQTask)->ptCaptureKeyboardQTaskRef;

  if ( ptParent )
    return (struct QTask_s *)ptParent->pxObject;
  else
    return nullptr;
}

// source: j/0/menusystem/menumanager.c:2533  [size]
void __cdecl MenuManager_SetCaptureKeyboardQTask(
        struct QTask_s *ptQTask,
        struct QTask_s *ptCaptureQTask)
{
  struct MenuManager_s *ptMenu = (struct MenuManager_s *)ptQTask;
  struct QReference_s *ptParent = ptMenu->ptCaptureKeyboardQTaskRef;

  if ( ptParent )
  {
    QReference_Delete(ptParent, &QTask_tQTaskRefPool);
    ptMenu->ptCaptureKeyboardQTaskRef = nullptr;
  }
  if ( ptCaptureQTask )
    ptMenu->ptCaptureKeyboardQTaskRef = QTask_NewQTaskRef(ptCaptureQTask);
}

// source: j/0/menusystem/menumanager.c:2555  [size]
struct QTask_s *__cdecl MenuManager_ResetDemoModeTimer(struct QTask_s *ptQTask)
{
  ((struct MenuManager_s *)ptQTask)->isResetDemoModeTimer = 1;
  return ptQTask;
}

// source: j/0/menusystem/menumanager.c:2571  [size]
void __cdecl MenuManager_EnableNavigation(enum bool isEnable)
{
  ((struct MenuManager_s *)MenuManager_ptQTask)->isEnableNavigation = isEnable;
}

// source: j/0/menusystem/menumanager.c:2587  [size]
unsigned __int16 __cdecl MenuManager_GetQTaskType()
{
  return MenuManager_eQTaskType;
}

// source: j/0/menusystem/menumanager.c:2600  [size]
struct QTask_s *__cdecl MenuManager_GetQTask()
{
  return MenuManager_ptQTask;
}

// source: j/0/menusystem/menumanager.c:2613  [anchor-callee]
struct QTask_s *__cdecl MenuManager_New(
        struct QTask_s *ptParent,
        char *zMenuTaskPath,
        enum bool isSetScreenResolution,
        enum bool isRunning,
        enum bool isDemoMode)
{
  #pragma pack(push, 1)
  union
  {
    struct { struct UpdateInternalDataContext_s tUpdateInternalDataContext; };
    struct { char igi2_o1[4]; struct DisplayMode_s tDisplayMode; };
    char igi2_extent[300];
  } igi2_frame; // the original stack frame: every local at its own offset
  #pragma pack(pop)
  int v5; // edx
  char *v6; // ecx
  char *v7; // ecx
  struct Script_s *v8; // esi
  struct QTask_s *FirstChildOfType; // edi

  if ( isSetScreenResolution )
  {
    v5 = 2752 * Config_tConfig.iActiveProfile + 7392072;
    memset(&igi2_frame.tDisplayMode, 0, sizeof(igi2_frame.tDisplayMode));
    v6 = (char *)(2752 * Config_tConfig.iActiveProfile + 7392400);
    igi2_frame.tDisplayMode.nWidth = 640;
    igi2_frame.tDisplayMode.nHeight = 480;
    igi2_frame.tDisplayMode.nBitsPerPixel = 16;
    igi2_frame.tDisplayMode.nBackBuffers = 1;
    igi2_frame.tDisplayMode.eRenderMode = Direct3D_eRenderMode;
    igi2_frame.tDisplayMode.isZBuffer = 1;
    igi2_frame.tDisplayMode.isCleared = 1;
    if ( 2752 * Config_tConfig.iActiveProfile == -7392400 )
      v6 = (char *)&g_zInitialValue;
    strcpy(igi2_frame.tDisplayMode.zDeviceDescription, v6);
    v7 = (char *)(v5 + 72);
    if ( v5 == -72 )
      v7 = (char *)&g_zInitialValue;
    strcpy(igi2_frame.tDisplayMode.zDeviceIdentifier, v7);
    if ( !Screen_isDisplayModeRequested )
    {
      qmemcpy(&Screen_tRequestedDisplayMode, &igi2_frame.tDisplayMode, sizeof(Screen_tRequestedDisplayMode));
      Screen_isFullscreen = 0;
      Screen_isDisplayModeRequested = 1;
    }
    Display_SetMode(&igi2_frame.tDisplayMode);
    Config_SetGameToCurrentPerformanceLevel();
  }
  v8 = Script_New(zMenuTaskPath);
  if ( !v8 )
  {
    LDebug_Error("Failed to load menumanager: '%s'", zMenuTaskPath);
    abort();
  }
  Level_zScriptfile = zMenuTaskPath;
  Level_isLegalTask = 1;
  Level_nLinenumber = 0;
  Level_isFirstChild = 0;
  Level_ptRootQTask = nullptr;
  Script_SetSymbolContext("Task_New", ptParent);
  Script_Execute(v8);
  Script_Delete(v8);
  FirstChildOfType = QTask_GetFirstChildOfType(ptParent, MenuManager_eQTaskType);
  {
    struct MenuManager_s *ptMenu = (struct MenuManager_s *)FirstChildOfType;
    strcpy(ptMenu->zMenuTaskPath, zMenuTaskPath);
    igi2_frame.tUpdateInternalDataContext.isFirstFrame = true;
    QTask_TriggerQTaskEventRecursively(ptParent, ParameterList_eUpdateInternalDataQTaskEvent, &igi2_frame.tUpdateInternalDataContext);
    igi2_frame.tUpdateInternalDataContext.isFirstFrame = false;
    QTask_TriggerQTaskEventRecursivelyNoContext(FirstChildOfType, Level_eUpdateInternalDataAfterLoadEvent);
    ptMenu->eStatus = isRunning != false ? 0 : 10;
    if ( isSetScreenResolution )
    {
      ptMenu->nOldFlowFrequency = Flow_ptFlow->nFrequency;
      Flow_SetFrequency(60);
      ptMenu->isPlayMusic = 1;
    }
    else
    {
      ptMenu->nOldFlowFrequency = -1;
      ptMenu->isPlayMusic = 0;
    }
    ptMenu->isDemoMode = isDemoMode;
    ptMenu->tSoundSysRequest.nSoundID = 0;
  }
  return FirstChildOfType;
}

// source: j/0/menusystem/menumanager.c:2726  [size]
enum bool __cdecl MenuManager_IsCursorMoved(struct QTask_s *ptQTask)
{
  return (enum bool)((struct Cursor_t *)((struct MenuManager_s *)ptQTask)->ptCursor)->isMoved;
}

// source: j/0/menusystem/menumanager.c:2744  [size]
struct QTask_s *__cdecl MenuManager_ResetCursorMoved(struct QTask_s *ptQTask)
{
  ((struct Cursor_t *)((struct MenuManager_s *)ptQTask)->ptCursor)->isMoved = 0;
  return ptQTask;
}

// source: j/0/menusystem/menumanager.c:2762  [size]
enum MenuManagerStatus_e __cdecl MenuManager_GetStatus()
{
  return ((struct MenuManager_s *)MenuManager_ptQTask)->eStatus;
}

// source: j/0/menusystem/menumanager.c:2779  [size]
enum bool __cdecl MenuManager_IsNavigationEnabled()
{
  return ((struct MenuManager_s *)MenuManager_ptQTask)->isEnableNavigation;
}

// source: j/0/menusystem/menumanager.c:2797  [size]
int __cdecl MenuManager_GetActiveGameLanguage(struct QTask_s *ptQTask)
{
  return ((struct MenuManager_s *)ptQTask)->eGameLanguage;
}

// source: j/0/menusystem/menumanager.c:2815  [size]
struct QTask_s *__cdecl MenuManager_GetCaptureMouseWheelQTask(struct QTask_s *ptQTask)
{
  struct QReference_s *ptRef = ((struct MenuManager_s *)ptQTask)->ptCaptureMouseWheelQTaskRef;

  if ( ptRef )
    return (struct QTask_s *)ptRef->pxObject;
  else
    return nullptr;
}

// source: j/0/menusystem/menumanager.c:2833  [size]
void __cdecl MenuManager_SetCaptureMouseWheelQTask(
        struct QTask_s *ptQTask,
        struct QTask_s *ptCaptureQTask)
{
  struct MenuManager_s *ptMenu = (struct MenuManager_s *)ptQTask;
  struct QReference_s *v2 = ptMenu->ptCaptureMouseWheelQTaskRef;

  if ( v2 )
  {
    QReference_Delete(v2, &QTask_tQTaskRefPool);
    ptMenu->ptCaptureMouseWheelQTaskRef = nullptr;
  }
  if ( ptCaptureQTask )
    ptMenu->ptCaptureMouseWheelQTaskRef = QTask_NewQTaskRef(ptCaptureQTask);
}

// source: j/0/menusystem/menumanager.c:2855  [anchor-hash]
struct QTask_s *__cdecl MenuManager_GotoNextTAB(struct QTask_s *ptQTask)
{
  struct MenuManager_s *ptMenu = (struct MenuManager_s *)ptQTask;
  struct MenuWindow_t *ptTail;
  struct QTask_s *ptRet = ptQTask;

  if ( ptMenu->nNumTABItems )
  {
    ptTail = ptMenu->ptActiveKeyboardItem;
    if ( ptTail )
    {
      ptTail->isSelectedByKeyboard = 0;
      ptMenu->ptActiveKeyboardItem = nullptr;
      ptMenu->iActiveTABItem = 0;
      ptRet = (struct QTask_s *)ptMenu->aptSelectableTABItems[0];
      ptMenu->aptSelectableTABItems[0]->isSelectedByTAB = 1;
    }
    else
    {
      ptMenu->aptSelectableTABItems[ptMenu->iActiveTABItem]->isSelectedByTAB = 0;
      ++ptMenu->iActiveTABItem;
      if ( ptMenu->iActiveTABItem >= ptMenu->nNumTABItems )
      {
        ptTail = ptMenu->ptActiveKeyboardItem;
        if ( ptTail )
          ptTail->isSelectedByKeyboard = 0;
        ptMenu->ptActiveKeyboardItem = ptMenu->aptSelectableItems[ptMenu->iActiveKeyboardItem];
        if ( ptMenu->ptActiveKeyboardItem )
          ptMenu->ptActiveKeyboardItem->isSelectedByKeyboard = 1;
        ptMenu->iActiveTABItem = 0;
      }
      else
      {
        ptRet = (struct QTask_s *)ptMenu->aptSelectableTABItems[ptMenu->iActiveTABItem];
        ptMenu->aptSelectableTABItems[ptMenu->iActiveTABItem]->isSelectedByTAB = 1;
      }
    }
  }
  return ptRet;
}

// source: j/0/menusystem/menumanager.c:2896  [anchor-hash]
struct QTask_s *__cdecl MenuManager_ExitTAB(struct QTask_s *ptQTask)
{
  struct MenuManager_s *ptMenu = (struct MenuManager_s *)ptQTask;
  struct MenuWindow_t *ptTail;

  if ( ptMenu->nNumTABItems )
  {
    ptMenu->aptSelectableTABItems[ptMenu->iActiveTABItem]->isSelectedByTAB = 0;
    ptTail = ptMenu->ptActiveKeyboardItem;
    if ( ptTail )
      ptTail->isSelectedByKeyboard = 0;
    ptMenu->ptActiveKeyboardItem = ptMenu->aptSelectableItems[ptMenu->iActiveKeyboardItem];
    if ( ptMenu->ptActiveKeyboardItem )
      ptMenu->ptActiveKeyboardItem->isSelectedByKeyboard = 1;
    ptMenu->iActiveTABItem = 0;
  }
  return ptQTask;
}

// source: j/0/menusystem/menumanager.c:2919  [anchor-mhash]
void __cdecl MenuManager_Hide(enum bool isHide)
{
  struct MenuManager_s *v1 = (struct MenuManager_s *)MenuManager_ptQTask;

  if ( v1 )
  {
    if ( isHide )
    {
      if ( v1->eStatus != 20 )
      {
        v1->eHideTempStatus = v1->eStatus;
        v1->eStatus = 20;
      }
    }
    else if ( v1->eStatus == 20 )
    {
      v1->eStatus = v1->eHideTempStatus;
    }
  }
}

// source: j/0/menusystem/menumanager.c:2952  [size]
void __cdecl MenuManager_DisableFading(enum bool isDisable)
{
  if ( MenuManager_ptQTask )
    ((struct MenuManager_s *)MenuManager_ptQTask)->isDisableFading = isDisable;
}

// source: j/0/menusystem/menumanager.c:2971  [anchor-caller]
void __cdecl MenuManager_Open()
{
  unsigned __int16 BaseQTaskType; // ax
  unsigned __int16 v1; // si
  struct ParameterList_s *v2; // eax
  int v3; // edx

  File_RegisterAlias("MENUSYS:", "LOCAL:menusystem/");
  BaseQTaskType = QTask_GetBaseQTaskType();
  v1 = QTask_NewQTaskType("MenuManager", sizeof(struct MenuManager_s), BaseQTaskType, 0, 0);
  MenuManager_eQTaskType = v1;
  QTask_LinkQTaskEventHandlerFn(
    v1,
    Level_eAllowSaveQTaskEvent,
    (void (__cdecl *)(struct QTask_s *, void *))Level_SaveQTaskSaveHandler);
  QTask_LinkQTaskEventHandlerFn(v1, 0, MenuManager_CreateHandler);
  QTask_LinkQTaskEventHandlerNoContextFn(v1, 2, MenuManager_DeleteHandler);
  QTask_LinkQTaskEventHandlerFn(
    v1,
    ParameterList_eGetParameterListQTaskEvent,
    (void (__cdecl *)(struct QTask_s *, void *))MenuManager_GetParameterListHandler);
  QTask_LinkQTaskEventHandlerFn(v1, ParameterList_eUpdateInternalDataQTaskEvent, MenuManager_UpdateInternalDataHandler);
  QTask_LinkQTaskEventHandlerNoContextFn(v1, 1, MenuManager_RunHandler);
  QTask_LinkQTaskEventHandlerNoContextFn(v1, Screen_eDrawQTaskEvent, MenuManager_DrawHandler);
  QTask_LinkQTaskEventHandlerNoContextFn(
    v1,
    Level_eUpdateInternalDataAfterLoadEvent,
    MenuManager_UpdateInternalDataAfterLoadHandler);
  QTask_LinkQTaskEventHandlerNoContextFn(
    v1,
    Level_eRegisterLevelScriptSymbolsEvent,
    (void (__cdecl *)(struct QTask_s *))MenuManager_RegisterScriptSymbolsHandler);
  QTask_LinkQTaskEventHandlerNoContextFn(
    v1,
    Level_eRemoveLevelScriptSymbolsEvent,
    (void (__cdecl *)(struct QTask_s *))MenuManager_RemoveScriptSymbolsHandler);
  v2 = ParameterList_New(7);
  v3 = Level_eParameterTypePushButton;
  v2->ptParameterListItem = (struct ParameterListItem_s *)&v2[1];
  v2->nParameters = 0;
  v2->nMaxParameters = 7;
  MenuManager_ptParameterList = v2;
  ParameterList_AddParameter(v2, (unsigned int)offsetof(struct MenuManager_s, isSave), v3, "Save", 6u, nullptr);
  ParameterList_AddParameter(
    MenuManager_ptParameterList,
    (unsigned int)offsetof(struct MenuManager_s, zDefaultMenuExpression),
    Level_eParameterTypeVarString,
    "Default menuscreen expression",
    7u,
    nullptr);
  ParameterList_AddParameter(
    MenuManager_ptParameterList,
    (unsigned int)offsetof(struct MenuManager_s, nActiveMenuScreenID),
    Level_eParameterTypeInt32,
    "Current menuscreen",
    7u,
    nullptr);
  ParameterList_AddParameter(
    MenuManager_ptParameterList,
    (unsigned int)offsetof(struct MenuManager_s, zMenuResourcePath),
    Level_eParameterTypeString256,
    "Resource path",
    7u,
    nullptr);
  ParameterList_AddParameter(
    MenuManager_ptParameterList,
    (unsigned int)offsetof(struct MenuManager_s, zMenuTaskPath),
    Level_eParameterTypeString256,
    "Task path",
    6u,
    nullptr);
  ParameterList_AddParameter(
    MenuManager_ptParameterList,
    (unsigned int)offsetof(struct MenuManager_s, isOwnDisplay),
    Level_eParameterTypebool8,
    "isOwnDisplay",
    7u,
    nullptr);
  ParameterList_AddParameter(
    MenuManager_ptParameterList,
    (unsigned int)offsetof(struct MenuManager_s, zEnableDemoExpression),
    Level_eParameterTypeVarString,
    "Enable demo expression",
    7u,
    nullptr);
  Level_AllocQTaskRangeForQTaskType(MenuManager_eQTaskType, 900, 1000);
  Symbol_Register(
    "MenuManager_GetActiveMenuScreen",
    MenuManager_GetActiveMenuScreen,
    nullptr,
    0,
    QSCRIPT_SYMBOLCLASS_FUNCTION,
    QSCRIPT_SYMBOLTYPE_VOID,
    QSCRIPT_SYMBOLLIFESPAN_INFINITE);
}

// source: j/0/menusystem/menumanager.c:3019  [anchor-hash]
void __cdecl MenuManager_Close()
{
  int v0; // esi

  Symbol_Remove("MenuManager_GetActiveMenuScreen");
  if ( MenuManager_ptParameterList )
  {
    Mem_DeAllocFn(MenuManager_ptParameterList);
    MenuManager_ptParameterList = nullptr;
  }
  QTask_DeleteQTaskType(MenuManager_eQTaskType);
  MenuManager_eQTaskType = 512;
}
