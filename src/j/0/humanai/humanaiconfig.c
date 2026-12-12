/* j/0/humanai/humanaiconfig.c -- decompiled from the retail exe; do not edit (see overrides/). */
#include "igi2.h"

// source: j/0/humanai/humanaiconfig.c:78  [size]
void __cdecl HumanAIConfig_SetConfigItemTaskNode(struct HumanAIConfigItem_t *ptHumanAIConfigItem)
{
  ;
}

// source: j/0/humanai/humanaiconfig.c:98  [anchor-mhash]
void __cdecl HumanAIConfig_CreateHandler(struct QTask_s *ptQTask, void *pxContext)
{
  struct HumanAIConfig_t *pConfig = (struct HumanAIConfig_t *)ptQTask;
  pConfig->isSave = 0;
  memset(pConfig->aptBaseDifficultyQTasks, 0, sizeof(pConfig->aptBaseDifficultyQTasks));
  memset(pConfig->aptDifficultyScaleQTask, 0, sizeof(pConfig->aptDifficultyScaleQTask));
}

// source: j/0/humanai/humanaiconfig.c:116  [size]
void __cdecl HumanAIConfig_DeleteHandler(struct QTask_s *ptQTask)
{
  ;
}

// source: j/0/humanai/humanaiconfig.c:128  [size]
void __cdecl HumanAIConfig_GetParameterListHandler(struct QTask_s *ptQTask, void *pxContext)
{
  *(struct ParameterList_s **)pxContext = HumanAIConfig_ptParameterList;
}

// source: j/0/humanai/humanaiconfig.c:144  [size]
void __cdecl HumanAIConfig_UpdateInternalDataHandler(struct QTask_s *ptQTask, void *pxContext)
{
  ;
}

// source: j/0/humanai/humanaiconfig.c:165  [anchor-mhash]
void __cdecl HumanAIConfigItem_CreateHandler(struct QTask_s *ptQTask, void *pxContext)
{
  struct HumanAIConfigItem_t *pItem = (struct HumanAIConfigItem_t *)ptQTask;
  struct HumanAIConfigItemCreateContext_t *ctx = (struct HumanAIConfigItemCreateContext_t *)pxContext;
  char ptPrev;

  if ( ctx )
  {
    strcpy(pItem->zAIType, ctx->pzAIType);
    pItem->isBaseData = ctx->isBaseData;
  }
  else
  {
    pItem->zAIType[0] = '\0';
    pItem->isBaseData = 0;
  }
  ptPrev = pItem->isBaseData;
  pItem->eAIType = 0;

  pItem->tValues.vDangerTimeout = ptPrev ? 5.0f : 1.0f;
  pItem->tValues.vInquireTimeout = ptPrev ? 5.0f : 1.0f;
  pItem->tValues.vDetectionTimeDistanceFactor = ptPrev ? 0.1f : 1.0f;
  pItem->tValues.vPercentageFiredPerBurst = ptPrev ? 10.0f : 1.0f;
  pItem->tValues.vEvasiveActionProb = ptPrev ? 30.0f : 1.0f;
  pItem->tValues.vMinRangeAccuracy = ptPrev ? 50.0f : 1.0f;
  pItem->tValues.vMedRangeAccuracy = ptPrev ? 10.0f : 1.0f;
  pItem->tValues.vMaxRangeAccuracy = ptPrev ? 5.0f : 1.0f;
  pItem->tValues.vAccuracyMedRange = ptPrev ? 50.0f : 1.0f;
  pItem->tValues.vAccuracyMaxRange = ptPrev ? 100.0f : 1.0f;
  pItem->tValues.vMedRangeAccuracyFactor = 0.0f;
  pItem->tValues.vMaxRangeAccuracyFactor = 0.0f;
  pItem->tValues.vMinDelayBetweenFiring = ptPrev ? 0.3f : 1.0f;
  pItem->tValues.vTrackingTimeout = ptPrev ? 30.0f : 1.0f;
  pItem->tValues.vTrackingMaxDistance = ptPrev ? 100.0f : 1.0f;
  pItem->tValues.vGrenadeThrowProb = ptPrev ? 50.0f : 1.0f;
  pItem->tValues.vGrenadeDetonationTimer = ptPrev ? 4.0f : 1.0f;
  pItem->tValues.vGrenadeLandingReactionProb = ptPrev ? 50.0f : 1.0f;
  pItem->tValues.vCloseCombatDamage = 1.0f;
  pItem->tValues.vHitPoints = ptPrev ? 100.0f : 1.0f;
  pItem->tValues.vHitRecoilThreshold = ptPrev ? 10.0f : 1.0f;
  pItem->tValues.vCombatViewCone1Alpha = ptPrev ? 30.0f : 1.0f;
  pItem->tValues.vCombatViewCone1Length = ptPrev ? 100.0f : 1.0f;
  pItem->tValues.vCombatViewCone2Alpha = ptPrev ? 90.0f : 1.0f;
  pItem->tValues.vCombatViewCone2Length = ptPrev ? 10.0f : 1.0f;
  pItem->tValues.vIdleViewCone1Alpha = ptPrev ? 20.0f : 1.0f;
  pItem->tValues.vIdleViewCone1Length = ptPrev ? 40.0f : 1.0f;
  pItem->tValues.vIdleViewCone2Alpha = ptPrev ? 90.0f : 1.0f;
  pItem->tValues.vIdleViewCone2Length = ptPrev ? 5.0f : 1.0f;
  pItem->tValues.vIdleAnimationFrequency = ptPrev ? 30.0f : 1.0f;
  pItem->tValues.vInvestigateViewCone1Alpha = ptPrev ? 40.0f : 1.0f;
  pItem->tValues.vInvestigateViewCone1Length = ptPrev ? 60.0f : 1.0f;
  pItem->tValues.vInvestigateViewCone2Alpha = ptPrev ? 90.0f : 1.0f;
  pItem->tValues.vInvestigateViewCone2Length = ptPrev ? 10.0f : 1.0f;
  pItem->tValues.vInvestigateShoutFrequency = ptPrev ? 10.0f : 1.0f;
  pItem->tValues.vAnimSpeedFactor = 1.0f;
  pItem->tValues.vDetectionToAttackTime = ptPrev ? 2.0f : 0.5f;
  for (int i = 0; i < 17; ++i)
    pItem->tValues.avDamageMultiplier[i] = 1.0f;

  pItem->zAccuracyDisplay[0] = '\0';
}

// source: j/0/humanai/humanaiconfig.c:250  [size]
void __cdecl HumanAIConfigItem_RunHandler(struct QTask_s *ptQTask)
{
  ;
}

// source: j/0/humanai/humanaiconfig.c:262  [size]
void __cdecl HumanAIConfigItem_DeleteHandler(struct QTask_s *ptQTask)
{
  ;
}

// source: j/0/humanai/humanaiconfig.c:274  [size]
void __cdecl HumanAIConfigItem_GetParameterListHandler(struct QTask_s *ptQTask, void *pxContext)
{
  *(struct ParameterList_s **)pxContext = HumanAIConfigItem_ptParameterList;
}

// source: j/0/humanai/humanaiconfig.c:295  [anchor-caller]
void __cdecl HumanAIConfigItem_UpdateAccuracyDisplay(struct QTask_s *ptQTask)
{
  struct HumanAIConfigItem_t *pItem = (struct HumanAIConfigItem_t *)ptQTask;
  if ( pItem->isBaseData )
  {
    float vMedRange = pItem->tValues.vAccuracyMedRange * 4096.0f;
    float vMaxRange = pItem->tValues.vAccuracyMaxRange * 4096.0f;
    float vMedFactor = pow(
      pItem->tValues.vMedRangeAccuracy / pItem->tValues.vMinRangeAccuracy,
      1.0 / (vMedRange - 1.0));
    float vMaxFactor = pow(
      pItem->tValues.vMaxRangeAccuracy / pItem->tValues.vMedRangeAccuracy,
      1.0 / (vMaxRange - vMedRange));

    pItem->zAccuracyDisplay[0] = '\0';
    for (int i = 0; i <= 100; i += 20)
    {
      float vDist = (double)i * 4096.0;
      int nAcc = (int)(HumanAIConfig_CalculateAccuracy(
        pItem->tValues.vMinRangeAccuracy,
        pItem->tValues.vMedRangeAccuracy,
        vMedRange,
        vMaxRange,
        vMedFactor,
        vMaxFactor,
        vDist) + 0.5);

      char zText[32];
      sprintf(zText, "%i%%", nAcc);
      if ( i > 0 )
        strcat(pItem->zAccuracyDisplay, ", ");
      strcat(pItem->zAccuracyDisplay, zText);
    }
  }
}

// source: j/0/humanai/humanaiconfig.c:355  [anchor-caller]
void __cdecl HumanAIConfigItem_UpdateInternalDataHandler(struct QTask_s *ptQTask, void *pxContext)
{
  struct HumanAIConfigItem_t *pItem = (struct HumanAIConfigItem_t *)ptQTask;
  pItem->eAIType = Script_ParseLineInt32(pItem->zAIType);
  HumanAIConfigItem_UpdateAccuracyDisplay(ptQTask);
  HumanSoldier_InitDamagePartTable();
}

static struct ParameterList_s *HumanAIConfigItem_AddParam(
    struct ParameterList_s *ptParameterList,
    unsigned int nOffset,
    int eParameterType,
    char *zName,
    unsigned __int8 bParameterProperties,
    void *pxContext)
{
  unsigned int actualOffset = nOffset;
  if ( nOffset == 0x2Du )
    actualOffset = offsetof(struct HumanAIConfigItem_t, zAIType);
  else if ( nOffset == 0x2Cu )
    actualOffset = offsetof(struct HumanAIConfigItem_t, isBaseData);
  else if ( nOffset == 0x12Du )
    actualOffset = offsetof(struct HumanAIConfigItem_t, zAccuracyDisplay);
  else if ( nOffset >= 0x230u )
    actualOffset = offsetof(struct HumanAIConfigItem_t, tValues) + (nOffset - 0x230u);
  return ParameterList_AddParameter(ptParameterList, actualOffset, eParameterType, zName, bParameterProperties, pxContext);
}

// source: j/0/humanai/humanaiconfig.c:386  [anchor-hash]
void __cdecl HumanAIConfig_Open()
{
  unsigned __int16 BaseQTaskType; // ax
  unsigned __int16 v1; // ax
  unsigned __int16 v2; // ax
  unsigned __int16 v3; // si
  struct ParameterList_s *v4; // eax
  int v5; // edx
  unsigned __int16 v6; // si
  struct ParameterList_s *v7; // eax
  int v8; // edx

  BaseQTaskType = QTask_GetBaseQTaskType();
  HumanAIConfig_eQTaskType = QTask_NewQTaskType("HumanAIConfig", sizeof(struct HumanAIConfig_t), BaseQTaskType, 0, 0);
  v1 = QTask_GetBaseQTaskType();
  v2 = QTask_NewQTaskType("HumanAIConfigItem", sizeof(struct HumanAIConfigItem_t), v1, 0, 0);
  v3 = HumanAIConfig_eQTaskType;
  HumanAIConfigItem_eQTaskType = v2;
  QTask_LinkQTaskEventHandlerFn(HumanAIConfig_eQTaskType, 0, HumanAIConfig_CreateHandler);
  QTask_LinkQTaskEventHandlerNoContextFn(v3, 2, (void (__cdecl *)(struct QTask_s *))HumanAIConfig_DeleteHandler);
  QTask_LinkQTaskEventHandlerFn(
    v3,
    ParameterList_eGetParameterListQTaskEvent,
    (void (__cdecl *)(struct QTask_s *, void *))HumanAIConfig_GetParameterListHandler);
  QTask_LinkQTaskEventHandlerFn(
    v3,
    ParameterList_eUpdateInternalDataQTaskEvent,
    (void (__cdecl *)(struct QTask_s *, void *))HumanAIConfig_UpdateInternalDataHandler);
  QTask_LinkQTaskEventHandlerFn(
    v3,
    Level_eAllowSaveQTaskEvent,
    (void (__cdecl *)(struct QTask_s *, void *))Level_SaveQTaskSaveHandler);
  v4 = ParameterList_New(1);
  v5 = Level_eParameterTypePushButton;
  v4->ptParameterListItem = (struct ParameterListItem_s *)&v4[1];
  v4->nParameters = 0;
  v4->nMaxParameters = 1;
  HumanAIConfig_ptParameterList = v4;
  ParameterList_AddParameter(v4, offsetof(struct HumanAIConfig_t, isSave), v5, "Save all settings", 7u, nullptr);
  v6 = HumanAIConfigItem_eQTaskType;
  QTask_LinkQTaskEventHandlerFn(HumanAIConfigItem_eQTaskType, 0, HumanAIConfigItem_CreateHandler);
  QTask_LinkQTaskEventHandlerNoContextFn(v6, 1, (void (__cdecl *)(struct QTask_s *))HumanAIConfigItem_RunHandler);
  QTask_LinkQTaskEventHandlerNoContextFn(v6, 2, (void (__cdecl *)(struct QTask_s *))HumanAIConfigItem_DeleteHandler);
  QTask_LinkQTaskEventHandlerFn(
    v6,
    ParameterList_eGetParameterListQTaskEvent,
    (void (__cdecl *)(struct QTask_s *, void *))HumanAIConfigItem_GetParameterListHandler);
  QTask_LinkQTaskEventHandlerFn(
    v6,
    ParameterList_eUpdateInternalDataQTaskEvent,
    HumanAIConfigItem_UpdateInternalDataHandler);
  QTask_LinkQTaskEventHandlerFn(
    v6,
    Level_eAllowSaveQTaskEvent,
    (void (__cdecl *)(struct QTask_s *, void *))Level_SaveQTaskSaveNoChildrenHandler);
  HumanAIConfig_DamageScaleLimitContext.vMin = 0.0;
  HumanAIConfig_DamageScaleLimitContext.vMax = 1.0;
  HumanAIConfig_ViewAngleLimitContext.vMin = 0.0;
  HumanAIConfig_ViewAngleLimitContext.vMax = 90.0;
  HumanAIConfig_ViewLengthLimitContext.vMin = 0.0;
  HumanAIConfig_ViewLengthLimitContext.vMax = 500.0;
  v7 = ParameterList_New(55);
  v8 = Level_eParameterTypeString256;
  v7->ptParameterListItem = (struct ParameterListItem_s *)&v7[1];
  v7->nParameters = 0;
  v7->nMaxParameters = 55;
  HumanAIConfigItem_ptParameterList = v7;
  HumanAIConfigItem_AddParam(v7, 0x2Du, v8, "AI Type", 3u, nullptr);
  HumanAIConfigItem_AddParam(
    HumanAIConfigItem_ptParameterList,
    0x2Cu,
    Level_eParameterTypebool8,
    "isBaseData",
    3u,
    nullptr);
  HumanAIConfigItem_AddParam(
    HumanAIConfigItem_ptParameterList,
    0x230u,
    Level_eParameterTypeReal32,
    "DangerTimeout[0..100]",
    7u,
    &unk_6B09F8);
  HumanAIConfigItem_AddParam(
    HumanAIConfigItem_ptParameterList,
    0x234u,
    Level_eParameterTypeReal32,
    "InquireTimeout[0..100]",
    7u,
    &unk_6B09F8);
  HumanAIConfigItem_AddParam(
    HumanAIConfigItem_ptParameterList,
    0x238u,
    Level_eParameterTypeReal32,
    "DetectionTimeDistanceFactor[0..100]",
    7u,
    &unk_6B09F8);
  HumanAIConfigItem_AddParam(
    HumanAIConfigItem_ptParameterList,
    0x244u,
    Level_eParameterTypeReal32,
    "MinRangeAccuracy[0..100]",
    7u,
    &unk_6B09F8);
  HumanAIConfigItem_AddParam(
    HumanAIConfigItem_ptParameterList,
    0x248u,
    Level_eParameterTypeReal32,
    "MedRangeAccuracy[0..100]",
    7u,
    &unk_6B09F8);
  HumanAIConfigItem_AddParam(
    HumanAIConfigItem_ptParameterList,
    0x24Cu,
    Level_eParameterTypeReal32,
    "MaxRangeAccuracy[0..100]",
    7u,
    &unk_6B09F8);
  HumanAIConfigItem_AddParam(
    HumanAIConfigItem_ptParameterList,
    0x250u,
    Level_eParameterTypeReal32,
    "AccuracyMedRange[0..]",
    7u,
    nullptr);
  HumanAIConfigItem_AddParam(
    HumanAIConfigItem_ptParameterList,
    0x254u,
    Level_eParameterTypeReal32,
    "AccuracyMaxRange[0..]",
    7u,
    nullptr);
  HumanAIConfigItem_AddParam(
    HumanAIConfigItem_ptParameterList,
    0x12Du,
    Level_eParameterTypeString256,
    "Accuracy values",
    2u,
    nullptr);
  HumanAIConfigItem_AddParam(
    HumanAIConfigItem_ptParameterList,
    0x2BCu,
    Level_eParameterTypeReal32,
    "AnimSpeed[0..1]",
    7u,
    &unk_6B09D8);
  HumanAIConfigItem_AddParam(
    HumanAIConfigItem_ptParameterList,
    0x278u,
    Level_eParameterTypeReal32,
    "CloseCombatDamage[0..10]",
    7u,
    &HumanAIConfig_DamageScaleLimitContext);
  HumanAIConfigItem_AddParam(
    HumanAIConfigItem_ptParameterList,
    0x284u,
    Level_eParameterTypeReal32,
    "CombatView1Alpha[0..180]",
    7u,
    &HumanAIConfig_ViewAngleLimitContext);
  HumanAIConfigItem_AddParam(
    HumanAIConfigItem_ptParameterList,
    0x288u,
    Level_eParameterTypeReal32,
    "CombatView1Length[0..500]",
    7u,
    &HumanAIConfig_ViewLengthLimitContext);
  HumanAIConfigItem_AddParam(
    HumanAIConfigItem_ptParameterList,
    0x28Cu,
    Level_eParameterTypeReal32,
    "CombatView2Alpha[0..180]",
    7u,
    &HumanAIConfig_ViewAngleLimitContext);
  HumanAIConfigItem_AddParam(
    HumanAIConfigItem_ptParameterList,
    0x290u,
    Level_eParameterTypeReal32,
    "CombatView2Length[0..500]",
    7u,
    &HumanAIConfig_ViewLengthLimitContext);
  HumanAIConfigItem_AddParam(
    HumanAIConfigItem_ptParameterList,
    0x240u,
    Level_eParameterTypeReal32,
    "EvasiveActionProb[0..100]",
    7u,
    &unk_6B09F8);
  HumanAIConfigItem_AddParam(
    HumanAIConfigItem_ptParameterList,
    0x270u,
    Level_eParameterTypeReal32,
    "GrenadeTimer[0..100]",
    7u,
    &unk_6B09F8);
  HumanAIConfigItem_AddParam(
    HumanAIConfigItem_ptParameterList,
    0x274u,
    Level_eParameterTypeReal32,
    "GrenadeReactionProb[0..100]",
    7u,
    &unk_6B09F8);
  HumanAIConfigItem_AddParam(
    HumanAIConfigItem_ptParameterList,
    0x26Cu,
    Level_eParameterTypeReal32,
    "GrenadeThrowProb[0..100]",
    7u,
    &unk_6B09F8);
  HumanAIConfigItem_AddParam(
    HumanAIConfigItem_ptParameterList,
    0x27Cu,
    Level_eParameterTypeReal32,
    "HitPoints[0..100]",
    7u,
    &unk_6B09F8);
  HumanAIConfigItem_AddParam(
    HumanAIConfigItem_ptParameterList,
    0x280u,
    Level_eParameterTypeReal32,
    "HitAnimThreshold[0..100]",
    7u,
    &unk_6B09F8);
  HumanAIConfigItem_AddParam(
    HumanAIConfigItem_ptParameterList,
    0x2A4u,
    Level_eParameterTypeReal32,
    "IdleAnimFreq[0..100]",
    7u,
    &unk_6B09F8);
  HumanAIConfigItem_AddParam(
    HumanAIConfigItem_ptParameterList,
    0x294u,
    Level_eParameterTypeReal32,
    "IdleView1Alpha[0..180]",
    7u,
    &HumanAIConfig_ViewAngleLimitContext);
  HumanAIConfigItem_AddParam(
    HumanAIConfigItem_ptParameterList,
    0x298u,
    Level_eParameterTypeReal32,
    "IdleView1Length[0..500]",
    7u,
    &HumanAIConfig_ViewLengthLimitContext);
  HumanAIConfigItem_AddParam(
    HumanAIConfigItem_ptParameterList,
    0x29Cu,
    Level_eParameterTypeReal32,
    "IdleView2Alpha[0..180]",
    7u,
    &HumanAIConfig_ViewAngleLimitContext);
  HumanAIConfigItem_AddParam(
    HumanAIConfigItem_ptParameterList,
    0x2A0u,
    Level_eParameterTypeReal32,
    "IdleView2Length[0..500]",
    7u,
    &HumanAIConfig_ViewLengthLimitContext);
  HumanAIConfigItem_AddParam(
    HumanAIConfigItem_ptParameterList,
    0x2B8u,
    Level_eParameterTypeReal32,
    "InvShoutFreq[0..100]",
    7u,
    &unk_6B09F8);
  HumanAIConfigItem_AddParam(
    HumanAIConfigItem_ptParameterList,
    0x2A8u,
    Level_eParameterTypeReal32,
    "InvView1Alpha[0..180]",
    7u,
    &HumanAIConfig_ViewAngleLimitContext);
  HumanAIConfigItem_AddParam(
    HumanAIConfigItem_ptParameterList,
    0x2ACu,
    Level_eParameterTypeReal32,
    "InvView1Length[0..500]",
    7u,
    &HumanAIConfig_ViewLengthLimitContext);
  HumanAIConfigItem_AddParam(
    HumanAIConfigItem_ptParameterList,
    0x2B0u,
    Level_eParameterTypeReal32,
    "InvView2Alpha[0..180]",
    7u,
    &HumanAIConfig_ViewAngleLimitContext);
  HumanAIConfigItem_AddParam(
    HumanAIConfigItem_ptParameterList,
    0x2B4u,
    Level_eParameterTypeReal32,
    "InvView2Length[0..500]",
    7u,
    &HumanAIConfig_ViewLengthLimitContext);
  HumanAIConfigItem_AddParam(
    HumanAIConfigItem_ptParameterList,
    0x260u,
    Level_eParameterTypeReal32,
    "MinFireInterval[0..1]",
    7u,
    &unk_6B09D8);
  HumanAIConfigItem_AddParam(
    HumanAIConfigItem_ptParameterList,
    0x23Cu,
    Level_eParameterTypeReal32,
    "PercentFirecPerBurst[0..100]",
    7u,
    &unk_6B09F8);
  HumanAIConfigItem_AddParam(
    HumanAIConfigItem_ptParameterList,
    0x268u,
    Level_eParameterTypeReal32,
    "MaxTrackingDist[0..500]",
    7u,
    &HumanAIConfig_ViewLengthLimitContext);
  HumanAIConfigItem_AddParam(
    HumanAIConfigItem_ptParameterList,
    0x264u,
    Level_eParameterTypeReal32,
    "MaxTrackingTime[0..500]",
    7u,
    &HumanAIConfig_ViewLengthLimitContext);
  HumanAIConfigItem_AddParam(
    HumanAIConfigItem_ptParameterList,
    0x2C0u,
    Level_eParameterTypeReal32,
    "DetectionToAttackTime[0..100]",
    7u,
    &unk_6B09F8);
  HumanAIConfigItem_AddParam(
    HumanAIConfigItem_ptParameterList,
    0x2C4u,
    Level_eParameterTypeReal32,
    "Damagemultiplier Right Foot [0..100]",
    7u,
    &unk_6B09F8);
  HumanAIConfigItem_AddParam(
    HumanAIConfigItem_ptParameterList,
    0x2C8u,
    Level_eParameterTypeReal32,
    "Damagemultiplier Right Lower Leg [0..100]",
    7u,
    &unk_6B09F8);
  HumanAIConfigItem_AddParam(
    HumanAIConfigItem_ptParameterList,
    0x2CCu,
    Level_eParameterTypeReal32,
    "Damagemultiplier Right Upper Leg [0..100]",
    7u,
    &unk_6B09F8);
  HumanAIConfigItem_AddParam(
    HumanAIConfigItem_ptParameterList,
    0x2D0u,
    Level_eParameterTypeReal32,
    "Damagemultiplier Right Hand [0..100]",
    7u,
    &unk_6B09F8);
  HumanAIConfigItem_AddParam(
    HumanAIConfigItem_ptParameterList,
    0x2D4u,
    Level_eParameterTypeReal32,
    "Damagemultiplier Right Lower Arm [0..100]",
    7u,
    &unk_6B09F8);
  HumanAIConfigItem_AddParam(
    HumanAIConfigItem_ptParameterList,
    0x2D8u,
    Level_eParameterTypeReal32,
    "Damagemultiplier Right Upper Arm [0..100]",
    7u,
    &unk_6B09F8);
  HumanAIConfigItem_AddParam(
    HumanAIConfigItem_ptParameterList,
    0x2DCu,
    Level_eParameterTypeReal32,
    "Damagemultiplier Left Foot [0..100]",
    7u,
    &unk_6B09F8);
  HumanAIConfigItem_AddParam(
    HumanAIConfigItem_ptParameterList,
    0x2E0u,
    Level_eParameterTypeReal32,
    "Damagemultiplier Left Lower Leg [0..100]",
    7u,
    &unk_6B09F8);
  HumanAIConfigItem_AddParam(
    HumanAIConfigItem_ptParameterList,
    0x2E4u,
    Level_eParameterTypeReal32,
    "Damagemultiplier Left Upper Leg [0..100]",
    7u,
    &unk_6B09F8);
  HumanAIConfigItem_AddParam(
    HumanAIConfigItem_ptParameterList,
    0x2E8u,
    Level_eParameterTypeReal32,
    "Damagemultiplier Left Hand [0..100]",
    7u,
    &unk_6B09F8);
  HumanAIConfigItem_AddParam(
    HumanAIConfigItem_ptParameterList,
    0x2ECu,
    Level_eParameterTypeReal32,
    "Damagemultiplier Left Lower Arm [0..100]",
    7u,
    &unk_6B09F8);
  HumanAIConfigItem_AddParam(
    HumanAIConfigItem_ptParameterList,
    0x2F0u,
    Level_eParameterTypeReal32,
    "Damagemultiplier Left Upper Arm [0..100]",
    7u,
    &unk_6B09F8);
  HumanAIConfigItem_AddParam(
    HumanAIConfigItem_ptParameterList,
    0x2F4u,
    Level_eParameterTypeReal32,
    "Damagemultiplier Upper Body [0..100]",
    7u,
    &unk_6B09F8);
  HumanAIConfigItem_AddParam(
    HumanAIConfigItem_ptParameterList,
    0x2F8u,
    Level_eParameterTypeReal32,
    "Damagemultiplier Chest [0..100]",
    7u,
    &unk_6B09F8);
  HumanAIConfigItem_AddParam(
    HumanAIConfigItem_ptParameterList,
    0x2FCu,
    Level_eParameterTypeReal32,
    "Damagemultiplier Back [0..100]",
    7u,
    &unk_6B09F8);
  HumanAIConfigItem_AddParam(
    HumanAIConfigItem_ptParameterList,
    0x300u,
    Level_eParameterTypeReal32,
    "Damagemultiplier Groin [0..100]",
    7u,
    &unk_6B09F8);
  HumanAIConfigItem_AddParam(
    HumanAIConfigItem_ptParameterList,
    0x304u,
    Level_eParameterTypeReal32,
    "Damagemultiplier Head [0..100]",
    7u,
    &unk_6B09F8);
}

// source: j/0/humanai/humanaiconfig.c:492  [anchor-hash]
void __cdecl HumanAIConfig_Close()
{
  for (int i = 0; i < 3; ++i)
    Symbol_Remove(&HumanAIConfig_azDifficultyScaleName[i * 80]);
  if ( HumanAIConfig_ptParameterList )
  {
    ParameterList_Delete(HumanAIConfig_ptParameterList);
    HumanAIConfig_ptParameterList = nullptr;
  }
  if ( HumanAIConfigItem_ptParameterList )
  {
    ParameterList_Delete(HumanAIConfigItem_ptParameterList);
    HumanAIConfigItem_ptParameterList = nullptr;
  }
  QTask_DeleteQTaskType(HumanAIConfig_eQTaskType);
  QTask_DeleteQTaskType(HumanAIConfigItem_eQTaskType);
}

// source: j/0/humanai/humanaiconfig.c:519  [size]
unsigned __int16 __cdecl HumanAIConfig_GetQTaskType()
{
  return HumanAIConfig_eQTaskType;
}

// source: j/0/humanai/humanaiconfig.c:534  [size]
unsigned __int16 __cdecl HumanAIConfigItem_GetQTaskType()
{
  return HumanAIConfigItem_eQTaskType;
}

// source: j/0/humanai/humanaiconfig.c:549  [anchor-strings]
void __cdecl HumanAIConfig_LoadSettings(struct QTask_s *ptParentQTask)
{
  struct HumanAIConfig_t *pConfig;
  struct QTask_s *ptHead;
  char **v9;
  char *v13;
  char **v4;
  char *v6;

  pConfig = (struct HumanAIConfig_t *)QTask_NewFn(ptParentQTask, HumanAIConfig_eQTaskType, nullptr);
  for (int i = 0; i < 3; ++i)
  {
    char *v1 = &HumanAIConfig_azDifficultyScaleName[i * 80];
    char *v2 = &Config_azGameDifficulty[i * 16];
    strcpy(v1, "DIFF_SCALE_");
    strcat(v1, v2);
    Symbol_Register(
      v1,
      (struct Result_s *(__cdecl *)(struct Result_s *__struct_ptr, void *, struct ArgList_s *))Script_ConstInt,
      (void *)(intptr_t)i,
      4,
      QSCRIPT_SYMBOLCLASS_CONSTANT,
      QSCRIPT_SYMBOLTYPE_INT,
      QSCRIPT_SYMBOLLIFESPAN_INFINITE);
  }

  if ( pConfig )
  {
    HumanAIConfig_ptHumanAIConfigQTask = (struct QTask_s *)pConfig;
    if ( Level_LoadQTask((struct QTask_s *)pConfig, "LOCAL:common/ai/settings.qsc", false) )
    {
      ptHead = pConfig->tQTask.tQTaskChildren.ptHead;
      if ( ptHead && ptHead->ptNext )
      {
        do
        {
          struct HumanAIConfigItem_t *pItem = (struct HumanAIConfigItem_t *)ptHead;
          if ( pItem->isBaseData )
            pConfig->aptBaseDifficultyQTasks[pItem->eAIType] = ptHead;
          else
            pConfig->aptDifficultyScaleQTask[pItem->eAIType] = ptHead;
          ptHead = ptHead->ptNext;
        }
        while ( ptHead && ptHead->ptNext );
      }
      v9 = HumanAI_azAITypeStrings;
      for (int i = 0; i < 6; ++i)
      {
        if ( !pConfig->aptBaseDifficultyQTasks[i] )
        {
          struct HumanAIConfigItemCreateContext_t ctx;
          ctx.pzAIType = *v9;
          ctx.isBaseData = 1;
          struct QTask_s *v11 = QTask_NewFn((struct QTask_s *)pConfig, HumanAIConfigItem_eQTaskType, &ctx);
          int v12 = ParameterList_eUpdateInternalDataQTaskEvent;
          pConfig->aptBaseDifficultyQTasks[i] = v11;
          ((void (__cdecl *)(struct QTask_s *, _DWORD))QTask_aatQTaskFinalEvent[v12][v11->eQTaskType].pfHandler)(v11, 0);
        }
        ++v9;
      }
      v13 = HumanAIConfig_azDifficultyScaleName;
      for (int i = 0; i < 3; ++i)
      {
        if ( !pConfig->aptDifficultyScaleQTask[i] )
        {
          struct HumanAIConfigItemCreateContext_t ctx;
          ctx.pzAIType = v13;
          ctx.isBaseData = 0;
          struct QTask_s *v15 = QTask_NewFn((struct QTask_s *)pConfig, HumanAIConfigItem_eQTaskType, &ctx);
          int v16 = ParameterList_eUpdateInternalDataQTaskEvent;
          pConfig->aptDifficultyScaleQTask[i] = v15;
          ((void (__cdecl *)(struct QTask_s *, _DWORD))QTask_aatQTaskFinalEvent[v16][v15->eQTaskType].pfHandler)(v15, 0);
        }
        v13 += 80;
      }
    }
    else
    {
      v4 = HumanAI_azAITypeStrings;
      for (int i = 0; i < 6; ++i)
      {
        struct HumanAIConfigItemCreateContext_t ctx;
        ctx.pzAIType = *v4;
        ctx.isBaseData = 1;
        pConfig->aptBaseDifficultyQTasks[i] = QTask_NewFn((struct QTask_s *)pConfig, HumanAIConfigItem_eQTaskType, &ctx);
        ++v4;
      }
      v6 = HumanAIConfig_azDifficultyScaleName;
      for (int i = 0; i < 3; ++i)
      {
        struct HumanAIConfigItemCreateContext_t ctx;
        ctx.pzAIType = v6;
        ctx.isBaseData = 0;
        pConfig->aptDifficultyScaleQTask[i] = QTask_NewFn((struct QTask_s *)pConfig, HumanAIConfigItem_eQTaskType, &ctx);
        v6 += 80;
      }
      QTask_TriggerQTaskEventChildrenRecursively((struct QTask_s *)pConfig, ParameterList_eUpdateInternalDataQTaskEvent, nullptr);
    }
  }
}

// source: j/0/humanai/humanaiconfig.c:676  [size]
float __cdecl HumanAIConfig_CalculateAccuracyFactor(
        float vMinRangeAccuracy,
        float vMaxRangeAccuracy,
        float vAccuracyMinRange,
        float vAccuracyMaxRange)
{
  return pow(vMaxRangeAccuracy / vMinRangeAccuracy, 1.0 / (vAccuracyMaxRange - vAccuracyMinRange));
}

// source: j/0/humanai/humanaiconfig.c:696  [anchor-callee]
float __cdecl HumanAIConfig_CalculateAccuracy(
        float vMinRangeAccuracy,
        float vMedRangeAccuracy,
        float vAccuracyMedRange,
        float vAccuracyMaxRange,
        float vMedRangeAccuracyFactor,
        float vMaxRangeAccuracyFactor,
        float vDistanceToCalcFor)
{
  if ( vDistanceToCalcFor >= (double)vAccuracyMedRange )
  {
    if ( vDistanceToCalcFor >= 1.0 )
    {
      if ( vAccuracyMaxRange < (double)vDistanceToCalcFor )
        vDistanceToCalcFor = vAccuracyMaxRange;
    }
    else
    {
      vDistanceToCalcFor = 1.0;
    }
    return pow(vMaxRangeAccuracyFactor, vDistanceToCalcFor - vAccuracyMedRange) * vMedRangeAccuracy;
  }
  else
  {
    return pow(vMedRangeAccuracyFactor, vDistanceToCalcFor) * vMinRangeAccuracy;
  }
}

// source: j/0/humanai/humanaiconfig.c:723  [anchor-callee]
void __cdecl HumanAIConfig_SetAISettingsFromConfig(struct HumanAI_s *ptHumanAI)
{
  struct QTask_s *ptParent; // ebp
  float *v2; // edi
  float *v3; // ebx
  double v4; // st7
  double v5; // st7
  double v6; // st7
  double v7; // st7
  double v8; // st7
  double v9; // st7
  double v10; // st7
  float vIdleAnimationFrequency; // edx

  ptParent = ptHumanAI->tQTask.ptParent;
  if ( HumanAIConfig_ptHumanAIConfigQTask )
  {
    if ( 2752 * Config_tConfig.iActiveProfile != -7392072 )
    {
      struct HumanAIConfig_t *pConfig = (struct HumanAIConfig_t *)HumanAIConfig_ptHumanAIConfigQTask;
      int nAIType = LODWORD(ptHumanAI->vHearingRangeFactor);
      if ( nAIType >= 0 && nAIType < 6 && pConfig->aptBaseDifficultyQTasks[nAIType] )
      {
        struct HumanAIConfigItem_t *pItemAIType = (struct HumanAIConfigItem_t *)pConfig->aptBaseDifficultyQTasks[nAIType];
        v2 = (float *)&pItemAIType->tValues - 140;
        if ( LevelFlow_ptLevelFlow )
        {
          int nDiff = LevelFlow_ptLevelFlow->eDifficultySetting;
          if ( nDiff >= 0 && nDiff < 3 && pConfig->aptDifficultyScaleQTask[nDiff] )
          {
            struct HumanAIConfigItem_t *pItemDiff = (struct HumanAIConfigItem_t *)pConfig->aptDifficultyScaleQTask[nDiff];
            v3 = (float *)&pItemDiff->tValues - 140;
            ptHumanAI->tTweakParameters.vMedRangeAccuracyFactor = v3[140] * v2[140];
            ptHumanAI->tTweakParameters.vMaxRangeAccuracyFactor = v3[141] * v2[141];
            v4 = v3[142] * v2[142];
            ptHumanAI->tTweakParameters.vMinDelayBetweenFiring = v4;
            if ( v4 >= 0.0 )
            {
              if ( v4 > 1.0 )
                v4 = 1.0;
            }
            else
            {
              v4 = 0.0;
            }
            ptHumanAI->tTweakParameters.vMinDelayBetweenFiring = v4;
            v5 = v3[145] * v2[145] * 0.009999999776482582;
            ptHumanAI->tTweakParameters.vGrenadeThrowProb = v5;
            if ( v5 <= 0.009999999776482582 )
              v5 = 0.009999999776482582;
            ptHumanAI->tTweakParameters.vGrenadeThrowProb = v5;
            v6 = v3[146] * v2[146] * 0.009999999776482582;
            ptHumanAI->tTweakParameters.vGrenadeDetonationTimer = v6;
            if ( v6 <= 0.009999999776482582 )
              v6 = 0.009999999776482582;
            ptHumanAI->tTweakParameters.vGrenadeDetonationTimer = v6;
            v7 = v3[147] * v2[147] * 0.009999999776482582;
            ptHumanAI->tTweakParameters.vGrenadeLandingReactionProb = v7;
            if ( v7 <= 0.0 )
              v7 = 0.0;
            ptHumanAI->tTweakParameters.vGrenadeLandingReactionProb = v7;
            v8 = v3[148] * v2[148] * 4096.0;
            ptHumanAI->tTweakParameters.vCloseCombatDamage = v8;
            if ( v8 <= 1.0 )
              v8 = 1.0;
            ptHumanAI->tTweakParameters.vCloseCombatDamage = v8;
            v9 = v3[149] * v2[149] * 4096.0;
            ptHumanAI->tTweakParameters.vHitPoints = v9;
            if ( v9 <= 1.0 )
              v9 = 1.0;
            ptHumanAI->tTweakParameters.vHitPoints = v9;
            ptHumanAI->tTweakParameters.vHitRecoilThreshold = pow(
                                                                ptHumanAI->tTweakParameters.vGrenadeDetonationTimer
                                                              / ptHumanAI->tTweakParameters.vGrenadeThrowProb,
                                                                1.0 / ptHumanAI->tTweakParameters.vCloseCombatDamage);
            ptHumanAI->tTweakParameters.vCombatViewCone1Alpha = pow(
                                                                  ptHumanAI->tTweakParameters.vGrenadeLandingReactionProb
                                                                / ptHumanAI->tTweakParameters.vGrenadeDetonationTimer,
                                                                  1.0
                                                                / (ptHumanAI->tTweakParameters.vHitPoints
                                                                 - ptHumanAI->tTweakParameters.vCloseCombatDamage));
            v10 = v3[175] * v2[175];
            if ( v10 >= 0.800000011920929 )
            {
              if ( v10 > 1.2000000476837158 )
                v10 = 1.2000000476837158;
            }
            else
            {
              v10 = 0.800000011920929;
            }
            ptHumanAI->tTweakParameters.avDamageMultiplier[8] = v10;
            ptHumanAI->tTweakParameters.vIdleViewCone2Length = v3[158] * v2[158];
            ptHumanAI->tTweakParameters.vInvestigateViewCone1Length = v2[161] * 0.01745329238474369 * v3[161];
            ptHumanAI->tTweakParameters.vInvestigateViewCone2Alpha = v3[162] * v2[162] * 4096.0;
            ptHumanAI->tTweakParameters.vInvestigateViewCone2Length = v2[163] * 0.01745329238474369 * v3[163];
            ptHumanAI->tTweakParameters.vInvestigateShoutFrequency = v3[164] * v2[164] * 4096.0;
            ptHumanAI->tTweakParameters.vTrackingMaxDistance = v2[144] * 0.009999999776482582 * v3[144];
            ptHumanAI->tTweakParameters.vIdleViewCone1Length = v2[156] * 30.0;
            ptHumanAI->tTweakParameters.vIdleViewCone2Alpha = v2[157] * 0.009999999776482582 * v3[157];
            ptHumanAI->tTweakParameters.vIdleViewCone1Alpha = v2[155] * 0.009999999776482582 * v3[155];
            ptHumanAI->tTweakParameters.vIdleAnimationFrequency = v2[159] * 0.009999999776482582 * v3[159];
            ptHumanAI->tTweakParameters.vInvestigateViewCone1Alpha = v2[160] * 0.009999999776482582 * v3[160];
            ptHumanAI->tTweakParameters.avDamageMultiplier[2] = v2[169] * 30.0 * v3[169];
            ptHumanAI->tTweakParameters.vAnimSpeedFactor = v2[165] * 0.01745329238474369 * v3[165];
            ptHumanAI->tTweakParameters.vDetectionToAttackTime = v3[166] * v2[166] * 4096.0;
            ptHumanAI->tTweakParameters.avDamageMultiplier[0] = v2[167] * 0.01745329238474369 * v3[167];
            ptHumanAI->tTweakParameters.avDamageMultiplier[1] = v3[168] * v2[168] * 4096.0;
            ptHumanAI->tTweakParameters.avDamageMultiplier[7] = v3[174] * v2[174] * 30.0;
            vIdleAnimationFrequency = ptHumanAI->tTweakParameters.vIdleAnimationFrequency;
            ptHumanAI->tTweakParameters.avDamageMultiplier[3] = v2[170] * 0.01745329238474369 * v3[170];
            ptHumanAI->tTweakParameters.avDamageMultiplier[4] = v3[171] * v2[171] * 4096.0;
            ptHumanAI->tTweakParameters.avDamageMultiplier[5] = v2[172] * 0.01745329238474369 * v3[172];
            ptHumanAI->tTweakParameters.avDamageMultiplier[6] = v3[173] * v2[173] * 4096.0;
            ptHumanAI->tTweakParameters.vCombatViewCone1Length = v3[152] * v2[152] * 30.0;
            ptHumanAI->tTweakParameters.vTrackingTimeout = v2[143] * 0.009999999776482582 * v3[143];
            ptHumanAI->tTweakParameters.vCombatViewCone2Length = v3[154] * v2[154] * 4096.0;
            ptHumanAI->tTweakParameters.vCombatViewCone2Alpha = v3[153] * v2[153] * 30.0;
            ptHumanAI->tTweakParameters.avDamageMultiplier[9] = v3[176] * v2[176] * 30.0;
            *(float *)&ptParent[25].tQTaskRefList.ptMiddle = vIdleAnimationFrequency;
          }
        }
      }
    }
  }
}

// source: j/0/humanai/humanaiconfig.c:840  [size]
struct HumanAIConfig_t *__cdecl HumanAIConfig_GetHumanAIConfigQTask()
{
  return (struct HumanAIConfig_t *)HumanAIConfig_ptHumanAIConfigQTask;
}
