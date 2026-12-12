/* c/0/scriptcontrol.c -- decompiled from the retail exe; do not edit (see overrides/). */
#include "igi2.h"

struct ScriptControlStatementBlockNative_s {
  struct ScriptControlBlock_s tBlock;
  struct Node_s tChildren;
};

struct ScriptControlStatementNative_s {
  struct ScriptControlBlock_s tBlock;
  struct QExpression_s *ptExpression;
};

struct ScriptControlIfNative_s {
  struct ScriptControlBlock_s tBlock;
  struct QExpression_s *ptCondition;
  struct ScriptControlBlock_s *ptThenBlock;
  struct Node_s tElseIfList;
  struct ScriptControlBlock_s *ptElseBlock;
};

struct ScriptControlElseIfNative_s {
  struct ScriptControlBlock_s tBlock;
  struct QExpression_s *ptCondition;
  struct ScriptControlBlock_s *ptBlock;
};

static void ScriptControl_AddTail(struct Node_s *ptHead, struct Node_s *ptNode)
{
  ptNode->ptNext = nullptr;
  ptNode->ptPrev = ptHead->ptPrev;
  if ( ptHead->ptPrev )
    ptHead->ptPrev->ptNext = ptNode;
  else
    ptHead->ptNext = ptNode;
  ptHead->ptPrev = ptNode;
}

// source: c/0/scriptcontrol.c:33  [size]
int __cdecl ScriptControl_GetLinenumber(struct ParseContext_s *ptParseContext)
{
  return ptParseContext->ptInputStream->nLine + 1;
}

// source: c/0/scriptcontrol.c:50  [anchor-hash]
int __cdecl ScriptControl_GetKeywordId(struct ParseContext_s *ptParseContext)
{
  char *zToken; // eax

  zToken = ptParseContext->tToken.zToken;
  if ( !strcmp(zToken, "{") )
    return 1;
  if ( !strcmp(zToken, "}") )
    return 2;
  if ( !strcmp(zToken, "if") )
    return 3;
  if ( !strcmp(zToken, "else") )
    return 4;
  if ( !strcmp(zToken, "do") )
    return 5;
  if ( !strcmp(zToken, "while") )
    return 6;
  return strcmp(zToken, (char *)&off_688B78) != 0 ? 0 : 7;
}

// source: c/0/scriptcontrol.c:103  [anchor-strings]
enum bool __cdecl ScriptControl_ParseStatementBlock(
        struct ParseContext_s *ptParseContext,
        struct ScriptControlBlock_s **pptScriptControlBlock)
{
  #pragma pack(push, 1)
  union
  {
    struct { enum bool isOneStatement; };
    struct { char igi2_o1[4]; struct ScriptControlBlock_s *ptControlBlock; };
    struct { char igi2_o2[8]; struct QExpression_s *ptExpression; };
    char igi2_extent[12];
  } igi2_frame; // the original stack frame: every local at its own offset
  #pragma pack(pop)
  struct ScriptControlStatementBlockNative_s *v2; // edi
  int KeywordId; // eax
  struct ScriptControlStatementNative_s *v5; // eax
  struct QExpression_s *v6; // edx

  *pptScriptControlBlock = nullptr;
  v2 = (struct ScriptControlStatementBlockNative_s *)Mem_AllocFn(sizeof(*v2), 8);
  memset(v2, 0, sizeof(*v2));
  v2->tBlock.eBlockType = SCRIPTCONTROLBLOCK_TYPE_BLOCK;
  if ( ScriptControl_GetKeywordId(ptParseContext) != 1 )
  {
    igi2_frame.isOneStatement = true;
    while ( 1 )
    {
LABEL_6:
      KeywordId = ScriptControl_GetKeywordId(ptParseContext);
      if ( KeywordId )
      {
        if ( KeywordId == 2 )
        {
          if ( igi2_frame.isOneStatement )
          {
            Script_Error("Unexpected '}' in line %d", ptParseContext->ptInputStream->nLine + 1);
            ScriptControlBlock_Delete(&v2->tBlock);
            return false;
          }
          else
          {
            *pptScriptControlBlock = &v2->tBlock;
            return true;
          }
        }
        if ( ScriptControl_ParseControlBlock(ptParseContext, &igi2_frame.ptControlBlock) == false )
          goto LABEL_21;
        ScriptControl_AddTail(&v2->tChildren, (struct Node_s *)igi2_frame.ptControlBlock);
      }
      else
      {
        if ( !Expression_Parse(ptParseContext, &igi2_frame.ptExpression, 0, 0) )
        {
          if ( Script_isError )
            Script_Error("Script error: Aborting.\n");
          goto LABEL_21;
        }
        v5 = Mem_AllocFn(sizeof(*v5), 8);
        memset(v5, 0, sizeof(*v5));
        v6 = igi2_frame.ptExpression;
        v5->tBlock.eBlockType = SCRIPTCONTROLBLOCK_TYPE_STATEMENT;
        v5->ptExpression = v6;
        ScriptControl_AddTail(&v2->tChildren, (struct Node_s *)&v5->tBlock);
      }
      if ( igi2_frame.isOneStatement )
      {
        *pptScriptControlBlock = &v2->tBlock;
        return true;
      }
      if ( Token_GetToken(ptParseContext, &ptParseContext->tToken) == false )
      {
        Script_Error("Unexpected end of file.");
LABEL_21:
        ScriptControlBlock_Delete(&v2->tBlock);
        return false;
      }
    }
  }
  if ( Token_GetToken(ptParseContext, &ptParseContext->tToken) )
  {
    igi2_frame.isOneStatement = false;
    goto LABEL_6;
  }
  Script_Error("Unexpected end of file.");
  ScriptControlBlock_Delete(&v2->tBlock);
  return false;
}

// source: c/0/scriptcontrol.c:217  [anchor-strings]
enum bool __cdecl ScriptControl_ParseIfBlock(
        struct ParseContext_s *ptParseContext,
        struct ScriptControlBlock_s **pptScriptControlBlock)
{
  struct ScriptControlIfNative_s *v3;
  bool v4; // zf
  struct QToken_s *p_tToken; // eax
  struct ScriptControlElseIfNative_s *v6;

  v3 = Mem_AllocFn(sizeof(*v3), 8);
  memset(v3, 0, sizeof(*v3));
  v3->tBlock.eBlockType = SCRIPTCONTROLBLOCK_TYPE_IF;
  *pptScriptControlBlock = &v3->tBlock;
  if ( Token_GetToken(ptParseContext, &ptParseContext->tToken) == false )
    goto LABEL_21;
  if ( *ptParseContext->tToken.zToken != 40
    || Token_GetToken(ptParseContext, &ptParseContext->tToken) == false
    || !Expression_Parse(ptParseContext, &v3->ptCondition, 0, 0) )
  {
    goto LABEL_22;
  }
  if ( Token_GetToken(ptParseContext, &ptParseContext->tToken) == false )
    goto LABEL_21;
  if ( ScriptControl_ParseStatementBlock(ptParseContext, &v3->ptThenBlock) == false )
  {
LABEL_22:
    ScriptControlBlock_Delete(*pptScriptControlBlock);
    *pptScriptControlBlock = nullptr;
    return false;
  }
  if ( Token_GetToken(ptParseContext, &ptParseContext->tToken) == false )
    return true;
  v4 = ScriptControl_GetKeywordId(ptParseContext) == 4;
  p_tToken = &ptParseContext->tToken;
  if ( !v4 )
  {
LABEL_26:
    Token_PutToken(&ptParseContext->tToken, p_tToken);
    return true;
  }
  if ( Token_GetToken(ptParseContext, p_tToken) )
  {
    if ( ScriptControl_GetKeywordId(ptParseContext) == 3 )
    {
      if ( Token_GetToken(ptParseContext, &ptParseContext->tToken) )
      {
        while ( *ptParseContext->tToken.zToken == 40 )
        {
          v6 = Mem_AllocFn(sizeof(*v6), 8);
          memset(v6, 0, sizeof(*v6));
          v6->tBlock.eBlockType = (enum ScriptControlBlockType_e)3;
          ScriptControl_AddTail(&v3->tElseIfList, (struct Node_s *)&v6->tBlock);
          if ( !Expression_Build(ptParseContext, &v6->ptCondition, 0) )
            break;
          if ( Token_GetToken(ptParseContext, &ptParseContext->tToken) == false )
            goto LABEL_21;
          if ( ScriptControl_ParseStatementBlock(ptParseContext, &v6->ptBlock) == false )
            break;
          if ( Token_GetToken(ptParseContext, &ptParseContext->tToken) == false )
            return true;
          v4 = ScriptControl_GetKeywordId(ptParseContext) == 4;
          p_tToken = &ptParseContext->tToken;
          if ( !v4 )
            goto LABEL_26;
          if ( Token_GetToken(ptParseContext, p_tToken) == false )
            goto LABEL_21;
          if ( ScriptControl_GetKeywordId(ptParseContext) != 3 )
            goto LABEL_23;
          if ( Token_GetToken(ptParseContext, &ptParseContext->tToken) == false )
            goto LABEL_21;
        }
        goto LABEL_22;
      }
LABEL_21:
      Script_Error("Unexpected end of file.");
      goto LABEL_22;
    }
LABEL_23:
    if ( ScriptControl_ParseStatementBlock(ptParseContext, &v3->ptElseBlock) == false )
      goto LABEL_22;
    return true;
  }
  else
  {
    Script_Error("Unexpected end of file.");
    return true;
  }
}

// source: c/0/scriptcontrol.c:397  [anchor-caller]
enum bool __cdecl ScriptControl_ParseWhileBlock(
        struct ParseContext_s *ptParseContext,
        struct ScriptControlBlock_s **pptScriptControlBlock)
{
  void *v2; // esi

  v2 = Mem_AllocFn(20, 4);
  *(_DWORD *)v2 = 0;
  *((_DWORD *)v2 + 1) = 0;
  *((_DWORD *)v2 + 2) = 0;
  *((_DWORD *)v2 + 3) = 0;
  *((_DWORD *)v2 + 4) = 0;
  *((_DWORD *)v2 + 1) = 0;
  *(_DWORD *)v2 = 0;
  *((_DWORD *)v2 + 2) = 4;
  *pptScriptControlBlock = (struct ScriptControlBlock_s *)v2;
  return Token_GetToken(ptParseContext, &ptParseContext->tToken)
      && *ptParseContext->tToken.zToken == 40
      && Token_GetToken(ptParseContext, &ptParseContext->tToken)
      && Expression_Parse(ptParseContext, (struct QExpression_s **)v2 + 3, 0, 0)
      && Token_GetToken(ptParseContext, &ptParseContext->tToken)
      && ScriptControl_ParseStatementBlock(ptParseContext, (struct ScriptControlBlock_s **)v2 + 4);
}

// source: c/0/scriptcontrol.c:462  [anchor-strings]
enum bool __cdecl ScriptControl_ParseControlBlock(
        struct ParseContext_s *ptParseContext,
        struct ScriptControlBlock_s **pptScriptControlBlock)
{
  enum bool result; // eax

  switch ( ScriptControl_GetKeywordId(ptParseContext) )
  {
    case 1:
      result = ScriptControl_ParseStatementBlock(ptParseContext, pptScriptControlBlock);
      break;
    case 3:
      result = ScriptControl_ParseIfBlock(ptParseContext, pptScriptControlBlock);
      break;
    case 4:
      Script_Error("'else' without matching 'if' in line %d", ptParseContext->ptInputStream->nLine + 1);
      result = false;
      break;
    case 6:
      result = ScriptControl_ParseWhileBlock(ptParseContext, pptScriptControlBlock);
      break;
    default:
      Script_Error("Syntax error in line %d", ptParseContext->ptInputStream->nLine + 1);
      result = false;
      break;
  }
  return result;
}

// source: c/0/scriptcontrol.c:499  [anchor-callee]
void __cdecl ScriptControlBlock_Delete(struct ScriptControlBlock_s *ptScriptControlBlock)
{
  struct ScriptControlBlock_s *ptNext; // eax
  struct ScriptControlBlock_s *i; // esi
  struct ScriptControlBlock_s *v3; // eax
  int v4; // esi
  enum ScriptControlBlockType_e eBlockType; // esi
  _DWORD *v6; // ebx
  int v7; // esi

  if ( ptScriptControlBlock )
  {
    switch ( ptScriptControlBlock->eBlockType )
    {
      case SCRIPTCONTROLBLOCK_TYPE_BLOCK:
        ptNext = (struct ScriptControlBlock_s *)((struct ScriptControlStatementBlockNative_s *)ptScriptControlBlock)->tChildren.ptNext;
        while ( ptNext )
        {
          i = ptNext->ptNext;
          ScriptControlBlock_Delete(ptNext);
          ptNext = i;
        }
        Mem_DeAllocFn(ptScriptControlBlock);
        return;
      case SCRIPTCONTROLBLOCK_TYPE_IF:
      {
        struct ScriptControlIfNative_s *ptIf = (struct ScriptControlIfNative_s *)ptScriptControlBlock;
        struct Node_s *ptNode = ptIf->tElseIfList.ptNext;
        if ( ptIf->ptCondition )
          Expression_Delete(ptIf->ptCondition);
        ScriptControlBlock_Delete(ptIf->ptThenBlock);
        while ( ptNode )
        {
          struct ScriptControlElseIfNative_s *ptElseIf = (struct ScriptControlElseIfNative_s *)ptNode;
          ptNode = ptNode->ptNext;
          Expression_Delete(ptElseIf->ptCondition);
          ScriptControlBlock_Delete(ptElseIf->ptBlock);
          Mem_DeAllocFn(ptElseIf);
        }
        ScriptControlBlock_Delete(ptIf->ptElseBlock);
        Mem_DeAllocFn(ptIf);
        return;
      }
      case SCRIPTCONTROLBLOCK_TYPE_WHILE:
      case SCRIPTCONTROLBLOCK_TYPE_DOWHILE:
        Expression_Delete((struct QExpression_s *)ptScriptControlBlock[1].ptNext);
        ScriptControlBlock_Delete(ptScriptControlBlock[1].ptPrev);
        Mem_DeAllocFn(ptScriptControlBlock);
        return;
      case SCRIPTCONTROLBLOCK_TYPE_FOR:
        if ( ptScriptControlBlock[1].ptNext )
          Expression_Delete((struct QExpression_s *)ptScriptControlBlock[1].ptNext);
        if ( ptScriptControlBlock[1].ptPrev )
          Expression_Delete((struct QExpression_s *)ptScriptControlBlock[1].ptPrev);
        ScriptControlBlock_Delete(ptScriptControlBlock[2].ptNext);
        if ( ptScriptControlBlock[1].eBlockType )
          Expression_Delete((struct QExpression_s *)ptScriptControlBlock[1].eBlockType);
        Mem_DeAllocFn(ptScriptControlBlock);
        return;
      case SCRIPTCONTROLBLOCK_TYPE_STATEMENT:
        Expression_Delete(((struct ScriptControlStatementNative_s *)ptScriptControlBlock)->ptExpression);
        Mem_DeAllocFn(ptScriptControlBlock);
        return;
      default:
        LDebug_Error("Unknown block type.");
        abort();
    }
  }
}

// source: c/0/scriptcontrol.c:626  [anchor-refs]
void __cdecl ScriptControlBlock_Execute(struct ScriptControlBlock_s *ptScriptControlBlock)
{
  struct ScriptControlBlock_s *ptPrev; // edi
  unsigned __int32 v2; // eax
  _DWORD *eBlockType; // ebx
  _DWORD *v4; // esi
  struct QExpression_s *v5; // edi
  struct ScriptControlBlock_s *ptNext; // edi
  struct ScriptControlBlock_s *i; // esi
  struct QExpression_s *j; // eax

ScriptControlBlock_Execute:
  ptPrev = ptScriptControlBlock;
  v2 = ptScriptControlBlock->eBlockType - 1;
  while ( 2 )
  {
    switch ( v2 )
    {
      case 0u:
        ptNext = (struct ScriptControlBlock_s *)((struct ScriptControlStatementBlockNative_s *)ptPrev)->tChildren.ptNext;
        while ( ptNext )
        {
          i = ptNext->ptNext;
          ScriptControlBlock_Execute(ptNext);
          ptNext = i;
        }
        return;
      case 1u:
      {
        struct ScriptControlIfNative_s *ptIf = (struct ScriptControlIfNative_s *)ptPrev;
        struct Node_s *ptNode;
        if ( Expression_EvalInt(ptIf->ptCondition) )
        {
          ScriptControlBlock_Execute(ptIf->ptThenBlock);
          return;
        }
        for ( ptNode = ptIf->tElseIfList.ptNext; ptNode; ptNode = ptNode->ptNext )
        {
          struct ScriptControlElseIfNative_s *ptElseIf = (struct ScriptControlElseIfNative_s *)ptNode;
          if ( Expression_EvalInt(ptElseIf->ptCondition) )
          {
            ScriptControlBlock_Execute(ptElseIf->ptBlock);
            return;
          }
        }
        ScriptControlBlock_Execute(ptIf->ptElseBlock);
        return;
      }
      case 3u:
        while ( Expression_EvalInt((struct QExpression_s *)ptPrev[1].ptNext) )
          ScriptControlBlock_Execute(ptPrev[1].ptPrev);
        return;
      case 4u:
        do
          ScriptControlBlock_Execute(ptPrev[1].ptPrev);
        while ( Expression_EvalInt((struct QExpression_s *)ptPrev[1].ptNext) );
        return;
      case 5u:
        for ( j = (struct QExpression_s *)ptPrev[1].ptNext; ; j = (struct QExpression_s *)ptPrev[1].eBlockType )
        {
          if ( j )
            Expression_EvalInt(j);
          if ( ptPrev[1].ptPrev && !Expression_EvalInt((struct QExpression_s *)ptPrev[1].ptPrev) )
            break;
          ScriptControlBlock_Execute(ptPrev[2].ptNext);
        }
        return;
      case 6u:
        v5 = (struct QExpression_s *)ptPrev[1].ptNext;
        if ( v5 )
          Expression_EvalInt(v5);
        return;
      case 7u:
        Expression_EvalInt(((struct ScriptControlStatementNative_s *)ptPrev)->ptExpression);
        return;
      default:
        LDebug_Error("Unknown block type.");
        abort();
    }
  }
}
