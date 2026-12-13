/* j/0/weapons/pullpin.c -- decompiled from the retail exe; do not edit (see overrides/). */
#include "igi2.h"

struct PullPin_s {
  struct FireType_s tFireType;
  char z1stFireAnim[32];
  char z3rdFireAnim[32];
  float vExplodeTime;
};

// source: j/0/weapons/pullpin.c:58  [size]
void __cdecl PullPin_CreateHandler(struct QTask_s *ptQTask, void *pxContext)
{
  struct PullPin_s *p = (struct PullPin_s *)ptQTask;
  p->z1stFireAnim[0] = 0;
  p->z3rdFireAnim[0] = 0;
  p->vExplodeTime = 4.0f;
}

// source: j/0/weapons/pullpin.c:76  [size]
void __cdecl PullPin_DeleteHandler(struct QTask_s *ptQTask)
{
  ;
}

// source: j/0/weapons/pullpin.c:91  [size]
void __cdecl PullPin_RunHandler(struct QTask_s *ptQTask)
{
  ;
}

// source: j/0/weapons/pullpin.c:106  [size]
void __cdecl PullPin_UpdateInternalDataHandler(struct QTask_s *ptQTask, void *pxContext)
{
  ;
}

// source: j/0/weapons/pullpin.c:124  [size]
void __cdecl PullPin_GetParameterListHandler(struct QTask_s *ptQTask, void *pxContext)
{
  *(struct ParameterList_s **)pxContext = PullPin_ptParameterList;
}

// source: j/0/weapons/pullpin.c:140  [size]
void __cdecl PullPin_CreateWeaponTypeParametersHandler(struct QTask_s *ptQTask, void *pxContext)
{
  ((struct QTask_s **)pxContext)[2] = QTask_NewFn(((struct QTask_s **)pxContext)[1], PullPin_eQTaskType, nullptr);
}

// source: j/0/weapons/pullpin.c:159  [size]
void __cdecl PullPin_GetAnimHandler(struct QTask_s *ptQTask, void *pxContext)
{
  struct WeaponTypeGetAnimContext_s *ctx = (struct WeaponTypeGetAnimContext_s *)pxContext;
  struct PullPin_s *p = (struct PullPin_s *)ctx->tIn.pxFireTypeParameters;

  if ( ctx->tIn.eAnimType == 4 )
    ctx->tOut.ptAnim = Hierarchy_GetAnim(ctx->tIn.ptHierarchy, p->z1stFireAnim);
  else if ( ctx->tIn.eAnimType == 17 )
    ctx->tOut.ptAnim = Hierarchy_GetAnim(ctx->tIn.ptHierarchy, p->z3rdFireAnim);
}

// source: j/0/weapons/pullpin.c:195  [size]
void __cdecl PullPin_GetAmmoInfoHandler(struct QTask_s *ptQTask, void *pxContext)
{
  struct WeaponTypeFireTypeAmmoItem_s *item = (struct WeaponTypeFireTypeAmmoItem_s *)pxContext;
  item->tOut.nRoundsToFire = 0;
  item->tOut.nBulletsPerRound = 0;
  item->tOut.nRoundsPerClip = 1;
  item->tOut.ptAmmoType = nullptr;
}

// source: j/0/weapons/pullpin.c:216  [anchor-mhash]
void __cdecl PullPin_WeaponFireHandler(struct QTask_s *ptQTask, void *pxContext)
{
  int v2; // ecx
  int v3; // edx

  v2 = *(_DWORD *)pxContext;
  v3 = *((_DWORD *)pxContext + 25);
  *(_DWORD *)(v2 + 656) = 1;
  *(_DWORD *)(v2 + 660) = (__int64)(*(float *)(v3 + 104) * 30.0);
  *((_DWORD *)pxContext + 28) = 0;
  *((_DWORD *)pxContext + 29) = 0;
  *((_DWORD *)pxContext + 32) = 1008981770;
  *((_DWORD *)pxContext + 33) = 1008981770;
  *((_DWORD *)pxContext + 30) = 1036831949;
}

// source: j/0/weapons/pullpin.c:254  [size]
unsigned __int16 __cdecl PullPin_GetQTaskType()
{
  return PullPin_eQTaskType;
}

// source: j/0/weapons/pullpin.c:267  [anchor-hash]
void __cdecl PullPin_Open()
{
  unsigned __int16 v0; // si
  struct ParameterList_s *v1; // eax
  int v2; // edx

  v0 = QTask_NewQTaskType("PullPin", sizeof(struct PullPin_s), FireType_eQTaskType, 0, 0);
  PullPin_eQTaskType = v0;
  QTask_LinkQTaskEventHandlerFn(v0, 0, (void (__cdecl *)(struct QTask_s *, void *))PullPin_CreateHandler);
  QTask_LinkQTaskEventHandlerNoContextFn(v0, 2, (void (__cdecl *)(struct QTask_s *))PullPin_DeleteHandler);
  QTask_LinkQTaskEventHandlerNoContextFn(v0, 1, (void (__cdecl *)(struct QTask_s *))PullPin_RunHandler);
  QTask_LinkQTaskEventHandlerFn(
    v0,
    ParameterList_eUpdateInternalDataQTaskEvent,
    (void (__cdecl *)(struct QTask_s *, void *))PullPin_UpdateInternalDataHandler);
  QTask_LinkQTaskEventHandlerFn(
    v0,
    ParameterList_eGetParameterListQTaskEvent,
    (void (__cdecl *)(struct QTask_s *, void *))PullPin_GetParameterListHandler);
  QTask_LinkQTaskEventHandlerFn(v0, WeaponType_eCreateParametersQTaskEvent, PullPin_CreateWeaponTypeParametersHandler);
  QTask_LinkQTaskEventHandlerFn(v0, WeaponType_eGetAnimQTaskEvent, PullPin_GetAnimHandler);
  QTask_LinkQTaskEventHandlerFn(
    v0,
    WeaponType_eGetAmmoInfoQTaskEvent,
    (void (__cdecl *)(struct QTask_s *, void *))PullPin_GetAmmoInfoHandler);
  QTask_LinkQTaskEventHandlerFn(v0, Weapon_eFireQTaskEvent, PullPin_WeaponFireHandler);
  QTask_LinkQTaskEventHandlerFn(
    v0,
    Level_eAllowSaveQTaskEvent,
    (void (__cdecl *)(struct QTask_s *, void *))Level_SaveQTaskSaveHandler);
  v1 = ParameterList_New(3);
  v1->ptParameterListItem = (struct ParameterListItem_s *)&v1[1];
  v2 = Level_eParameterTypeString32;
  v1->nParameters = 0;
  v1->nMaxParameters = 3;
  PullPin_ptParameterList = v1;
  ParameterList_AddParameter(v1, (unsigned int)offsetof(struct PullPin_s, z1stFireAnim), v2, "1st Fire Anim", 7u, nullptr);
  ParameterList_AddParameter(PullPin_ptParameterList, (unsigned int)offsetof(struct PullPin_s, z3rdFireAnim), Level_eParameterTypeString32, "3rd Fire Anim", 7u, nullptr);
  ParameterList_AddParameter(
    PullPin_ptParameterList,
    (unsigned int)offsetof(struct PullPin_s, vExplodeTime),
    Level_eParameterTypeReal32,
    "Explode Time (seconds)",
    7u,
    nullptr);
  Symbol_Register(
    "TASKTYPE_PULLPIN",
    (struct Result_s *(__cdecl *)(struct Result_s *__struct_ptr, void *, struct ArgList_s *))Script_ConstInt,
    (void *)PullPin_eQTaskType,
    4,
    QSCRIPT_SYMBOLCLASS_CONSTANT,
    QSCRIPT_SYMBOLTYPE_INT,
    QSCRIPT_SYMBOLLIFESPAN_INFINITE);
}

// source: j/0/weapons/pullpin.c:305  [size]
void __cdecl PullPin_Close()
{
  int v0; // esi

  if ( PullPin_ptParameterList )
  {
    v0 = *(_DWORD *)((unsigned int)&PullPin_ptParameterList[-1].ptParameterListItem & 0xFFFFFFFC);
    --Mem_nCurrentAllocations;
    Node_Remove((_DWORD **)v0);
    memset(*(void **)(v0 + 8), 0xCDu, *(_DWORD *)(v0 + 16));
    free((void *)v0);
  }
  QTask_DeleteQTaskType(PullPin_eQTaskType);
}
