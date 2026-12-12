/* h/1/serializeqtaskref.c -- decompiled from the retail exe; cleaned up for 64-bit portability. */
#include "igi2.h"

// source: h/1/serializeqtaskref.c:39  [anchor-caller]
void __cdecl SerializeQTaskRef_ParameterPrintHandler(void *pxData, void *pxContext)
{
  struct ParameterPrintContext_s *ptPrintContext = (struct ParameterPrintContext_s *)pxContext;
  struct QReference_s *ptRef = *(struct QReference_s **)pxData;

  if ( ptRef && ptRef->pxObject )
  {
    struct QTask_s *v2 = (struct QTask_s *)ptRef->pxObject;
    while ( 2 )
    {
      int v3 = 0;
      while ( 1 )
      {
        struct QReference_s *v4 = Level_atLevelQTaskID[v3];
        if ( v4 && v4->pxObject == v2 )
          break;
        if ( ++v3 >= 4096 )
          goto LABEL_10;
      }
      if ( v3 < 0 )
      {
LABEL_10:
        v2 = v2->ptParent;
        if ( v2 )
          continue;
        goto LABEL_11;
      }
      break;
    }
    if ( !v2 )
      goto LABEL_11;
    Serialize_PrintQTaskHierarchy(
      ptPrintContext->zBuffer,
      ptPrintContext->nBufferSize,
      v2,
      (struct QTask_s *)ptRef->pxObject);
  }
  else
  {
LABEL_11:
    strcat(ptPrintContext->zBuffer, "-1");
  }
}

// source: h/1/serializeqtaskref.c:81  [anchor-mhash]
void __cdecl SerializeQTaskRef_ParameterParseHandler(void *pxData, void *pxContext)
{
  struct QReference_s **pptQTaskRef = (struct QReference_s **)pxData;
  if ( *pptQTaskRef )
  {
    QReference_Delete(*pptQTaskRef, &QTask_tQTaskRefPool);
    *pptQTaskRef = nullptr;
  }
  struct ParameterParseContext_s *ptParseContext = (struct ParameterParseContext_s *)pxContext;
  struct ArgList_s *v4 = ptParseContext->ptArgumentList;
  int v5 = ptParseContext->iArg;
  void *v6;
  if ( v4->isQVM )
  {
    void *val = nullptr;
    QVM_EvalArg(&val, 4, v4, v5, 1);
    v6 = val;
  }
  else
  {
    v6 = (void *)Expression_EvalInt(v4->aptExpression[v5]);
  }
  if ( (intptr_t)v6 < 0 )
  {
    ++ptParseContext->iArg;
  }
  else
  {
    struct ArgList_s *v7 = ptParseContext->ptArgumentList;
    struct QTask_s *TaskFromArgList = Serialize_GetTaskFromArgList(v7, &ptParseContext->iArg);
    if ( TaskFromArgList )
    {
      int v9 = ptParseContext->iArg++;
      int v10 = Script_EvalArgInt(v7, v9);
      struct QTask_s *ChildTaskFromArgList = Serialize_GetChildTaskFromArgList(v7, TaskFromArgList, v10, &ptParseContext->iArg);
      if ( ChildTaskFromArgList )
        *pptQTaskRef = QTask_NewQTaskRef(ChildTaskFromArgList);
    }
  }
}

// source: h/1/serializeqtaskref.c:125  [size]
int __cdecl SerializeQTaskRef_GetParameterType()
{
  return SerializeQTaskRef_eParameterType;
}

// source: h/1/serializeqtaskref.c:138  [anchor-strings]
void __cdecl SerializeQTaskRef_Open()
{
  int v0; // esi

  v0 = ParameterList_NewParameterType("SerializeQTaskRef", -1);
  SerializeQTaskRef_eParameterType = v0;
  ParameterList_LinkParameterEventHandler(
    v0,
    ParameterList_eQParameterPrintEvent,
    SerializeQTaskRef_ParameterPrintHandler);
  ParameterList_LinkParameterEventHandler(
    v0,
    ParameterList_eQParameterParseEvent,
    SerializeQTaskRef_ParameterParseHandler);
}

// source: h/1/serializeqtaskref.c:153  [size]
void __cdecl SerializeQTaskRef_Close()
{
  ParameterList_atParameterType[SerializeQTaskRef_eParameterType].isUsed = false;
}
