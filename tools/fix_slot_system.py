import re

def fix_slotcategory():
    path = "src/j/0/menusystem/slotcategory.c"
    with open(path, "r", encoding="utf-8") as f:
        content = f.read()

    # 1. Fix SlotCategory_CreateHandler
    old_handler = """void __cdecl SlotCategory_CreateHandler(struct QTask_s *ptQTask, void *pxContext)
{
  ptQTask[1].ptNext = *((struct QTask_s **)pxContext + 8);
  *(_DWORD *)&ptQTask[2].eQTaskType = *((_DWORD *)pxContext + 9);
  ptQTask[3].ptNext = *((struct QTask_s **)pxContext + 10);
  ptQTask[3].ptPrev = *((struct QTask_s **)pxContext + 11);
  strncpy((char *)&ptQTask[1].ptPrev, (char *)pxContext, 0x20u);
  *(_DWORD *)&ptQTask[1].eQTaskType = -1;
  ptQTask[2].ptNext = (struct QTask_s *)-1;
  ptQTask[2].ptPrev = (struct QTask_s *)-1;
  ptQTask[2].tQTaskChildren.ptHead = (struct QTask_s *)-1;
  ptQTask[2].tQTaskChildren.ptMiddle = (struct QTask_s *)-1;
  ptQTask[2].tQTaskChildren.ptTail = (struct QTask_s *)-1;
  ptQTask[2].tQTaskRefList.ptHead = (struct QReference_s *)-1;
  ptQTask[2].tQTaskRefList.ptMiddle = (struct QReference_s *)-1;
  ptQTask[2].tQTaskRefList.ptTail = (struct QReference_s *)-1;
  ptQTask[2].ptParent = (struct QTask_s *)-1;
}"""

    new_handler = """void __cdecl SlotCategory_CreateHandler(struct QTask_s *ptQTask, void *pxContext)
{
  struct SlotCategory_s *ptCategory = (struct SlotCategory_s *)ptQTask;
  struct SlotCategoryCreateContext_s *ptCtx = (struct SlotCategoryCreateContext_s *)pxContext;
  int i;

  if ( ptCtx )
  {
    ptCategory->nCategory = ptCtx->nCategory;
    strncpy(ptCategory->zName, ptCtx->zName, sizeof(ptCategory->zName));
    ptCategory->zName[sizeof(ptCategory->zName) - 1] = '\\0';
    ptCategory->pfItemClicked = ptCtx->pfItemClicked;
    ptCategory->pfItemEnabled = ptCtx->pfItemEnabled;
    ptCategory->pfItemText = ptCtx->pfItemText;
  }
  else
  {
    ptCategory->nCategory = 0;
    ptCategory->zName[0] = '\\0';
    ptCategory->pfItemClicked = nullptr;
    ptCategory->pfItemEnabled = nullptr;
    ptCategory->pfItemText = nullptr;
  }

  for ( i = 0; i < 10; ++i )
    ptCategory->aItems[i].nItemID = -1;
}"""

    if old_handler in content:
        content = content.replace(old_handler, new_handler)
        print("Replaced SlotCategory_CreateHandler successfully")
    else:
        print("Warning: SlotCategory_CreateHandler not found verbatim")

    # 2. Fix SlotCategory_Add
    old_add = """struct SlotItem_s *__cdecl SlotCategory_Add(
        struct QTask_s *ptQTask,
        int nSlot,
        struct SlotItem_s *ptNewItem)
{
  int nItemID; // ecx

  nItemID = ptNewItem->nItemID;
  *((_DWORD *)&ptQTask[1].eQTaskType + nSlot) = nItemID;
  return (struct SlotItem_s *)ptQTask;
}"""

    new_add = """struct SlotItem_s *__cdecl SlotCategory_Add(
        struct QTask_s *ptQTask,
        int nSlot,
        struct SlotItem_s *ptNewItem)
{
  struct SlotCategory_s *ptCategory = (struct SlotCategory_s *)ptQTask;
  if ( nSlot >= 0 && nSlot < 10 )
    ptCategory->aItems[nSlot].nItemID = ptNewItem->nItemID;
  return (struct SlotItem_s *)ptQTask;
}"""

    if old_add in content:
        content = content.replace(old_add, new_add)
        print("Replaced SlotCategory_Add successfully")
    else:
        print("Warning: SlotCategory_Add not found verbatim")

    # 3. Fix SlotCategory_Open
    old_open = """  BaseQTaskType = QTask_GetBaseQTaskType();
  v1 = QTask_NewQTaskType("SlotCategory", 128, BaseQTaskType, 0, 0);"""

    new_open = """  BaseQTaskType = QTask_GetBaseQTaskType();
#if defined(__ANDROID__) || defined(ANDROID)
  v1 = QTask_NewQTaskType("SlotCategory", sizeof(struct SlotCategory_s), BaseQTaskType, 0, 0);
#else
  v1 = QTask_NewQTaskType("SlotCategory", 128, BaseQTaskType, 0, 0);
#endif"""

    if old_open in content:
        content = content.replace(old_open, new_open)
        print("Replaced SlotCategory_Open successfully")
    else:
        print("Warning: SlotCategory_Open not found verbatim")

    with open(path, "w", encoding="utf-8") as f:
        f.write(content)


def fix_slotselector():
    path = "src/j/0/menusystem/slotselector.c"
    with open(path, "r", encoding="utf-8") as f:
        content = f.read()

    # 1. Fix SlotSelector_CreateCategory FirstChildOfType check
    old_check = "while ( FirstChildOfType[1].ptNext != (struct QTask_s *)nCategory )"
    new_check = "while ( ((struct SlotCategory_s *)FirstChildOfType)->nCategory != nCategory )"
    if old_check in content:
        content = content.replace(old_check, new_check)
        print("Replaced SlotSelector_CreateCategory check successfully")
    else:
        print("Warning: SlotSelector_CreateCategory check not found")

    # 2. Fix SlotSelector_CreateHandler
    old_handler = """void __cdecl SlotSelector_CreateHandler(struct QTask_s *ptQTask, void *pxContext)
{
  struct QTask_s *v2; // edx
  struct QTask_s *v3; // ecx

  v2 = *((struct QTask_s **)pxContext + 2);
  v3 = *(struct QTask_s **)pxContext;
  ptQTask[1].tQTaskChildren.ptHead = *((struct QTask_s **)pxContext + 1);
  ptQTask[1].ptPrev = v3;
  ptQTask[1].tQTaskChildren.ptMiddle = v2;
  SlotSelector_ptActiveSelector = (struct SlotSelector_s *)ptQTask;
  ptQTask[1].ptNext = nullptr;
}"""

    new_handler = """void __cdecl SlotSelector_CreateHandler(struct QTask_s *ptQTask, void *pxContext)
{
  struct SlotSelector_s *ptSelector = (struct SlotSelector_s *)ptQTask;
  struct SlotCreateContext_s *ptCtx = (struct SlotCreateContext_s *)pxContext;

  ptSelector->ptActiveCategory = nullptr;
  if ( ptCtx )
  {
    ptSelector->pfItemClicked = ptCtx->pfItemClicked;
    ptSelector->pfItemEnabled = ptCtx->pfItemEnabled;
    ptSelector->pfItemText = ptCtx->pfItemText;
  }
  else
  {
    ptSelector->pfItemClicked = nullptr;
    ptSelector->pfItemEnabled = nullptr;
    ptSelector->pfItemText = nullptr;
  }
  SlotSelector_ptActiveSelector = ptSelector;
}"""

    if old_handler in content:
        content = content.replace(old_handler, new_handler)
        print("Replaced SlotSelector_CreateHandler successfully")
    else:
        print("Warning: SlotSelector_CreateHandler not found verbatim")

    # 3. Fix SlotSelector_Open
    old_open = """  BaseQTaskType = QTask_GetBaseQTaskType();
  v1 = QTask_NewQTaskType("SlotSelector", 56, BaseQTaskType, 0, 0);"""

    new_open = """  BaseQTaskType = QTask_GetBaseQTaskType();
#if defined(__ANDROID__) || defined(ANDROID)
  v1 = QTask_NewQTaskType("SlotSelector", sizeof(struct SlotSelector_s), BaseQTaskType, 0, 0);
#else
  v1 = QTask_NewQTaskType("SlotSelector", 56, BaseQTaskType, 0, 0);
#endif"""

    if old_open in content:
        content = content.replace(old_open, new_open)
        print("Replaced SlotSelector_Open successfully")
    else:
        print("Warning: SlotSelector_Open not found verbatim")

    with open(path, "w", encoding="utf-8") as f:
        f.write(content)


def fix_radiocom():
    path = "src/j/0/network/radiocom.c"
    with open(path, "r", encoding="utf-8") as f:
        content = f.read()

    # 1. Fix RadioCom_SetActiveSlotSelector
    old_active = """void __cdecl RadioCom_SetActiveSlotSelector()
{
  SlotSelector_ptActiveSelector = (struct SlotSelector_s *)QTask_GetFirstChildOfType(
                                                             Flow_ptFlow->ptNetManagerQTask,
                                                             RadioCom_eQTaskType)[1].ptNext;
}"""

    new_active = """void __cdecl RadioCom_SetActiveSlotSelector()
{
  struct RadioCom_s *ptRadio = (struct RadioCom_s *)QTask_GetFirstChildOfType(
                                                             Flow_ptFlow->ptNetManagerQTask,
                                                             RadioCom_eQTaskType);
  if ( ptRadio )
    SlotSelector_ptActiveSelector = ptRadio->ptSlotSelector;
}"""

    if old_active in content:
        content = content.replace(old_active, new_active)
        print("Replaced RadioCom_SetActiveSlotSelector successfully")
    else:
        print("Warning: RadioCom_SetActiveSlotSelector not found")

    # 2. Fix RadioCom_ActivateCB
    old_cb = "ptNext = (struct SlotSelector_s *)QTask_GetFirstChildOfType(Flow_ptFlow->ptNetManagerQTask, RadioCom_eQTaskType)[1].ptNext;"
    new_cb = """struct RadioCom_s *ptRadio = (struct RadioCom_s *)QTask_GetFirstChildOfType(Flow_ptFlow->ptNetManagerQTask, RadioCom_eQTaskType);
  ptNext = ptRadio ? ptRadio->ptSlotSelector : nullptr;"""
    if old_cb in content:
        content = content.replace(old_cb, new_cb)
        print("Replaced RadioCom_ActivateCB successfully")
    else:
        print("Warning: RadioCom_ActivateCB not found")

    # 3. Fix RadioCom_CreateHandler
    old_create = """void __cdecl RadioCom_CreateHandler(struct QTask_s *ptQTask, void *pxContext)
{
  struct SlotSelector_s *v2; // eax
  struct SlotCreateContext_s tSlotCreateContext; // [esp+8h] [ebp-Ch] BYREF

  tSlotCreateContext.pfItemClicked = RadioCom_ItemPicked;
  tSlotCreateContext.pfItemEnabled = (enum bool (__cdecl *)(int))RadioCom_isItemEnabled;
  tSlotCreateContext.pfItemText = RadioCom_ItemText;
  v2 = (struct SlotSelector_s *)QTask_NewFn(ptQTask, SlotSelector_eQTaskType, &tSlotCreateContext);
  ptQTask[1].ptNext = &v2->tQTask;
  SlotSelector_ptActiveSelector = v2;
  SlotSelector_CreateCategory("radio/PLAYER_RADIO", 1);
  SlotSelector_CreateCategory("radio/GROUP_RADIO", 2);
  SlotSelector_CreateCategory("RADIO-CAT 3", 3);
  SlotSelector_CreateCategory("RADIO-CAT 4", 4);
  SlotSelector_ptActiveSelector->ptActiveCategory = nullptr;
  RadioCom_Fill((struct RadioCom_s *)ptQTask);
}"""

    new_create = """void __cdecl RadioCom_CreateHandler(struct QTask_s *ptQTask, void *pxContext)
{
  struct RadioCom_s *ptRadio = (struct RadioCom_s *)ptQTask;
  struct SlotSelector_s *v2;
  struct SlotCreateContext_s tSlotCreateContext;

  tSlotCreateContext.pfItemClicked = RadioCom_ItemPicked;
  tSlotCreateContext.pfItemEnabled = (enum bool (__cdecl *)(int))RadioCom_isItemEnabled;
  tSlotCreateContext.pfItemText = RadioCom_ItemText;
  v2 = (struct SlotSelector_s *)QTask_NewFn(ptQTask, SlotSelector_eQTaskType, &tSlotCreateContext);
  ptRadio->ptSlotSelector = v2;
  SlotSelector_ptActiveSelector = v2;
  SlotSelector_CreateCategory("radio/PLAYER_RADIO", 1);
  SlotSelector_CreateCategory("radio/GROUP_RADIO", 2);
  SlotSelector_CreateCategory("RADIO-CAT 3", 3);
  SlotSelector_CreateCategory("RADIO-CAT 4", 4);
  SlotSelector_ptActiveSelector->ptActiveCategory = nullptr;
  RadioCom_Fill(ptRadio);
}"""

    if old_create in content:
        content = content.replace(old_create, new_create)
        print("Replaced RadioCom_CreateHandler successfully")
    else:
        print("Warning: RadioCom_CreateHandler not found")

    # 4. Fix RadioCom_Open
    old_open = """  BaseQTaskType = QTask_GetBaseQTaskType();
  v1 = QTask_NewQTaskType("RadioCom", 44, BaseQTaskType, 0, 0);"""

    new_open = """  BaseQTaskType = QTask_GetBaseQTaskType();
#if defined(__ANDROID__) || defined(ANDROID)
  v1 = QTask_NewQTaskType("RadioCom", sizeof(struct RadioCom_s), BaseQTaskType, 0, 0);
#else
  v1 = QTask_NewQTaskType("RadioCom", 44, BaseQTaskType, 0, 0);
#endif"""

    if old_open in content:
        content = content.replace(old_open, new_open)
        print("Replaced RadioCom_Open successfully")
    else:
        print("Warning: RadioCom_Open not found")

    with open(path, "w", encoding="utf-8") as f:
        f.write(content)


def fix_teammanager():
    path = "src/j/0/network/teammanager.c"
    with open(path, "r", encoding="utf-8") as f:
        content = f.read()

    # 1. Fix TeamManager_CreateHandler
    old_handler = """void __cdecl TeamManager_CreateHandler(struct QTask_s *ptQTask, void *pxContext)
{
  ptQTask[1].ptPrev = nullptr;
  ptQTask[1].ptNext = nullptr;
  ptQTask[1].tQTaskChildren.ptHead = nullptr;
}"""

    new_handler = """void __cdecl TeamManager_CreateHandler(struct QTask_s *ptQTask, void *pxContext)
{
  struct TeamManager_s *ptTM = (struct TeamManager_s *)ptQTask;
  ptTM->nGoodScore = 0;
  ptTM->nBadScore = 0;
  ptTM->isSymbolsCreated = false;
}"""

    if old_handler in content:
        content = content.replace(old_handler, new_handler)
        print("Replaced TeamManager_CreateHandler successfully")
    else:
        print("Warning: TeamManager_CreateHandler not found")

    # 2. Fix TeamManager_ClearScore
    old_clear = """void __cdecl TeamManager_ClearScore()
{
  struct QTask_s *FirstChildOfType; // eax

  FirstChildOfType = QTask_GetFirstChildOfType(Flow_ptFlow->ptNetManagerQTask, TeamManager_eQTaskType);
  FirstChildOfType[1].ptPrev = nullptr;
  FirstChildOfType[1].ptNext = nullptr;
}"""

    new_clear = """void __cdecl TeamManager_ClearScore()
{
  struct TeamManager_s *ptTM = (struct TeamManager_s *)QTask_GetFirstChildOfType(Flow_ptFlow->ptNetManagerQTask, TeamManager_eQTaskType);
  if ( ptTM )
  {
    ptTM->nGoodScore = 0;
    ptTM->nBadScore = 0;
  }
}"""

    if old_clear in content:
        content = content.replace(old_clear, new_clear)
        print("Replaced TeamManager_ClearScore successfully")
    else:
        print("Warning: TeamManager_ClearScore not found")

    # 3. Fix TeamManager_Open
    old_open = """  BaseQTaskType = QTask_GetBaseQTaskType();
  v1 = QTask_NewQTaskType("TeamManager", 52, BaseQTaskType, 0, 0);"""

    new_open = """  BaseQTaskType = QTask_GetBaseQTaskType();
#if defined(__ANDROID__) || defined(ANDROID)
  v1 = QTask_NewQTaskType("TeamManager", sizeof(struct TeamManager_s), BaseQTaskType, 0, 0);
#else
  v1 = QTask_NewQTaskType("TeamManager", 52, BaseQTaskType, 0, 0);
#endif"""

    if old_open in content:
        content = content.replace(old_open, new_open)
        print("Replaced TeamManager_Open successfully")
    else:
        print("Warning: TeamManager_Open not found")

    with open(path, "w", encoding="utf-8") as f:
        f.write(content)


def fix_netshop():
    path = "src/j/0/network/netshop.c"
    with open(path, "r", encoding="utf-8") as f:
        content = f.read()

    # Fix Netshop_Open
    old_open = """  BaseQTaskType = QTask_GetBaseQTaskType();
  v1 = QTask_NewQTaskType("Netshop", 6772, BaseQTaskType, 0, 0);"""

    new_open = """  BaseQTaskType = QTask_GetBaseQTaskType();
#if defined(__ANDROID__) || defined(ANDROID)
  v1 = QTask_NewQTaskType("Netshop", sizeof(struct Netshop_s), BaseQTaskType, 0, 0);
#else
  v1 = QTask_NewQTaskType("Netshop", 6772, BaseQTaskType, 0, 0);
#endif"""

    if old_open in content:
        content = content.replace(old_open, new_open)
        print("Replaced Netshop_Open successfully")
    else:
        print("Warning: Netshop_Open not found")

    with open(path, "w", encoding="utf-8") as f:
        f.write(content)

if __name__ == "__main__":
    fix_slotcategory()
    fix_slotselector()
    fix_radiocom()
    fix_teammanager()
    fix_netshop()
