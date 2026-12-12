import re

def fix_netmanager():
    path = "src/j/0/network/netmanager.c"
    with open(path, "r", encoding="utf-8") as f:
        content = f.read()

    # 1. Fix NetManager_IsBuffering ... NetManager_ClearBuffer
    old_buffering = """// source: j/0/network/netmanager.c:602  [size]
enum bool __cdecl NetManager_IsBuffering()
{
  return *((_DWORD *)&Flow_ptFlow->ptNetManagerQTask[31].tQTaskChildren.ptTail
         + (int)Flow_ptFlow->ptNetManagerQTask[32].tQTaskChildren.ptTail);
}

// source: j/0/network/netmanager.c:631  [size]
void __cdecl NetManager_PushBufferingState(enum bool isBuffering, char *zDesc)
{
  struct QTask_s *ptNetManagerQTask; // eax
  int v3; // ecx

  ptNetManagerQTask = Flow_ptFlow->ptNetManagerQTask;
  v3 = (int)&ptNetManagerQTask[32].tQTaskChildren.ptTail->ptNext + 1;
  ptNetManagerQTask[32].tQTaskChildren.ptTail = (struct QTask_s *)v3;
  *((_DWORD *)&ptNetManagerQTask[31].tQTaskChildren.ptTail + v3) = isBuffering;
}

// source: j/0/network/netmanager.c:658  [size]
void __cdecl NetManager_PopBufferingState(char *zDesc)
{
  --Flow_ptFlow->ptNetManagerQTask[32].tQTaskChildren.ptTail;
}

// source: j/0/network/netmanager.c:683  [size]
enum bool __cdecl NetManager_IsBufferStateEmpty()
{
  return Flow_ptFlow->ptNetManagerQTask[32].tQTaskChildren.ptTail == (struct QTask_s *)-1;
}

// source: j/0/network/netmanager.c:702  [anchor-strings]
void __cdecl NetManager_LogBufferState(char *zDesc)
{
  struct QTask_s *ptNetManagerQTask; // eax
  struct QTask_s *ptTail; // edx
  char zTemp[256]; // [esp+4h] [ebp-100h] BYREF

  ptNetManagerQTask = Flow_ptFlow->ptNetManagerQTask;
  ptTail = ptNetManagerQTask[32].tQTaskChildren.ptTail;
  if ( *((_DWORD *)&ptNetManagerQTask[31].tQTaskChildren.ptTail + (_DWORD)ptTail) )
    _snprintf(zTemp, 0xFFu, "[%s]: Buffering state TRUE. [l=%d]\\n", zDesc, ptTail);
  else
    _snprintf(zTemp, 0xFFu, "[%s]: Buffering state FALSE. [l=%d]\\n", zDesc, ptNetManagerQTask[32].tQTaskChildren.ptTail);
  NetManager_LogMessage(zTemp);
}

// source: j/0/network/netmanager.c:734  [anchor-strings]
void __cdecl NetManager_ClearBuffer()
{
  struct QTask_s *ptMiddle; // eax
  char *v1; // ecx
  char Buffer[256]; // [esp+0h] [ebp-100h] BYREF

  ptMiddle = Flow_ptFlow->ptNetManagerQTask[31].tQTaskChildren.ptMiddle;
  v1 = *(char **)&ptMiddle->eQTaskType;
  *(_DWORD *)&ptMiddle->eQTaskType = 0;
  if ( (int)v1 > 0 )
  {
    _snprintf(Buffer, 0xFFu, "ClearBuffer: Deleted %s packet(s) in receive buffer\\n", v1);
    NetManager_LogMessage(Buffer);
  }
}"""

    new_buffering = """// source: j/0/network/netmanager.c:602  [size]
enum bool __cdecl NetManager_IsBuffering()
{
  struct NetManager_s *ptNetManager = (struct NetManager_s *)Flow_ptFlow->ptNetManagerQTask;
  if ( !ptNetManager || ptNetManager->nBufferStateIndex < 0 || ptNetManager->nBufferStateIndex >= 10 )
    return false;
  return ptNetManager->aBufferState[ptNetManager->nBufferStateIndex];
}

// source: j/0/network/netmanager.c:631  [size]
void __cdecl NetManager_PushBufferingState(enum bool isBuffering, char *zDesc)
{
  struct NetManager_s *ptNetManager = (struct NetManager_s *)Flow_ptFlow->ptNetManagerQTask;
  if ( ptNetManager && ptNetManager->nBufferStateIndex < 9 )
  {
    ++ptNetManager->nBufferStateIndex;
    ptNetManager->aBufferState[ptNetManager->nBufferStateIndex] = isBuffering;
  }
}

// source: j/0/network/netmanager.c:658  [size]
void __cdecl NetManager_PopBufferingState(char *zDesc)
{
  struct NetManager_s *ptNetManager = (struct NetManager_s *)Flow_ptFlow->ptNetManagerQTask;
  if ( ptNetManager && ptNetManager->nBufferStateIndex >= 0 )
  {
    --ptNetManager->nBufferStateIndex;
  }
}

// source: j/0/network/netmanager.c:683  [size]
enum bool __cdecl NetManager_IsBufferStateEmpty()
{
  struct NetManager_s *ptNetManager = (struct NetManager_s *)Flow_ptFlow->ptNetManagerQTask;
  return !ptNetManager || ptNetManager->nBufferStateIndex == -1;
}

// source: j/0/network/netmanager.c:702  [anchor-strings]
void __cdecl NetManager_LogBufferState(char *zDesc)
{
  struct NetManager_s *ptNetManager;
  int ptTail;
  char zTemp[256];

  ptNetManager = (struct NetManager_s *)Flow_ptFlow->ptNetManagerQTask;
  if ( !ptNetManager )
    return;
  ptTail = ptNetManager->nBufferStateIndex;
  if ( ptTail >= 0 && ptTail < 10 && ptNetManager->aBufferState[ptTail] )
    _snprintf(zTemp, 0xFFu, "[%s]: Buffering state TRUE. [l=%d]\\n", zDesc, ptTail);
  else
    _snprintf(zTemp, 0xFFu, "[%s]: Buffering state FALSE. [l=%d]\\n", zDesc, ptTail);
  NetManager_LogMessage(zTemp);
}

// source: j/0/network/netmanager.c:734  [anchor-strings]
void __cdecl NetManager_ClearBuffer()
{
  struct NetManager_s *ptNetManager;
  int v1;
  char Buffer[256];

  ptNetManager = (struct NetManager_s *)Flow_ptFlow->ptNetManagerQTask;
  if ( ptNetManager && ptNetManager->ptReceiveVector )
  {
    v1 = ptNetManager->ptReceiveVector->nSize;
    ptNetManager->ptReceiveVector->nSize = 0;
    if ( v1 > 0 )
    {
      _snprintf(Buffer, 0xFFu, "ClearBuffer: Deleted %d packet(s) in receive buffer\\n", v1);
      NetManager_LogMessage(Buffer);
    }
  }
}"""

    if old_buffering in content:
        content = content.replace(old_buffering, new_buffering)
        print("Replaced buffering functions successfully")
    else:
        print("Warning: old_buffering not found verbatim")

    # 2. Fix NetManager_SetLocalPingCB
    old_ping = """// source: j/0/network/netmanager.c:1101  [size]
void __cdecl NetManager_SetLocalPingCB(void (__cdecl *pfLocalPing)(int, int, int, int))
{
  Flow_ptFlow->ptNetManagerQTask[36].ptNext = (struct QTask_s *)pfLocalPing;
}"""

    new_ping = """// source: j/0/network/netmanager.c:1101  [size]
void __cdecl NetManager_SetLocalPingCB(void (__cdecl *pfLocalPing)(int, int, int, int))
{
  struct NetManager_s *ptNetManager = (struct NetManager_s *)Flow_ptFlow->ptNetManagerQTask;
  if ( ptNetManager )
    ptNetManager->pfLocalPing = pfLocalPing;
}"""

    if old_ping in content:
        content = content.replace(old_ping, new_ping)
        print("Replaced NetManager_SetLocalPingCB successfully")
    else:
        print("Warning: old_ping not found verbatim")

    # 3. Fix NetManager_CreateHandler
    # Find start and end of NetManager_CreateHandler
    start_tag = "// source: j/0/network/netmanager.c:4447  [anchor-strings]\nvoid __cdecl NetManager_CreateHandler(struct QTask_s *ptQTask, void *pxContext)"
    end_tag = "QTaskList_Register(Flow_ptDrawInterpolateQTaskList, (struct QTaskList_s *)v2);\n}"

    new_create_handler = """// source: j/0/network/netmanager.c:4447  [anchor-strings]
void __cdecl NetManager_CreateHandler(struct QTask_s *ptQTask, void *pxContext)
{
  struct NetManager_s *ptNetManager;
  struct QObjectVector_s *v3;
  DWORD PerformanceCounter;
  int v8;
  int v10;
  int v16;
  struct Node_s *v12;
  int v13;
  struct Node_s *ptHead;
  struct Node_s *ptNext;

  ptNetManager = (struct NetManager_s *)ptQTask;
  ptNetManager->isTrigAlways = false;
  NetManager_LogTimeAndVersion();
  Network_StartSockLib();

  v3 = (struct QObjectVector_s *)Mem_AllocFn(sizeof(struct QObjectVector_s), 4);
  v3->nSize = 0;
  v3->nAllocated = 0;
  v3->papxElement = nullptr;
  v3->tMemPool.nBlocks = 0;
  v3->tMemPool.nAllocatedBlocks = 0;
  v3->tMemPool.tMemPoolFreeList.ptHead = nullptr;
  v3->tMemPool.tMemPoolSegmentList.ptHead = nullptr;
  v3->isStrictOrder = true;
  v3->nReallocSize = 3;
  v3->nElementSize = 8200;
  v3->tMemPool.nAlignment = 4;
  v3->tMemPool.nBlockSize = 8200;
  v3->tMemPool.nReAllocBlocks = 3;
  MemPool_ReAlloc(&v3->tMemPool, 0xAu);
  QObjectVector_Realloc(v3, 0xAu);

  ptNetManager->ptReceiveVector = v3;
  ptNetManager->pfLocalPing = nullptr;
  ptNetManager->pxServerInterface = nullptr;
  ptNetManager->pxClientInterface = nullptr;
  ptNetManager->eLocalNetworkID = -1;
  ptNetManager->eSpectateNetworkID = -1;
  ptNetManager->nBufferStateIndex = -1;

  if ( Timer_isPerformanceCounter )
    PerformanceCounter = Timer_GetPerformanceCounter();
  else
    PerformanceCounter = GetTickCount();

  ptNetManager->nRoundStartTime = PerformanceCounter - Timer_nStartTime;

  QTask_NewFn(&ptNetManager->tQTask, MapControl_eQTaskType, (void **)&ptQTask);
  Network_ClearNetworkStats();

  for ( v8 = 0; v8 < 30; ++v8 )
  {
    ptNetManager->tReceiveCounters.tCounters[v8].eGameMessage = (unsigned long)-1;
    ptNetManager->tReceiveCounters.tCounters[v8].nCounter = 0;
    ptNetManager->tReceiveCounters.tCounters[v8].nBytes = 0;
  }
  strncpy(ptNetManager->tReceiveCounters.zName, "RECEIVE", sizeof(ptNetManager->tReceiveCounters.zName));
  ptNetManager->tReceiveCounters.nStartTime = 0;
  ptNetManager->tReceiveCounters.nPeriod = 100000;

  ptNetManager->nClientConnectCheckTimer = 0;
  ptNetManager->nTrafficControlTimer = 0;

  for ( v10 = 0; v10 < 30; ++v10 )
  {
    ptNetManager->tSendCounters.tCounters[v10].eGameMessage = (unsigned long)-1;
    ptNetManager->tSendCounters.tCounters[v10].nCounter = 0;
    ptNetManager->tSendCounters.tCounters[v10].nBytes = 0;
  }
  strncpy(ptNetManager->tSendCounters.zName, "SEND", sizeof(ptNetManager->tSendCounters.zName));
  ptNetManager->tSendCounters.nStartTime = 0;
  ptNetManager->tSendCounters.nPeriod = 100000;

  ptNetManager->ptGameItemServer = (struct QTask_s *)QTask_NewFn(&ptNetManager->tQTask, NetworkGameItem_eQTaskType, nullptr);

  ptNetManager->tServerGameSettings.nNumPlayers = 0;
  ptNetManager->tServerGameSettings.nNumLoadingPlayers = 0;

  if ( AppContext_tAppContext.isDrawingDisabled || AppContext_tAppContext.isServer )
  {
    v12 = (struct Node_s *)Mem_AllocFn(2 * sizeof(struct Node_s), 4);
    v13 = Game_iMissionID;
    v12[0].ptNext = nullptr;
    v12[0].ptPrev = nullptr;
    v12[1].ptNext = (struct Node_s *)(uintptr_t)v13;
    ptHead = Mission_tMissions.ptHead;
    ptNext = Mission_tMissions.ptHead->ptNext;
    if ( Mission_tMissions.ptHead->ptNext )
    {
      while ( ptHead[1].ptNext != (struct Node_s *)(uintptr_t)v13 )
      {
        ptHead = ptNext;
        ptNext = ptNext->ptNext;
        if ( !ptNext )
          goto LABEL_13;
      }
    }
    else
    {
LABEL_13:
      ptHead = nullptr;
    }
    v12[1].ptPrev = ptHead;
    List_AddTail(v12, (intptr_t)&NetManager_tActiveMapList);
  }

  QTask_NewFn(&ptNetManager->tQTask, RadioCom_eQTaskType, (void **)&ptQTask);
  QTask_NewFn(&ptNetManager->tQTask, Netshop_eQTaskType, (void **)&ptQTask);
  QTask_NewFn(&ptNetManager->tQTask, TeamManager_eQTaskType, (void **)&ptQTask);

  for ( v16 = 0; v16 < 8; ++v16 )
  {
    ptNetManager->tServerGameSettings.anObjectiveWinTeam[v16] = -1;
    ptNetManager->tServerGameSettings.anObjectiveWhoDidIt[v16] = -1;
  }

  ptNetManager->nClientConnectWarn = 0;
  ptNetManager->isGameStarted = 0;
  ptNetManager->isSynchronized = 0;
  ptNetManager->isForceSpawnMode = 0;
  ptNetManager->isUpdateSettings = 0;
  ptNetManager->isFirstRound = 0;

  QTask_NewFn(&ptNetManager->tQTask, SpyBrowser_eQTaskType, nullptr);
  QTaskList_Register(Flow_ptDrawInterpolateQTaskList, (struct QTaskList_s *)ptNetManager);
}"""

    idx_start = content.find(start_tag)
    idx_end = content.find(end_tag, idx_start)
    if idx_start != -1 and idx_end != -1:
        content = content[:idx_start] + new_create_handler + content[idx_end + len(end_tag):]
        print("Replaced NetManager_CreateHandler successfully")
    else:
        print(f"Warning: NetManager_CreateHandler start={idx_start}, end={idx_end}")

    # 4. Fix NetManager_Open registration size
    old_reg = 'NetManager_eQTaskType = QTask_NewQTaskType("NetManager", 1452, BaseQTaskType, 0, 0);'
    new_reg = """#if defined(__ANDROID__) || defined(ANDROID)
  NetManager_eQTaskType = QTask_NewQTaskType("NetManager", sizeof(struct NetManager_s), BaseQTaskType, 0, 0);
#else
  NetManager_eQTaskType = QTask_NewQTaskType("NetManager", 1452, BaseQTaskType, 0, 0);
#endif"""
    if old_reg in content:
        content = content.replace(old_reg, new_reg)
        print("Replaced NetManager_eQTaskType registration successfully")
    else:
        print("Warning: NetManager_eQTaskType registration not found verbatim")

    with open(path, "w", encoding="utf-8") as f:
        f.write(content)


def fix_flow():
    path = "src/j/0/flow.c"
    with open(path, "r", encoding="utf-8") as f:
        content = f.read()

    # 1. Fix Flow_CreateHandler buffering push
    old_flow_push = """  v16 = QTask_NewFn(&v15->tQTask, NetManager_eQTaskType, nullptr);
  v17 = Flow_ptFlow;
  Flow_ptFlow->ptNetManagerQTask = v16;
  v18 = (int)&v16[32].tQTaskChildren.ptTail->ptNext + 1;
  v16[32].tQTaskChildren.ptTail = (struct QTask_s *)v18;
  *((_DWORD *)&v16[31].tQTaskChildren.ptTail + v18) = 0;
  QTask_NewFn(&v17->tQTask, SoundSys_eSystemControlQTaskType, nullptr);"""

    new_flow_push = """  v16 = QTask_NewFn(&v15->tQTask, NetManager_eQTaskType, nullptr);
  v17 = Flow_ptFlow;
  Flow_ptFlow->ptNetManagerQTask = v16;
  NetManager_PushBufferingState(false, "Flow_CreateHandler");
  QTask_NewFn(&v17->tQTask, SoundSys_eSystemControlQTaskType, nullptr);"""

    if old_flow_push in content:
        content = content.replace(old_flow_push, new_flow_push)
        print("Replaced Flow_CreateHandler buffering push successfully")
    else:
        print("Warning: old_flow_push not found verbatim")

    # 2. Unpack igi2_frame in Flow_RunHandler
    old_frame = """void __cdecl Flow_RunHandler(struct QTask_s *ptQTask)
{
  #pragma pack(push, 1)
  union
  {
    struct { char *v91; };
    struct { char *v92; };
    struct { char *v93; };
    struct { char *v94; };
    struct { char *v95; };
    struct { char *v96; };
    struct { char *v97; };
    struct { char *v98; };
    struct { char *v99; };
    struct { char igi2_o9[16]; int v100; };
    struct { char igi2_o10[16]; BOOL v101; };
    struct { char igi2_o11[20]; struct QTask_s ptParent; };
    struct { char igi2_o12[73]; char v103; };
    struct { char igi2_o13[76]; char zText[256]; };
    char igi2_extent[332];
  } igi2_frame; // the original stack frame: every local at its own offset
  #pragma pack(pop)"""

    new_frame = """void __cdecl Flow_RunHandler(struct QTask_s *ptQTask)
{
  struct
  {
    char *v91;
    char *v92;
    char *v93;
    char *v94;
    char *v95;
    char *v96;
    char *v97;
    char *v98;
    char *v99;
    int v100;
    BOOL v101;
    struct QTask_s ptParent;
    char v103;
    char zText[256];
  } igi2_frame;"""

    if old_frame in content:
        content = content.replace(old_frame, new_frame)
        print("Replaced Flow_RunHandler igi2_frame union with struct successfully")
    else:
        print("Warning: old_frame in flow.c not found verbatim")

    with open(path, "w", encoding="utf-8") as f:
        f.write(content)

if __name__ == "__main__":
    fix_netmanager()
    fix_flow()
