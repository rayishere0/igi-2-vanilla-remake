/* Two functions originally written in x86 assembly (overrides/<name>.c removed the decompiled
   versions). These are rewritten in portable C for ARM64 Android. The original used manual stack
   management to preserve edi/esi across calls; C cannot guarantee that register. The callers must
   be audited; this C version keeps the same call graph but cannot preserve raw register state.
   Verification against retail replays is required for every call path that touches these two
   functions. */

#include "igi2.h"
#if defined(__ANDROID__) || defined(ANDROID)
#include <android/log.h>
#include <stdlib.h>
#endif

/* V15 diagnostic only: name a corrupted child-list pointer before the
 * offset-0 ptNext dereference faults on it, then stop deliberately.
 * Healthy lists (null or a plausible address) pass through unchanged;
 * this does not repair or skip corruption. */
void IGI2_V15_CheckQTaskListPointer(struct QTask_s *ptQTask, int eQTaskEvent,
                                    const void *pxListPointer, const char *zField)
{
#if defined(__ANDROID__) || defined(ANDROID)
    if (pxListPointer && (uintptr_t)pxListPointer < 4096)
    {
        unsigned int nType = ptQTask->eQTaskType;
        const char *zName = "unknown";
        if (nType < 511 && QTask_atQTaskType[nType].isUsed
            && (uintptr_t)QTask_atQTaskType[nType].zName >= 4096)
            zName = QTask_atQTaskType[nType].zName;
        __android_log_print(ANDROID_LOG_ERROR, "IGI2-D3D8",
            "IGI2_RENDERER_V15 qtask-list-bad event=%d task=%p type=%u name=%.64s parent=%p head=%p middle=%p tail=%p bad=%p field=%s next=%p prev=%p ref_head=%p ref_middle=%p ref_tail=%p",
            eQTaskEvent, (void *)ptQTask, nType, zName, (void *)ptQTask->ptParent,
            (void *)ptQTask->tQTaskChildren.ptHead,
            (void *)ptQTask->tQTaskChildren.ptMiddle,
            (void *)ptQTask->tQTaskChildren.ptTail,
            pxListPointer, zField, (void *)ptQTask->ptNext, (void *)ptQTask->ptPrev,
            (void *)ptQTask->tQTaskRefList.ptHead,
            (void *)ptQTask->tQTaskRefList.ptMiddle,
            (void *)ptQTask->tQTaskRefList.ptTail);
        abort();
    }
#else
    (void)ptQTask; (void)eQTaskEvent; (void)pxListPointer; (void)zField;
#endif
}

struct QTask_s;
struct CallQueue_t;
void __cdecl QTask_TriggerQTaskEventRecursively(struct QTask_s *ptQTask, int16_t eQTaskEvent, void *pxContext);

/* retail 0x40B570 — rewritten in C */
void __cdecl QTask_TriggerQTaskEventRecursivelyNoContext(struct QTask_s *ptQTask, int eQTaskEventNoContext)
{
    int v3 = QTask_nProtectedQTaskStackOffset;
    QTask_atProtectedQTaskStack[QTask_nProtectedQTaskStackOffset].ptQTask = ptQTask;
    void (*pfHandler)(struct QTask_s *) = (void (*)(struct QTask_s *))QTask_aatQTaskFinalEvent[eQTaskEventNoContext][ptQTask->eQTaskType].pfHandler;
    int v5 = v3 + 1;
    QTask_nProtectedQTaskStackOffset = v5;
    if (pfHandler)
    {
        pfHandler(ptQTask);
        v5 = QTask_nProtectedQTaskStackOffset;
    }
    if (ptQTask == QTask_atProtectedQTaskStack[v5 - 1].ptQTask)
    {
        struct QTask_s *ptHead = ptQTask->tQTaskChildren.ptHead;
        IGI2_V15_CheckQTaskListPointer(ptQTask, eQTaskEventNoContext, ptHead, "children_head");
        if (ptHead)
            IGI2_V15_CheckQTaskListPointer(ptQTask, eQTaskEventNoContext, ptHead->ptNext, "child_next");
        if (ptHead && ptHead->ptNext)
        {
            for (; ptHead; v5 = QTask_nProtectedQTaskStackOffset - 1)
            {
                IGI2_V15_CheckQTaskListPointer(ptQTask, eQTaskEventNoContext, ptHead, "child");
                IGI2_V15_CheckQTaskListPointer(ptQTask, eQTaskEventNoContext, ptHead->ptNext, "child_next");
                struct QTask_s *v7 = (ptHead->ptNext && ptHead->ptNext->ptNext != nullptr) ? ptHead->ptNext : nullptr;
                QTask_atProtectedQTaskStack[v5].ptQTask = v7;
                QTask_nProtectedQTaskStackOffset = v5 + 1;
                QTask_TriggerQTaskEventRecursivelyNoContext(ptHead, eQTaskEventNoContext);
                ptHead = QTask_atProtectedQTaskStack[QTask_nProtectedQTaskStackOffset - 1].ptQTask;
            }
        }
    }
    QTask_nProtectedQTaskStackOffset = v5 - 1;
}

/* retail 0x57A6E0 — rewritten in C */
void __cdecl CallQueue_CallHandlersRecursively(struct CallQueue_t *ptQueue)
{
    struct CallQueueItem_s *ptFirst = ptQueue->ptFirst;
    while (ptFirst)
    {
        struct QTask_s *ptQTask = ptFirst->ptQTask;
        if (ptFirst->isNoContext)
        {
            QTask_TriggerQTaskEventRecursivelyNoContext(ptQTask, ptFirst->uEvent.eQTaskEventNoContext);
        }
        else
        {
            QTask_TriggerQTaskEventRecursively(ptQTask, ptFirst->uEvent.eQTaskEvent, ptFirst->pxContext);
        }
        struct CallQueueItem_s *ptNext = ptFirst->ptNext;
        ptFirst->ptNext = CallQueue_ptFirstFreeItem;
        CallQueue_ptFirstFreeItem = ptFirst;
        ptFirst = ptNext;
    }
    ptQueue->pptLast = &ptQueue->ptFirst;
    ptQueue->ptFirst = nullptr;
}
