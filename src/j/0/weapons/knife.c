/* j/0/weapons/knife.c -- decompiled from the retail exe; do not edit (see overrides/). */
#include "igi2.h"

// source: j/0/weapons/knife.c:78  [anchor-strings]
int __cdecl Knife_Stab(
        struct WeaponFireContext_s *ptWeaponFireContext,
        struct Knife_s *ptKnife,
        float vGamma)
{
  #pragma pack(push, 1)
  union
  {
    struct { _BYTE tTrace[32]; };
    struct { char igi2_o1[32]; struct real32x3_t tDirection; };
    struct { char igi2_o2[44]; struct WeaponCollisionEvaluateContext_t tWeaponCollisionEvaluateContext; };
    struct { char igi2_o3[64]; char azSound[2][32]; };
    struct { char igi2_o4[128]; struct real32x9_t tPos1; };
    struct { char igi2_o5[168]; struct real64x3_t tPos0; };
    struct { char igi2_o6[192]; struct QIntersection_s tIntersection; };
    char igi2_extent[316];
  } igi2_frame; // the original stack frame: every local at its own offset
  #pragma pack(pop)
  float vY; // edx
  struct QTask_s *ptWeaponQTask; // eax
  bool v6; // zf
  struct WeaponType_s *ptWeaponType; // ebx
  struct QObj_s *ptHitObj; // edx
  struct QTask_s *v9; // eax
  char *v10; // eax
  void (__cdecl *pfHandler)(struct QObj_s *, struct WeaponHitContext_t *); // eax

  memset(&igi2_frame.tWeaponCollisionEvaluateContext, 0, sizeof(igi2_frame.tWeaponCollisionEvaluateContext));
  Real32x9_RotateGamma(&igi2_frame.tPos1, &ptWeaponFireContext->tIn.tOrientation, vGamma);
  *(double *)&igi2_frame.tTrace[8] = igi2_frame.tPos1.tY.vY;
  vY = igi2_frame.tPos1.tX.vY;
  igi2_frame.tDirection.vZ = igi2_frame.tPos1.tZ.vY;
  qmemcpy(&igi2_frame.tPos0, &ptWeaponFireContext->tIn.tPosition, sizeof(igi2_frame.tPos0));
  *(double *)&igi2_frame.tTrace[16] = igi2_frame.tPos1.tZ.vY * 12288.0;
  *(double *)&igi2_frame.tPos1.tX.vX = igi2_frame.tPos0.vX + igi2_frame.tPos1.tX.vY * 12288.0;
  igi2_frame.tDirection.vY = igi2_frame.tPos1.tY.vY;
  *(double *)&igi2_frame.tPos1.tX.vZ = igi2_frame.tPos0.vY + igi2_frame.tPos1.tY.vY * 12288.0;
  igi2_frame.tDirection.vX = vY;
  igi2_frame.tWeaponCollisionEvaluateContext.ptIgnore1QTask = ptWeaponFireContext->tIn.ptIgnoreQTask;
  *(double *)&igi2_frame.tPos1.tY.vY = igi2_frame.tPos0.vZ + *(double *)&igi2_frame.tTrace[16];
  igi2_frame.tWeaponCollisionEvaluateContext.tCollisionEvaluateContext.ptQTask = nullptr;
  igi2_frame.tWeaponCollisionEvaluateContext.vHitProbability = 1.0;
  World_TraceLines(
    Game_ptGame->ptWorld,
    &igi2_frame.tIntersection,
    &igi2_frame.tPos0,
    (struct real64x3_t *)&igi2_frame.tPos1,
    1,
    GameFunctions_eWeaponCollisionEvaluateQTaskEvent,
    &igi2_frame.tWeaponCollisionEvaluateContext.tCollisionEvaluateContext,
    0xFFFFFFFF);
  if ( !igi2_frame.tIntersection.isHit )
    return 0;
  struct WeaponHitContext_t tWeaponHitContext;
  memset(&tWeaponHitContext, 0, sizeof(tWeaponHitContext));
  ptWeaponQTask = ptWeaponFireContext->tIn.ptWeaponQTask;
  ptWeaponType = ptWeaponFireContext->tIn.ptWeaponType;
  tWeaponHitContext.ptIntersection = &igi2_frame.tIntersection;
  tWeaponHitContext.vDamage = ptKnife->vDamageFactor;
  tWeaponHitContext.tDirection = igi2_frame.tDirection;
  tWeaponHitContext.ptWeaponOwnerQTask = ptWeaponQTask ? ptWeaponQTask->ptParent : nullptr;
  tWeaponHitContext.ptWeaponType = ptWeaponType;
  tWeaponHitContext.ptAmmoType = nullptr;
  ptHitObj = igi2_frame.tIntersection.ptHitObj;
  if ( !igi2_frame.tIntersection.ptHitObj )
    return 0;
  if ( QTask_IsQTaskTypeDerived(igi2_frame.tIntersection.ptHitObj->tQTask.eQTaskType, Human_eQTaskType) )
  {
    if ( ptWeaponType->eWeaponType == WEAPONTYPE_KNIFE )
    {
      v9 = SoundSys_NewSoundFn(Level_ptDynamicQTask, "stab_01");
    }
    else
    {
      strcpy(igi2_frame.azSound[0], "punched_01");
      *(_QWORD *)&igi2_frame.azSound[0][11] = 0;
      *(_QWORD *)&igi2_frame.azSound[1][11] = 0;
      *(_QWORD *)&igi2_frame.azSound[0][19] = 0;
      strcpy(igi2_frame.azSound[1], "punched_02");
      *(_QWORD *)&igi2_frame.azSound[1][19] = 0;
      *(_DWORD *)&igi2_frame.azSound[0][27] = 0;
      igi2_frame.azSound[0][31] = 0;
      *(_DWORD *)&igi2_frame.azSound[1][27] = 0;
      igi2_frame.azSound[1][31] = 0;
      v10 = igi2_frame.azSound[Random_GetRandomNumberBelowLimit(&Game_ptGame->tRunRandomState, 2)];
      v9 = SoundSys_NewSoundFn(Level_ptDynamicQTask, v10);
    }
    goto LABEL_12;
  }
  if ( igi2_frame.tIntersection.ptEnterMaterial )
  {
    v9 = SoundSys_NewSoundFn(Level_ptDynamicQTask, (char *)&igi2_frame.tIntersection.ptEnterMaterial[32].vHardness + 1);
LABEL_12:
    if ( v9 )
      ((void (__cdecl *)(struct QTask_s *, struct real64x3_t *))QTask_aatQTaskFinalEvent[SoundSys_eSetPositionQTaskEvent][v9->eQTaskType].pfHandler)(
        v9,
        &igi2_frame.tIntersection.tPos);
    ptHitObj = igi2_frame.tIntersection.ptHitObj;
  }
  pfHandler = (void (__cdecl *)(struct QObj_s *, struct WeaponHitContext_t *))QTask_aatQTaskFinalEvent[GameFunctions_eWeaponHitQTaskEvent][ptHitObj->tQTask.eQTaskType].pfHandler;
  if ( pfHandler )
    pfHandler(ptHitObj, &tWeaponHitContext);
  return 1;
}

// source: j/0/weapons/knife.c:198  [anchor-strings]
void __cdecl Knife_CreateHandler(struct QTask_s *ptQTask, void *pxContext)
{
  struct Knife_s *ptKnife = (struct Knife_s *)ptQTask;
  int i;

  ptKnife->nTraceLines = 3;
  ptKnife->vTraceFOV = 30.0f;
  ptKnife->vDamageFactor = 0.3f;
  ptKnife->vDelay = 0.5f;
  for ( i = 0; i < 3; ++i )
  {
    const char *fmt = i ? "fire_knife%d_1st" : "fire_knife_1st";
    sprintf(ptKnife->az1stFire[i], fmt, i);
  }
  ptKnife->n1stFireAnims = i;
  ptKnife->z3rdFire[0] = 0;
  ptKnife->zFireSound[0] = 0;
}

// source: j/0/weapons/knife.c:227  [anchor-mhash]
void __cdecl Knife_UpdateInternalDataHandler(struct QTask_s *ptQTask, void *pxContext)
{
  struct Knife_s *ptKnife = (struct Knife_s *)ptQTask;
  int v2 = 0;

  while ( v2 < 3 && ptKnife->az1stFire[v2][0] )
    ++v2;
  ptKnife->n1stFireAnims = v2;
}

// source: j/0/weapons/knife.c:253  [size]
void __cdecl Knife_GetParameterListHandler(struct QTask_s *ptQTask, void *pxContext)
{
  *(struct ParameterList_s **)pxContext = Knife_ptParameterList;
}

// source: j/0/weapons/knife.c:271  [size]
void __cdecl Knife_CreateWeaponTypeParametersHandler(struct QTask_s *ptQTask, void *pxContext)
{
  struct WeaponTypeCreateParameterContext_s *ctx = (struct WeaponTypeCreateParameterContext_s *)pxContext;
  ctx->ptParametersQTask = QTask_NewFn(ctx->ptParent, Knife_eQTaskType, nullptr);
}

// source: j/0/weapons/knife.c:290  [anchor-mhash]
void __cdecl Knife_GetAnimHandler(struct QTask_s *ptQTask, void *pxContext)
{
  struct WeaponTypeGetAnimContext_s *ctx = (struct WeaponTypeGetAnimContext_s *)pxContext;
  struct Knife_s *ptKnife = (struct Knife_s *)ctx->tIn.pxFireTypeParameters;

  if ( ctx->tIn.eAnimType == 4 )
  {
    if ( dword_752A68 < 0 || dword_752A68 >= ptKnife->n1stFireAnims )
      dword_752A68 = 0;
    ctx->tOut.ptAnim = Hierarchy_GetAnim(ctx->tIn.ptHierarchy, ptKnife->az1stFire[dword_752A68]);
    ++dword_752A68;
  }
  else if ( ctx->tIn.eAnimType == 17 )
  {
    ctx->tOut.ptAnim = Hierarchy_GetAnim(ctx->tIn.ptHierarchy, ptKnife->z3rdFire);
  }
}

// source: j/0/weapons/knife.c:334  [size]
void __cdecl Knife_GetAmmoInfoHandler(struct QTask_s *ptQTask, void *pxContext)
{
  struct WeaponTypeFireTypeAmmoItem_s *item = (struct WeaponTypeFireTypeAmmoItem_s *)pxContext;
  item->tOut.nRoundsToFire = 0;
  item->tOut.nBulletsPerRound = 0;
  item->tOut.nRoundsPerClip = 1;
  item->tOut.ptAmmoType = nullptr;
}

// source: j/0/weapons/knife.c:355  [anchor-caller]
void __cdecl Knife_WeaponFireHandler(struct QTask_s *ptQTask, void *pxContext)
{
  struct Knife_s *v3; // esi
  int nTraceLines; // eax
  int v5; // ebx
  double v6; // st7
  char *zFireSound; // eax
  struct QTask_s *v8; // esi
  float vDelta; // [esp+10h] [ebp-Ch]
  float pxContexta = *(float *)&pxContext; // [esp+24h] [ebp+8h] ARGSLOT

  v3 = *((struct Knife_s **)pxContext + 25);
  nTraceLines = v3->nTraceLines;
  v5 = 0;
  vDelta = v3->vTraceFOV / (double)nTraceLines * 0.01745329238474369;
  pxContexta = v3->vTraceFOV * -0.5 * 0.01745329238474369;
  if ( nTraceLines > 0 )
  {
    do
    {
      if ( Knife_Stab((struct WeaponFireContext_s *)pxContext, v3, pxContexta) )
        break;
      ++v5;
      pxContexta = pxContexta + vDelta;
    }
    while ( v5 < v3->nTraceLines );
  }
  *((_DWORD *)pxContext + 28) = 0;
  v6 = v3->vDelay * 30.0;
  *((_DWORD *)pxContext + 32) = 1008981770;
  *((_DWORD *)pxContext + 33) = 1008981770;
  zFireSound = v3->zFireSound;
  v8 = *(struct QTask_s **)pxContext;
  *((_DWORD *)pxContext + 29) = (__int64)v6;
  *((_DWORD *)pxContext + 30) = 1036831949;
  Weapon_PlaySound(v8, 0, zFireSound, false);
}

// source: j/0/weapons/knife.c:406  [size]
unsigned __int16 __cdecl Knife_GetQTaskType()
{
  return Knife_eQTaskType;
}

// source: j/0/weapons/knife.c:419  [anchor-hash]
void __cdecl Knife_Open()
{
  unsigned __int16 v0; // si
  struct ParameterList_s *v1; // eax
  int v2; // [esp-1Ch] [ebp-28h]

  v0 = QTask_NewQTaskType("Knife", sizeof(struct Knife_s), FireType_eQTaskType, 0, 0);
  Knife_eQTaskType = v0;
  QTask_LinkQTaskEventHandlerFn(
    v0,
    Level_eAllowSaveQTaskEvent,
    (void (__cdecl *)(struct QTask_s *, void *))Level_SaveQTaskSaveHandler);
  QTask_LinkQTaskEventHandlerFn(v0, 0, Knife_CreateHandler);
  QTask_LinkQTaskEventHandlerFn(
    v0,
    ParameterList_eGetParameterListQTaskEvent,
    (void (__cdecl *)(struct QTask_s *, void *))Knife_GetParameterListHandler);
  QTask_LinkQTaskEventHandlerFn(v0, ParameterList_eUpdateInternalDataQTaskEvent, Knife_UpdateInternalDataHandler);
  QTask_LinkQTaskEventHandlerFn(v0, WeaponType_eCreateParametersQTaskEvent, Knife_CreateWeaponTypeParametersHandler);
  QTask_LinkQTaskEventHandlerFn(v0, WeaponType_eGetAnimQTaskEvent, Knife_GetAnimHandler);
  QTask_LinkQTaskEventHandlerFn(
    v0,
    WeaponType_eGetAmmoInfoQTaskEvent,
    (void (__cdecl *)(struct QTask_s *, void *))Knife_GetAmmoInfoHandler);
  QTask_LinkQTaskEventHandlerFn(v0, Weapon_eFireQTaskEvent, Knife_WeaponFireHandler);
  v1 = ParameterList_New(9);
  v2 = Level_eParameterTypeInt32;
  v1->nParameters = 0;
  v1->nMaxParameters = 9;
  v1->ptParameterListItem = (struct ParameterListItem_s *)&v1[1];
  Knife_ptParameterList = v1;
  ParameterList_AddParameterMinMax(v1, (unsigned int)offsetof(struct Knife_s, nTraceLines), v2, "Traces", 7u, 1.0, 10.0);
  ParameterList_AddParameterMinMax(
    Knife_ptParameterList,
    (unsigned int)offsetof(struct Knife_s, vTraceFOV),
    Level_eParameterTypeDegrees,
    "Trace FOV",
    7u,
    0.0,
    180.0);
  ParameterList_AddParameter(Knife_ptParameterList, (unsigned int)offsetof(struct Knife_s, vDelay), Level_eParameterTypeReal32, "Delay (seconds)", 7u, nullptr);
  ParameterList_AddParameterMinMax(
    Knife_ptParameterList,
    (unsigned int)offsetof(struct Knife_s, vDamageFactor),
    Level_eParameterTypeDegrees,
    (char *)&stru_691BB8.tQTaskRefList,
    7u,
    0.0,
    10.0);
  ParameterList_AddParameterArray(
    Knife_ptParameterList,
    (unsigned int)offsetof(struct Knife_s, az1stFire),
    Level_eParameterTypeString32,
    "1st Fire Anim",
    7u,
    nullptr,
    0x20u,
    3u);
  ParameterList_AddParameter(Knife_ptParameterList, (unsigned int)offsetof(struct Knife_s, z3rdFire), Level_eParameterTypeString32, "3rd Fire Anim", 7u, nullptr);
  ParameterList_AddParameter(Knife_ptParameterList, (unsigned int)offsetof(struct Knife_s, zFireSound), Level_eParameterTypeString32, "Fire Sound", 7u, nullptr);
  Symbol_Register(
    "TASKTYPE_KNIFE",
    (struct Result_s *(__cdecl *)(struct Result_s *__struct_ptr, void *, struct ArgList_s *))Script_ConstInt,
    (void *)Knife_eQTaskType,
    4,
    QSCRIPT_SYMBOLCLASS_CONSTANT,
    QSCRIPT_SYMBOLTYPE_INT,
    QSCRIPT_SYMBOLLIFESPAN_INFINITE);
}

// source: j/0/weapons/knife.c:508  [size]
void __cdecl Knife_Close()
{
  int v0; // esi

  if ( Knife_ptParameterList )
  {
    v0 = *(_DWORD *)((unsigned int)&Knife_ptParameterList[-1].ptParameterListItem & 0xFFFFFFFC);
    --Mem_nCurrentAllocations;
    Node_Remove((_DWORD **)v0);
    memset(*(void **)(v0 + 8), 0xCDu, *(_DWORD *)(v0 + 16));
    free((void *)v0);
  }
  QTask_DeleteQTaskType(Knife_eQTaskType);
}
