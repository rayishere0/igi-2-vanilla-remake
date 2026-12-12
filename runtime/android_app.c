/* Android versions of the host app loop. src/app.c contains Win32-only 32-bit
 * version-resource and setjmp code; keep its retail flow semantics while using
 * native-width Android control flow here. */
#include "igi2.h"
#include <setjmp.h>
#include <stdlib.h>
#include <string.h>
#include <android/log.h>

static jmp_buf s_androidAppJump;
static int s_androidAppJumpActive;
static const char s_androidVersion[] = "1.0.0.0";

extern void J_Open(void);
extern void J_Close(void);
extern void Flow_CreateHandler(struct QTask_s *ptQTask, void *pxContext);
extern void Flow_RunHandler(struct QTask_s *ptQTask);
extern void Igi2_ReplayBeforeFrame(void);
extern void Igi2_ReplayAfterFrame(void);
extern void Igi2_MenuExtras(void);

static void Android_FlowCreateHandler(struct QTask_s *ptQTask, void *pxContext)
{
    __android_log_print(ANDROID_LOG_INFO, "IGI2", "Flow create callback entered task=%p type=%u flow=%p", (void *)ptQTask, ptQTask->eQTaskType, (void *)Flow_ptFlow);
    Flow_CreateHandler(ptQTask, pxContext);
    __android_log_print(ANDROID_LOG_INFO, "IGI2", "Flow create callback returned flow=%p", (void *)Flow_ptFlow);
}

struct Result_s *App_IsClientScriptFunction(struct Result_s *result)
{
    memset(result, 0, sizeof(*result));
    result->vResult = AppContext_tAppContext.nPort > 0 && AppContext_tAppContext.zIP[0] != '\0';
    result->zResult = "";
    return result;
}

int App_Open(void)
{
    __android_log_print(ANDROID_LOG_INFO, "IGI2", "App_Open: step 1, entering J_Open...");
    AppContext_tAppContext.isQVMUsed = true;
    AppContext_tAppContext.isTerrainLightmapsDisabled = true;
    File_SetDeviceName(File_eDefaultDevice, "LOCAL:");
    J_Open();
    __android_log_print(ANDROID_LOG_INFO, "IGI2", "App_Open: step 2, J_Open returned!");
    AppContext_tAppContext.isTerrainLightmapsDisabled = true;
    /* The retail PC string-table alias resolves to a non-device name in the
     * Android image. Bind the existing stdio device to the Android data root. */
    File_SetDeviceName(File_eDefaultDevice, "LOCAL:");
    /* Task type sizes in the retail table are 32-bit layouts. ARM64 pointers
     * enlarge QTask_s and Flow_t, so use their native sizes before allocating. */
    unsigned int baseType = QTask_GetBaseQTaskType();
    QTask_atQTaskType[baseType].nSize = sizeof(struct QTask_s);
    QTask_atQTaskType[Flow_eQTaskType].nSize = sizeof(struct Flow_t);
    QTask_atQTaskType[WeaponType_eQTaskType].nSize = sizeof(struct WeaponType_s);
    QTask_atQTaskType[MagicObjConfigContainer_eQTaskType].nSize = sizeof(struct QTask_s) + 24 + 256;
    QTask_atQTaskType[NetManager_eQTaskType].nSize = sizeof(struct NetManager_s);
    QTask_atQTaskType[Game_eQTaskType].nSize = sizeof(struct Game_s);
    /* Re-link Flow after retail startup; the Android data table loses this
     * one entry during static image initialization. */
    QTask_LinkQTaskEventHandlerFn(Flow_eQTaskType, 0, Android_FlowCreateHandler);
    __android_log_print(ANDROID_LOG_INFO, "IGI2", "QVM mode=%d; QTask base=%u size=%d handler=%p; Flow type=%u size=%d handler=%p flow-before=%p", AppContext_tAppContext.isTerrainLightmapsDisabled, baseType, QTask_atQTaskType[baseType].nSize, QTask_aatQTaskFinalEvent[0][baseType].pfHandler, (unsigned)Flow_eQTaskType, QTask_atQTaskType[Flow_eQTaskType].nSize, QTask_aatQTaskFinalEvent[0][Flow_eQTaskType].pfHandler, (void *)Flow_ptFlow);
    __android_log_print(ANDROID_LOG_INFO, "IGI2", "File default device=%d initialized=%d name=%s", File_eDefaultDevice, File_atDevice[File_eDefaultDevice].isInitialised, File_atDevice[File_eDefaultDevice].zDevicename);
    Symbol_Register(
        "App_IsClient",
        (struct Result_s *(__cdecl *)(struct Result_s *, void *, struct ArgList_s *))App_IsClientScriptFunction,
        nullptr,
        0,
        QSCRIPT_SYMBOLCLASS_FUNCTION,
        QSCRIPT_SYMBOLTYPE_VOID,
        QSCRIPT_SYMBOLLIFESPAN_INFINITE);
    Resource_Register("GLOBAL:version", nullptr, (void *)s_androidVersion,
                      sizeof(s_androidVersion), 3u, nullptr);
    /* The retail type inheritance table resolves the root QTask create slot
     * to Fence_CreateHandler on Android. A plain root task has no extra data. */
    QTask_aatQTaskFinalEvent[0][QTask_GetBaseQTaskType()].pfHandler = nullptr;
    __android_log_print(ANDROID_LOG_INFO, "IGI2", "App_Open: step 3, creating Flow task...");
    struct QTask_s *flowTask = QTask_NewFn(nullptr, Flow_eQTaskType, nullptr);
    __android_log_print(ANDROID_LOG_INFO, "IGI2", "Flow task=%p flow-after=%p", (void *)flowTask, (void *)Flow_ptFlow);
    if (!Flow_ptFlow) {
        __android_log_print(ANDROID_LOG_ERROR, "IGI2", "QTask_NewFn did not run Flow_CreateHandler; refusing to enter App_Run.");
        return 0;
    }
    __android_log_print(ANDROID_LOG_INFO, "IGI2", "App_Open: step 4, loading networkconfig.cfg...");
    NetworkConfig_Load("networkconfig.cfg");
    if (AppContext_tAppContext.isEditorState) {
        Flow_ptFlow->eRequestedEvent = 2;
    } else if (AppContext_tAppContext.nPort > 0 && AppContext_tAppContext.zIP[0]) {
        Flow_ptFlow->eRequestedEvent = 10;
    } else {
        Flow_ptFlow->eRequestedEvent = 4;
    }
    __android_log_print(ANDROID_LOG_INFO, "IGI2", "App_Open: step 5, completed successfully! requestedEvent=%d", Flow_ptFlow->eRequestedEvent);
    return 1;
}

static int s_runCount = 0;
void App_Run(void)
{
    if (s_runCount < 30 || (s_runCount % 300) == 0) {
        __android_log_print(ANDROID_LOG_INFO, "IGI2", "App_Run frame %d start (flow=%p, curr=%d, req=%d)",
                            s_runCount, Flow_ptFlow,
                            Flow_ptFlow ? Flow_ptFlow->eCurrentEvent : -1,
                            Flow_ptFlow ? Flow_ptFlow->eRequestedEvent : -1);
    }
    Igi2_ReplayBeforeFrame();
    if (setjmp(s_androidAppJump) == 0) {
        s_androidAppJumpActive = 1;
        Flow_RunHandler((struct QTask_s *)Flow_ptFlow);
        s_androidAppJumpActive = 0;
    } else {
        s_androidAppJumpActive = 0;
    }
    Igi2_MenuExtras();
    Igi2_ReplayAfterFrame();
    if (s_runCount < 30 || (s_runCount % 300) == 0) {
        __android_log_print(ANDROID_LOG_INFO, "IGI2", "App_Run frame %d end (curr=%d, req=%d)",
                            s_runCount,
                            Flow_ptFlow ? Flow_ptFlow->eCurrentEvent : -1,
                            Flow_ptFlow ? Flow_ptFlow->eRequestedEvent : -1);
    }
    s_runCount++;
}

void App_Quit(void)
{
    if (s_androidAppJumpActive)
        longjmp(s_androidAppJump, 1);
    abort();
}

void App_Close(char *unused)
{
    (void)unused;
    J_Close();
}

char *App_GetVersionNumberString(void)
{
    return (char *)s_androidVersion;
}

char *CheckForSaveGame(void)
{
    return nullptr;
}
