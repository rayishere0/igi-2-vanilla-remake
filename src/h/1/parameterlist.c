/* h/1/parameterlist.c -- decompiled from the retail exe; do not edit (see overrides/). */
#include "igi2.h"

// source: h/1/parameterlist.c:116  [anchor-hash]
int __cdecl ParameterList_GetParameterTypeByName(char *zName)
{
  int v1;

  for ( v1 = 0; v1 < 64; ++v1 )
  {
    if ( ParameterList_atParameterType[v1].isUsed && ParameterList_atParameterType[v1].zName && strcmp(ParameterList_atParameterType[v1].zName, zName) == 0 )
      return v1;
  }
  return -1;
}

// source: h/1/parameterlist.c:142  [size]
void __cdecl ParameterList_Delete(struct ParameterList_s *ptParameterList)
{
  if ( ptParameterList )
  {
    Mem_DeAllocFn(ptParameterList);
  }
}

// source: h/1/parameterlist.c:178  [anchor-callee]
struct ParameterList_s *__cdecl ParameterList_Derive(
        struct ParameterList_s *ptBaseParameterList,
        int nMaxParameters)
{
  int v2;
  struct ParameterList_s *result;

  v2 = nMaxParameters + ptBaseParameterList->nParameters;
  result = (struct ParameterList_s *)Mem_AllocFn(sizeof(struct ParameterList_s) + sizeof(struct ParameterListItem_s) * v2, 4);
  result->nParameters = 0;
  result->nMaxParameters = v2;
  result->ptParameterListItem = (struct ParameterListItem_s *)&result[1];
  memcpy(result->ptParameterListItem, ptBaseParameterList->ptParameterListItem, sizeof(struct ParameterListItem_s) * ptBaseParameterList->nParameters);
  result->nParameters = ptBaseParameterList->nParameters;
  return result;
}

// source: h/1/parameterlist.c:204  [anchor-strings]
int __cdecl ParameterList_NewParameterType(char *zName, int eParentParameterType)
{
  int result;

  for ( result = 0; result < 64; ++result )
  {
    if ( !ParameterList_atParameterType[result].isUsed )
      break;
  }
  if ( result >= 64 )
  {
    LDebug_Error("Unable to allocate parameter type");
    abort();
  }
  if ( eParentParameterType != -1 )
    ParameterList_atParameterType[result] = ParameterList_atParameterType[eParentParameterType];
  ParameterList_atParameterType[result].zName = zName;
  ParameterList_atParameterType[result].isUsed = true;
  ParameterList_atParameterType[result].eParentParameterType = eParentParameterType;
  return result;
}

// source: h/1/parameterlist.c:248  [size]
int __cdecl ParameterList_DeleteParameterType(int eParameterType)
{
  int result;

  result = eParameterType;
  ParameterList_atParameterType[result].isUsed = false;
  return result * 76;
}

// source: h/1/parameterlist.c:264  [size]
int __cdecl ParameterList_GetParentParameterType(int eParameterType)
{
  return ParameterList_atParameterType[eParameterType].eParentParameterType;
}

// source: h/1/parameterlist.c:349  [size]
__int16 __cdecl ParameterList_GetGetParameterListQTaskEvent()
{
  return ParameterList_eGetParameterListQTaskEvent;
}

// source: h/1/parameterlist.c:364  [size]
__int16 __cdecl ParameterList_GetUpdateInternalDataQTaskEvent()
{
  return ParameterList_eUpdateInternalDataQTaskEvent;
}

// source: h/1/parameterlist.c:388  [anchor-callee]
void __cdecl ParameterList_AddParameterMinMax(
        struct ParameterList_s *ptParameterList,
        unsigned int nParameterOffset,
        int eParameterType,
        char *zName,
        unsigned __int8 bParameterProperties,
        double vMin,
        double vMax)
{
  struct ParameterScalarContextNode_s *ptNode;

  ptNode = (struct ParameterScalarContextNode_s *)Mem_AllocFn(sizeof(struct ParameterScalarContextNode_s), 4);
  ptNode->ptNext = NULL;
  ptNode->ptPrev = NULL;
  ptNode->tParameterScalarContext.vMin = vMin;
  ptNode->tParameterScalarContext.vMax = vMax;
  List_AddTail(ptNode, (intptr_t)&ParameterList_tParameterScalarContextList);
  ParameterList_AddParameter(ptParameterList, nParameterOffset, eParameterType, zName, bParameterProperties, &ptNode->tParameterScalarContext);
}

// source: h/1/parameterlist.c:418  [anchor-caller]
void __cdecl ParameterList_AddParameterArrayMinMax(
        struct ParameterList_s *ptParameterList,
        unsigned int nParameterOffset,
        int eParameterType,
        char *zName,
        unsigned __int8 bParameterProperties,
        double vMin,
        double vMax,
        unsigned int nElementSize,
        unsigned int nArraySize)
{
  struct ParameterScalarContextNode_s *ptNode;

  ptNode = (struct ParameterScalarContextNode_s *)Mem_AllocFn(sizeof(struct ParameterScalarContextNode_s), 4);
  ptNode->ptNext = NULL;
  ptNode->ptPrev = NULL;
  ptNode->tParameterScalarContext.vMin = vMin;
  ptNode->tParameterScalarContext.vMax = vMax;
  List_AddTail(ptNode, (intptr_t)&ParameterList_tParameterScalarContextList);
  ParameterList_AddParameterArray(
    ptParameterList,
    nParameterOffset,
    eParameterType,
    zName,
    bParameterProperties,
    &ptNode->tParameterScalarContext,
    nElementSize,
    nArraySize);
}

// source: h/1/parameterlist.c:445  [anchor-strings]
struct ParameterList_s *__cdecl ParameterList_AddParameter(
        struct ParameterList_s *ptParameterList,
        unsigned int nOffset,
        int eParameterType,
        char *zName,
        unsigned __int8 bParameterProperties,
        void *pxContext)
{
  if ( ptParameterList->nParameters >= ptParameterList->nMaxParameters )
  {
    LDebug_Error("Too many parameters");
    goto LABEL_3;
  }
  if ( eParameterType == -1 )
  {
    LDebug_Error("Undefined parameter type '%s'.", zName);
LABEL_3:
    abort();
  }
  ptParameterList->ptParameterListItem[ptParameterList->nParameters].nOffset = nOffset;
  ptParameterList->ptParameterListItem[ptParameterList->nParameters].eParameterType = eParameterType;
  ptParameterList->ptParameterListItem[ptParameterList->nParameters].zName = zName;
  ptParameterList->ptParameterListItem[ptParameterList->nParameters].pxContext = pxContext;
  ptParameterList->ptParameterListItem[ptParameterList->nParameters++].bParameterProperties = bParameterProperties;
  return ptParameterList;
}

// source: h/1/parameterlist.c:488  [anchor-mhash]
int __cdecl ParameterList_TriggerParameterEvent(
        void *pxData,
        int eParameterType,
        char eQParameterEvent,
        void *pxContext)
{
  return ((int (__cdecl *)(void *))ParameterList_atParameterType[eParameterType].apfQParameterEvent[eQParameterEvent])(pxData);
}

// source: h/1/parameterlist.c:510  [anchor-hash]
enum bool __cdecl ParameterList_ParameterEventHandlerExists(
        int eParameterType,
        char eQParameterEvent)
{
  return ParameterList_atParameterType[eParameterType].apfQParameterEvent[eQParameterEvent] != nullptr;
}

// source: h/1/parameterlist.c:549  [anchor-hash]
int ParameterList_NewParameterEvent()
{
  int result; // eax

  result = 0;
  while ( ParameterList_atParameterEvent[result].isUsed )
  {
    if ( ++result >= 16 )
    {
      LDebug_Error("Unable to allocate parameter event");
      abort();
    }
  }
  ParameterList_atParameterEvent[result].isUsed = true;
  return result;
}

// source: h/1/parameterlist.c:579  [anchor-hash]
void __cdecl ParameterList_DeleteParameterEvent(char eQParameterEvent)
{
  ParameterList_atParameterEvent[eQParameterEvent].isUsed = false;
}

// source: h/1/parameterlist.c:596  [size]
char __cdecl ParameterList_GetParseParameterEvent()
{
  return ParameterList_eQParameterParseEvent;
}

// source: h/1/parameterlist.c:611  [size]
char __cdecl ParameterList_GetNumberOfArgumentsParameterEvent()
{
  return ParameterList_eQParameterGetNumberOfArgumentsEvent;
}

// source: h/1/parameterlist.c:626  [size]
char __cdecl ParameterList_GetPrintParameterEvent()
{
  return ParameterList_eQParameterPrintEvent;
}

// source: h/1/parameterlist.c:641  [size]
char __cdecl ParameterList_GetGetSizeParameterEvent()
{
  return ParameterList_eQParameterGetSizeEvent;
}

// source: h/1/parameterlist.c:656  [size]
char __cdecl ParameterList_GetCopyParameterEvent()
{
  return ParameterList_eQParameterCopyEvent;
}

// source: h/1/parameterlist.c:671  [size]
char __cdecl ParameterList_GetPasteParameterEvent()
{
  return ParameterList_eQParameterPasteEvent;
}

// source: h/1/parameterlist.c:689  [anchor-callee]
void __cdecl ParameterList_LinkParameterEventHandler(
        int eParameterType,
        char eQParameterEvent,
        void (__cdecl *pfQParameterEvent)(void *, void *))
{
  ParameterList_atParameterType[eParameterType].apfQParameterEvent[(unsigned char)eQParameterEvent] = pfQParameterEvent;
  for ( int v3 = 0; v3 < 64; ++v3 )
  {
    if ( ParameterList_atParameterType[v3].isUsed )
    {
      if ( ParameterList_atParameterType[v3].eParentParameterType == eParameterType )
        ParameterList_LinkParameterEventHandler(v3, eQParameterEvent, pfQParameterEvent);
    }
  }
}

// source: h/1/parameterlist.c:725  [anchor-mhash]
void __cdecl ParameterList_ValidateParameters(
        struct ParameterParseContext_s *ptParameterParseContext,
        int nArguments)
{
  int i; // eax

  for ( i = 0; i < nArguments; ++i )
  {
    if ( i + ptParameterParseContext->iArg >= ptParameterParseContext->ptArgumentList->nArguments )
    {
      LDebug_Error(
        "Too few parameters in line %d of file '%s'",
        ptParameterParseContext->nLinenumber,
        ptParameterParseContext->zScriptfile);
      abort();
    }
  }
}

// source: h/1/parameterlist.c:750  [size]
struct ParameterScalarContext_s *__cdecl ParameterList_Int32ZeroOrMoreContext()
{
  return (struct ParameterScalarContext_s *)&unk_6B09C8;
}

// source: h/1/parameterlist.c:766  [size]
struct ParameterScalarContext_s *__cdecl ParameterList_Real32ZeroToOneContext()
{
  return (struct ParameterScalarContext_s *)&unk_6B09D8;
}

// source: h/1/parameterlist.c:782  [size]
struct ParameterScalarContext_s *__cdecl ParameterList_Real32ZeroToTwoContext()
{
  return (struct ParameterScalarContext_s *)&unk_6B09E8;
}

// source: h/1/parameterlist.c:798  [size]
struct ParameterScalarContext_s *__cdecl ParameterList_Real32ZeroToOneHundredContext()
{
  return (struct ParameterScalarContext_s *)&unk_6B09F8;
}

// source: h/1/parameterlist.c:814  [anchor-mhash]
enum bool __cdecl ParameterList_IsParameterTypeDerived(
        int eParameterType,
        int eParentParameterType)
{
  while ( eParameterType != eParentParameterType )
  {
    eParameterType = ParameterList_atParameterType[eParameterType].eParentParameterType;
    if ( eParameterType == -1 )
      return false;
  }
  return true;
}

// source: h/1/parameterlist.c:839  [anchor-mhash]
enum bool __cdecl ParameterList_IsParameterTypeFamily(
        int eParameterType1,
        int eParameterType2)
{
  int eParentParameterType; // eax

  while ( 2 )
  {
    eParentParameterType = eParameterType2;
    do
    {
      if ( eParentParameterType == eParameterType1 )
        return true;
      eParentParameterType = ParameterList_atParameterType[eParentParameterType].eParentParameterType;
    }
    while ( eParentParameterType != -1 );
    eParameterType1 = ParameterList_atParameterType[eParameterType1].eParentParameterType;
    if ( eParameterType1 != -1 )
      continue;
    break;
  }
  return false;
}

// source: h/1/parameterlist.c:862  [anchor-hash]
struct ParameterType_s *__cdecl ParameterList_GetParameterType(int eParameterType)
{
  return &ParameterList_atParameterType[eParameterType];
}

// source: h/1/parameterlist.c:887  [anchor-hash]
struct ParameterList_s *__cdecl ParameterList_New(int nMaxParameters)
{
  struct ParameterList_s *result;

  result = (struct ParameterList_s *)Mem_AllocFn(sizeof(struct ParameterList_s) + sizeof(struct ParameterListItem_s) * nMaxParameters, 4);
  result->nParameters = 0;
  result->nMaxParameters = nMaxParameters;
  result->ptParameterListItem = (struct ParameterListItem_s *)&result[1];
  return result;
}

// source: h/1/parameterlist.c:932  [anchor-mhash]
struct ParameterList_s *__cdecl ParameterList_DeriveFromQTaskType(
        unsigned __int16 eQTaskType,
        int nMaxParameters)
{
  struct GetParameterListContext_t tGetParameterListContext; // [esp+4h] [ebp-4h] BYREF

  tGetParameterListContext.ptParameterList = nullptr;
  ((void (__cdecl *)(_DWORD, struct GetParameterListContext_t *))QTask_aatQTaskFinalEvent[ParameterList_eGetParameterListQTaskEvent][eQTaskType].pfHandler)(
    0,
    &tGetParameterListContext);
  return ParameterList_Derive(tGetParameterListContext.ptParameterList, nMaxParameters);
}

// source: h/1/parameterlist.c:953  [anchor-callee]
void __cdecl ParameterList_AddParameterArray(
        struct ParameterList_s *ptParameterList,
        unsigned int nParameterOffset,
        int eParameterType,
        char *zName,
        unsigned __int8 bParameterProperties,
        void *pxContext,
        unsigned int nElementSize,
        unsigned int nArraySize)
{
  unsigned int i; // edi
  struct ParameterNameNode_s *v10; // ecx
  char zTemp[256]; // [esp+8h] [ebp-100h] BYREF

  for ( i = 0; i < nArraySize; ++i )
  {
    if ( i )
      sprintf(zTemp, "%s%d", zName, i);
    else
      sprintf(zTemp, (char *const)&stru_6A4CDC.tDebugConsoleLineList.ptMiddle, zName);
    v10 = ParameterList_ptNameNodeList;
    /* Allocate native-width links and a separate owned string. */
    struct ParameterNameNode_s *ptNameNode = (struct ParameterNameNode_s *)Mem_AllocFn(sizeof(*ptNameNode), 4);
    ptNameNode->ptNext = v10;
    ptNameNode->pzName = (char *)Mem_AllocFn(strlen(zTemp) + 1, 1);
    ParameterList_ptNameNodeList = ptNameNode;
    strcpy(ptNameNode->pzName, zTemp);
    ParameterList_AddParameter(
      ptParameterList,
      nParameterOffset + nElementSize * i,
      eParameterType,
      ptNameNode->pzName,
      bParameterProperties,
      pxContext);
  }
}

// source: h/1/parameterlist.c:991  [anchor-hash]
int ParameterList_Open()
{
  int v0; // eax
  int v1; // eax
  int v2; // eax
  int v3; // eax
  int v4; // eax
  int result; // eax

  memset(ParameterList_atParameterEvent, 0, sizeof(ParameterList_atParameterEvent));
  memset(ParameterList_atParameterType, 0, sizeof(ParameterList_atParameterType));
  ParameterList_eGetParameterListQTaskEvent = QTask_NewQTaskEventFn(0, "GetParameterList");
  ParameterList_eUpdateInternalDataQTaskEvent = QTask_NewQTaskEventFn(0, "UpdateInternalData");
  ParameterList_tParameterScalarContextList.ptHead = (struct ParameterScalarContextNode_s *)&ParameterList_tParameterScalarContextList.ptMiddle;
  ParameterList_tParameterScalarContextList.ptTail = (struct ParameterScalarContextNode_s *)&ParameterList_tParameterScalarContextList;
  ParameterList_tParameterScalarContextList.ptMiddle = nullptr;
  v0 = 0;
  while ( ParameterList_atParameterEvent[v0].isUsed )
  {
    if ( ++v0 >= 16 )
    {
LABEL_4:
      LDebug_Error("Unable to allocate parameter event");
      abort();
    }
  }
  ParameterList_atParameterEvent[v0].isUsed = true;
  ParameterList_eQParameterPrintEvent = v0;
  v1 = 0;
  while ( ParameterList_atParameterEvent[v1].isUsed )
  {
    if ( ++v1 >= 16 )
      goto LABEL_4;
  }
  ParameterList_atParameterEvent[v1].isUsed = true;
  ParameterList_eQParameterParseEvent = v1;
  v2 = 0;
  while ( ParameterList_atParameterEvent[v2].isUsed )
  {
    if ( ++v2 >= 16 )
      goto LABEL_4;
  }
  ParameterList_atParameterEvent[v2].isUsed = true;
  ParameterList_eQParameterCopyEvent = v2;
  v3 = 0;
  while ( ParameterList_atParameterEvent[v3].isUsed )
  {
    if ( ++v3 >= 16 )
      goto LABEL_4;
  }
  ParameterList_atParameterEvent[v3].isUsed = true;
  ParameterList_eQParameterPasteEvent = v3;
  v4 = 0;
  while ( ParameterList_atParameterEvent[v4].isUsed )
  {
    if ( ++v4 >= 16 )
      goto LABEL_4;
  }
  ParameterList_atParameterEvent[v4].isUsed = true;
  ParameterList_eQParameterGetSizeEvent = v4;
  result = 0;
  while ( ParameterList_atParameterEvent[result].isUsed )
  {
    if ( ++result >= 16 )
      goto LABEL_4;
  }
  ParameterList_atParameterEvent[result].isUsed = true;
  ParameterList_eQParameterGetNumberOfArgumentsEvent = result;
  return result;
}

// source: h/1/parameterlist.c:1026  [anchor-hash]
void __cdecl ParameterList_Close()
{
  struct ParameterScalarContextNode_s *ptHead;
  struct ParameterScalarContextNode_s *i;
  struct ParameterNameNode_s *v4;
  struct ParameterNameNode_s *ptNext;
  int v7;
  int v8;
  int v9;
  int v10;
  int v11;

  ptHead = ParameterList_tParameterScalarContextList.ptHead;
  for ( i = ParameterList_tParameterScalarContextList.ptHead->ptNext; i; i = i->ptNext )
  {
    Node_Remove((void **)ptHead);
    Mem_DeAllocFn(ptHead);
    ptHead = i;
  }
  v4 = ParameterList_ptNameNodeList;
  while ( v4 )
  {
    ptNext = v4->ptNext;
    if ( v4->pzName )
      Mem_DeAllocFn(v4->pzName);
    Mem_DeAllocFn(v4);
    v4 = ptNext;
  }
  v7 = ParameterList_eQParameterParseEvent;
  v8 = ParameterList_eQParameterCopyEvent;
  ParameterList_atParameterEvent[ParameterList_eQParameterPrintEvent].isUsed = false;
  v9 = ParameterList_eQParameterPasteEvent;
  ParameterList_atParameterEvent[v7].isUsed = false;
  v10 = ParameterList_eQParameterGetSizeEvent;
  ParameterList_atParameterEvent[v8].isUsed = false;
  v11 = ParameterList_eQParameterGetNumberOfArgumentsEvent;
  ParameterList_atParameterEvent[v9].isUsed = false;
  ParameterList_eQParameterPrintEvent = -1;
  ParameterList_eQParameterParseEvent = -1;
  ParameterList_eQParameterCopyEvent = -1;
  ParameterList_eQParameterPasteEvent = -1;
  ParameterList_eQParameterGetSizeEvent = -1;
  ParameterList_eQParameterGetNumberOfArgumentsEvent = -1;
  LOWORD(v9) = ParameterList_eGetParameterListQTaskEvent;
  ParameterList_atParameterEvent[v10].isUsed = false;
  ParameterList_ptNameNodeList = nullptr;
  ParameterList_atParameterEvent[v11].isUsed = false;
  QTask_DeleteQTaskEvent(v9);
  QTask_DeleteQTaskEvent(ParameterList_eUpdateInternalDataQTaskEvent);
  ParameterList_eGetParameterListQTaskEvent = 512;
  ParameterList_eUpdateInternalDataQTaskEvent = 512;
}
