/* runtime/android_entry.c -- Android NativeActivity entry point for IGI 2: Covert Strike.
 *
 * Implements android_main() using android_native_app_glue.
 * Sets up the retail address space via mmap, checks game data availability,
 * configures LDebug logging to route to logcat, initializes engine subsystems via J_Open(),
 * and runs the NativeActivity event loop to maintain process lifecycle.
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <errno.h>
#include <stdint.h>
#include <fcntl.h>
#include <sys/mman.h>
#include <sys/stat.h>
#include <signal.h>
#include <ucontext.h>
#include <dlfcn.h>
#include <unwind.h>
#include <android/log.h>
#include <android/native_window.h>
#include "android_native_app_glue.h"
#include "wgpu_backend.h"

#define LOG_TAG "IGI2"
#define LOGI(...) __android_log_print(ANDROID_LOG_INFO, LOG_TAG, __VA_ARGS__)
#define LOGW(...) __android_log_print(ANDROID_LOG_WARN, LOG_TAG, __VA_ARGS__)
#define LOGE(...) __android_log_print(ANDROID_LOG_ERROR, LOG_TAG, __VA_ARGS__)

#define IGI2_RANGE1_BASE 0x400000UL
#define IGI2_RANGE1_SIZE 0x400000UL  /* 4 MB: 0x400000 .. 0x800000 */

#define IGI2_RANGE2_BASE 0x7800000UL
#define IGI2_RANGE2_SIZE 0xF00000UL  /* 15 MB: 0x7800000 .. 0x8700000 */

/* Subsystem initialization from the decompiled engine */
extern int LDebug_Open(void);
extern int LDebug_EnableLogging(int result);
extern void LDebug_SetLog(void (*pfLog)(char *));
extern void LDebug_SetPrint(void (*pfPrint)(char *));
extern void LDebug_SetWarning(void (*pfWarning)(char *));
extern int App_Open(void);
extern void App_Run(void);

typedef struct {
    unsigned int va;
    unsigned int size;
} ImageChunk;

#include "android_image_chunks.h"

void *g_pRetailMemory1 = NULL;
void *g_pRetailMemory2 = NULL;
static int g_bAnimating = 0;
static int g_bEngineInitialized = 0;
static int g_bAppOpened = 0;
static int g_bDrawingEnabled = 0;

/* The Android D3D8 backend, when it is linked in. Weak so this entry point
 * still builds and runs without it: drawing stays disabled (see
 * android_init_app_context) rather than the game aborting in
 * Direct3D_Open on a NULL Direct3DCreate8. */
struct IDirect3D8;
__attribute__((weak)) extern struct IDirect3D8 *Igi2_Direct3DCreate8(unsigned int nSDKVersion);

#define IGI2_ADDR(va) ((va) < 0x01000000UL ? (void *)(uintptr_t)(va) : (void *)((uintptr_t)g_pRetailMemory2 + ((uintptr_t)(va) - 0x07800000UL)))

static int android_map_retail_memory(void)
{
    if (g_pRetailMemory1 && g_pRetailMemory2) {
        return 1;
    }

    /* Map Range 1: 0x400000 - 0x800000 (4 MB) covering retail code/data and low globals.
     * This range is well below ART's [0x02000000 - 0x12000000] heap. */
    void *addr1 = mmap((void *)IGI2_RANGE1_BASE, IGI2_RANGE1_SIZE,
                       PROT_READ | PROT_WRITE,
                       MAP_PRIVATE | MAP_ANONYMOUS | MAP_FIXED,
                       -1, 0);
    if (addr1 == MAP_FAILED) {
        LOGE("android_map_retail_memory: mmap failed for Range 1 0x%lx (size %lu): %s (errno %d)",
             IGI2_RANGE1_BASE, IGI2_RANGE1_SIZE, strerror(errno), errno);
        return 0;
    }

    /* Range 2: Relocated outside ART's heap.
     * Passing NULL allows the Linux kernel to assign a safe address in 64-bit user space,
     * completely eliminating any collision with ART's 256MB [0x02000000 - 0x12000000] heap reservation. */
    void *addr2 = mmap(NULL, IGI2_RANGE2_SIZE,
                       PROT_READ | PROT_WRITE,
                       MAP_PRIVATE | MAP_ANONYMOUS,
                       -1, 0);
    if (addr2 == MAP_FAILED) {
        LOGE("android_map_retail_memory: mmap failed for Range 2 (size %lu): %s (errno %d)",
             IGI2_RANGE2_SIZE, strerror(errno), errno);
        return 0;
    }

    g_pRetailMemory1 = addr1;
    g_pRetailMemory2 = addr2;
    LOGI("android_map_retail_memory: Mapped Range 1 [0x%lx-0x%lx, 4MB] and Range 2 relocated at %p [size %luMB] successfully.",
         IGI2_RANGE1_BASE, IGI2_RANGE1_BASE + IGI2_RANGE1_SIZE,
         g_pRetailMemory2, IGI2_RANGE2_SIZE / (1024 * 1024));
    return 1;
}

__attribute__((constructor(101))) static void android_early_init_memory(void)
{
    android_map_retail_memory();
}

struct CrashUnwindState {
    int depth;
};

static _Unwind_Reason_Code android_crash_unwind_cb(struct _Unwind_Context *ctx, void *arg)
{
    struct CrashUnwindState *st = (struct CrashUnwindState *)arg;
    uintptr_t pc = _Unwind_GetIP(ctx);
    if (pc == 0) {
        return _URC_END_OF_STACK;
    }
    Dl_info info;
    if (dladdr((void *)pc, &info) && info.dli_fname) {
        uintptr_t mod_off = pc - (uintptr_t)info.dli_fbase;
        if (info.dli_sname) {
            uintptr_t sym_off = pc - (uintptr_t)info.dli_saddr;
            LOGE("  #%02d pc 0x%016lx %s (%s+0x%lx)",
                 st->depth, (unsigned long)mod_off, info.dli_fname, info.dli_sname, (unsigned long)sym_off);
        } else {
            LOGE("  #%02d pc 0x%016lx %s",
                 st->depth, (unsigned long)mod_off, info.dli_fname);
        }
    } else {
        LOGE("  #%02d pc 0x%016lx (unknown)", st->depth, (unsigned long)pc);
    }
    st->depth++;
    return st->depth >= 32 ? _URC_END_OF_STACK : _URC_NO_REASON;
}

static void android_crash_handler(int sig, siginfo_t *si, void *uctx)
{
    static volatile sig_atomic_t s_crashed = 0;
    if (s_crashed) {
        _exit(128 + sig);
    }
    s_crashed = 1;

    ucontext_t *uc = (ucontext_t *)uctx;
    uintptr_t pc = 0, sp = 0, lr = 0;
#if defined(__aarch64__)
    if (uc) {
        pc = (uintptr_t)uc->uc_mcontext.pc;
        sp = (uintptr_t)uc->uc_mcontext.sp;
        lr = (uintptr_t)uc->uc_mcontext.regs[30];
    }
#endif
    LOGE("=== FATAL SIGNAL %d (%s) code=%d fault_addr=%p ===",
         sig, strsignal(sig), si ? si->si_code : 0, si ? si->si_addr : NULL);
    Dl_info pc_info = {0}, lr_info = {0};
    if (pc && dladdr((void *)pc, &pc_info)) {
        LOGE("PC=0x%016lx (%s +0x%lx, %s +0x%lx) SP=0x%016lx",
             (unsigned long)pc,
             pc_info.dli_fname ? pc_info.dli_fname : "?",
             (unsigned long)(pc - (uintptr_t)pc_info.dli_fbase),
             pc_info.dli_sname ? pc_info.dli_sname : "?",
             pc_info.dli_sname ? (unsigned long)(pc - (uintptr_t)pc_info.dli_saddr) : 0UL,
             (unsigned long)sp);
    } else {
        LOGE("PC=0x%016lx SP=0x%016lx", (unsigned long)pc, (unsigned long)sp);
    }
    if (lr && dladdr((void *)lr, &lr_info)) {
        LOGE("LR=0x%016lx (%s +0x%lx, %s +0x%lx)",
             (unsigned long)lr,
             lr_info.dli_fname ? lr_info.dli_fname : "?",
             (unsigned long)(lr - (uintptr_t)lr_info.dli_fbase),
             lr_info.dli_sname ? lr_info.dli_sname : "?",
             lr_info.dli_sname ? (unsigned long)(lr - (uintptr_t)lr_info.dli_saddr) : 0UL);
    }
#if defined(__aarch64__)
    if (uc) {
        for (int i = 0; i < 30; i += 4) {
            LOGE("x%02d=%016llx x%02d=%016llx x%02d=%016llx x%02d=%016llx",
                 i, (unsigned long long)uc->uc_mcontext.regs[i],
                 i + 1, (unsigned long long)uc->uc_mcontext.regs[i + 1],
                 i + 2, (unsigned long long)(i + 2 < 30 ? uc->uc_mcontext.regs[i + 2] : 0),
                 i + 3, (unsigned long long)(i + 3 < 30 ? uc->uc_mcontext.regs[i + 3] : 0));
        }
    }
#endif
    LOGE("Backtrace:");
    struct CrashUnwindState st = {0};
    _Unwind_Backtrace(android_crash_unwind_cb, &st);
    _exit(128 + sig);
}

static void android_install_crash_handler(void)
{
    static uint8_t s_altstack[65536];
    stack_t ss;
    ss.ss_sp = s_altstack;
    ss.ss_size = sizeof(s_altstack);
    ss.ss_flags = 0;
    sigaltstack(&ss, NULL);

    struct sigaction sa;
    memset(&sa, 0, sizeof(sa));
    sa.sa_sigaction = android_crash_handler;
    sa.sa_flags = SA_SIGINFO | SA_RESETHAND | SA_ONSTACK;
    sigaction(SIGSEGV, &sa, NULL);
    sigaction(SIGABRT, &sa, NULL);
    sigaction(SIGBUS, &sa, NULL);
    sigaction(SIGILL, &sa, NULL);
}

/* Host BSS copies of retail pointer tables (runtime/android_pointer_globals.c).
 * The tables themselves are in the identity-mapped image, but their entries
 * are 32-bit retail VAs, so they must be widened after image.bin loads.
 * Without this the terrain SetMode callback -- first in the chain -- calls
 * strlen(NULL). */
extern char *TerrainRender_azVertexShader[3];
extern char *TerrainRender_azVertexShaderComplete[3];
extern char *WaterRender_azVertexShader[3];
extern void *off_6B0354;

static char *android_retail_string(uint32_t va)
{
    for (const ImageChunk *c = kChunks; c->size; ++c) {
        if (va < c->va || va >= c->va + c->size || c->va >= 0x01000000u)
            continue;
        char *s = (char *)IGI2_ADDR(va);
        /* Require a non-empty string terminated inside its loaded chunk. */
        if (*s && memchr(s, '\0', c->va + c->size - va))
            return s;
        return NULL;
    }
    return NULL;
}

static int android_widen_string_table(uint32_t table_va, char **out, int n)
{
    int ok = 0;
    for (int i = 0; i < n; ++i) {
        uint32_t va;
        memcpy(&va, (const char *)IGI2_ADDR(table_va) + 4 * i, sizeof va);
        out[i] = android_retail_string(va);
        ok += out[i] != NULL;
    }
    return ok;
}

static void android_fixup_shader_pointers(void)
{
    int terrain = android_widen_string_table(0x6B0348, TerrainRender_azVertexShader, 3);
    int complete = android_widen_string_table(0x6B0358, TerrainRender_azVertexShaderComplete, 3);
    int water = android_widen_string_table(0x6B0950, WaterRender_azVertexShader, 3);
    char *lightmap = NULL;
    int lm = android_widen_string_table(0x6B0354, &lightmap, 1);
    off_6B0354 = lightmap;
    LOGI("IGI2_RENDERER_V8 shader pointers terrain=%d/3 complete=%d/3 lightmap=%d/1 water=%d/3",
         terrain, complete, lm, water);
}

static void android_init_game_data(struct android_app *app)
{
    char search_paths[4][512];
    int num_paths = 0;

    if (app && app->activity) {
        if (app->activity->internalDataPath) {
            snprintf(search_paths[num_paths++], sizeof(search_paths[0]),
                     "%s/image.bin", app->activity->internalDataPath);
        }
        if (app->activity->externalDataPath) {
            snprintf(search_paths[num_paths++], sizeof(search_paths[0]),
                     "%s/image.bin", app->activity->externalDataPath);
        }
    }
    snprintf(search_paths[num_paths++], sizeof(search_paths[0]), "/sdcard/igi2/image.bin");
    snprintf(search_paths[num_paths++], sizeof(search_paths[0]), "image.bin");

    const char *found_path = NULL;
    for (int i = 0; i < num_paths; ++i) {
        if (access(search_paths[i], R_OK) == 0) {
            found_path = search_paths[i];
            break;
        }
    }

    if (found_path) {
        LOGI("Found game data image at '%s', loading retail sections...", found_path);
        FILE *f = fopen(found_path, "rb");
        if (f) {
            size_t total_loaded = 0;
            for (const ImageChunk *c = kChunks; c->size; ++c) {
                size_t read_bytes = fread(IGI2_ADDR(c->va), 1, c->size, f);
                total_loaded += read_bytes;
            }
            fclose(f);
            LOGI("Loaded %zu bytes of retail game data from '%s'", total_loaded, found_path);
            android_fixup_shader_pointers();
        } else {
            LOGW("Failed to open '%s': %s (errno %d)", found_path, strerror(errno), errno);
        }
    } else {
        LOGW("Game data image (image.bin) not found in search paths (internalDataPath, externalDataPath, /sdcard/igi2/image.bin).");
        LOGW("Continuing in zero-initialized stub data mode for Stage 2 launch validation.");
    }

    /* Ensure string sentinel at 0x685645 (&g_zInitialValue) is a null byte */
    *(char *)IGI2_ADDR(0x685645) = '\0';
}

static void android_ldebug_log(char *msg)
{
    if (msg) {
        __android_log_print(ANDROID_LOG_INFO, LOG_TAG, "[LDebug] %s", msg);
    }
}

static void android_ldebug_warn(char *msg)
{
    if (msg) {
        __android_log_print(ANDROID_LOG_WARN, LOG_TAG, "[LDebug WARN] %s", msg);
    }
}

struct AppContext_s {
    void *hInstance;
    void *hWnd;
    const char *zCmdLine;
    const char *zCfgFileName;
    const char *zLogFileName;
    const char *zApplicationName;
    int eRenderMode;
    int isGermany;
    int isWinMessageInput;
    int isLightmapsUsed;
    int isLightmapsDisabled;
    int isTerrainLightmapsUsed;
    int isTerrainLightmapsDisabled;
    int isQVMUsed;
    int isQVMOnly;
    int isDebugtext;
    int isDebugged;
    int isActive;
    int isFullscreen;
    int isEditorState;
    int isMainMenu;
    int isDrawingDisabled;
    int isServer;
    int isServerDedicated;
    int isClient;
    int nPort;
    char zIP[16];
    char zPlayer[64];
    char zPassword[64];
    char zCountry[256];
    int nTrack;
    void (*pfActivateCallback)(int, void *);
    void *pxActivateCallbackContext;
};

static void android_init_app_context(void)
{
    struct AppContext_s *ctx = (struct AppContext_s *)IGI2_ADDR(0x6c07b8);
    memset(ctx, 0, sizeof(*ctx));
    ctx->zCmdLine = "";
    ctx->zCfgFileName = "igi2.cfg";
    ctx->zLogFileName = "igi2.log";
    ctx->zApplicationName = "IGI2 - Covert Strike";
    ctx->isActive = 1;
    /* isDebugged gates Flow_RunHandler's Screen_eDrawQTaskEvent pass when
     * isActive is true (pc_main.c sets both to true). */
    ctx->isDebugged = 1;
    /* isMainMenu is a decompiler misnomer: AppContext_IsDraw() returns
     * isMainMenu == false, so 1 meant dedicated-server-style no-draw mode
     * and gated Direct3D_Open/SetMode/EnumDevices plus ~60 draw sites.
     * Enable drawing only when the D3D8 backend is actually linked. */
    g_bDrawingEnabled = Igi2_Direct3DCreate8 != NULL;
    ctx->isMainMenu = g_bDrawingEnabled ? 0 : 1;
    if (g_bDrawingEnabled) {
        LOGI("D3D8 backend linked: drawing enabled, game Present owns the frame.");
    } else {
        LOGW("No D3D8 backend linked (Igi2_Direct3DCreate8 missing): drawing disabled, cornflower clear only.");
    }
    /* isEditorState is a decompiler misnomer (pc_main.c sets it to true by
     * default, and Game_ParseLevelCB sets it to false on -levelN): when true,
     * App_Open enters normal intro/main-menu flow (eRequestedEvent = 2). */
    ctx->isEditorState = 1;
    ctx->nPort = -1;
    ctx->zIP[0] = '\0';
    strncpy(ctx->zPlayer, "MR_NOT_NAMED", sizeof(ctx->zPlayer) - 1);
}

static void init_engine_subsystems(void)
{
    if (!g_bEngineInitialized) {
        g_bEngineInitialized = 1;
        LOGI("Opening game engine (App_Open)...");
        g_bAppOpened = App_Open();
        LDebug_SetPrint(android_ldebug_log);
        LDebug_SetLog(android_ldebug_log);
        LDebug_SetWarning(android_ldebug_warn);
        LDebug_EnableLogging(1);
        if (g_bAppOpened) {
            LOGI("App_Open() completed; retail flow task is ready.");
        } else {
            LOGE("App_Open() failed.");
        }
    }
}
static void android_handle_cmd(struct android_app *app, int32_t cmd)
{
    switch (cmd) {
    case APP_CMD_INIT_WINDOW:
        if (app->window != NULL) {
            int32_t width = ANativeWindow_getWidth(app->window);
            int32_t height = ANativeWindow_getHeight(app->window);
            LOGI("APP_CMD_INIT_WINDOW: window=%p, surface=%dx%d", app->window, width, height);
            
            
            /* Stage 3 Milestone 1: Initialize wgpu backend & attach native window */
            if (wgpu_backend_init(app->window, width, height)) {
                LOGI("Stage 3 Milestone 1: Graphics backend initialized successfully.");
            } else {
                LOGE("Stage 3 Milestone 1: Failed to initialize graphics backend!");
            }

            
            init_engine_subsystems();
            LOGI("Stage 3 Pass: Window surface created, process alive and running.");
            g_bAnimating = 1;
        }
        break;
    case APP_CMD_START:
        LOGI("APP_CMD_START: activity starting");
        
        break;
    case APP_CMD_RESUME:
        LOGI("APP_CMD_RESUME: activity resumed");
        break;
    case APP_CMD_TERM_WINDOW:
        LOGI("APP_CMD_TERM_WINDOW: surface destroyed");
        g_bAnimating = 0;
        wgpu_backend_shutdown();
        break;
    case APP_CMD_GAINED_FOCUS:
        LOGI("APP_CMD_GAINED_FOCUS: activity gained focus");
        break;
    case APP_CMD_LOST_FOCUS:
        LOGI("APP_CMD_LOST_FOCUS: activity lost focus");
        break;
    case APP_CMD_CONFIG_CHANGED:
        LOGI("APP_CMD_CONFIG_CHANGED: device orientation/config changed");
        if (app->window != NULL) {
            int32_t width = ANativeWindow_getWidth(app->window);
            int32_t height = ANativeWindow_getHeight(app->window);
            wgpu_backend_resize(width, height);
        }
        break;
    case APP_CMD_DESTROY:
        LOGI("APP_CMD_DESTROY: activity destroying");
        break;
    default:
        break;
    }
}

void android_main(struct android_app *state)
{
    android_install_crash_handler();
    LOGI("================================================================");
    LOGI("IGI 2: Covert Strike -- Android ARM64 NativeActivity Launch");
    LOGI("Stage 2: Process started, initializing runtime...");
    LOGI("================================================================");

    state->onAppCmd = android_handle_cmd;

    /* 1. Map retail address space ranges */
    if (!android_map_retail_memory()) {
        LOGE("FATAL: Failed to map retail address space. Aborting.");
        return;
    }

    /* 2. Initialize AppContext fields (zCmdLine, zApplicationName, etc.) */
    android_init_app_context();
    /* Retail file APIs use relative paths; root LOCAL: at app external files. */
    if (state->activity && state->activity->externalDataPath && chdir(state->activity->externalDataPath) == 0) {
        LOGI("Game resource working directory: %s", state->activity->externalDataPath);
    } else {
        LOGW("Could not set game resource working directory to app external files path.");
    }

    /* 3. Check for game data / init stub mode */
    android_init_game_data(state);

    /* B_Open runs through the retail J_Open chain; logging is attached after App_Open. */
    LOGI("Entering NativeActivity event loop. Awaiting window surface...");

    while (1) {
        int ident;
        int events;
        struct android_poll_source *source;

        while ((ident = ALooper_pollOnce(g_bAnimating ? 0 : -1, NULL, &events, (void **)&source)) >= 0) {
            if (source != NULL) {
                source->process(state, source);
            }
            if (state->destroyRequested != 0) {
                LOGI("Activity destroy requested by system, exiting event loop.");
                return;
            }
        }

        if (g_bAnimating) {
            /* Advance the retail flow/menu task tree once per NativeActivity frame. */
            if (g_bAppOpened) {
                App_Run();
            }
            /* With drawing enabled the game's own Clear/Present (through
             * Display_StartFrame) owns the surface; a second present here
             * would paint cornflower over every frame. Keep the known-good
             * clear only for the no-backend build. */
            if (!g_bDrawingEnabled) {
                wgpu_backend_render_frame(0.392f, 0.584f, 0.929f, 1.0f);
            }
            /* Maintain ~60 fps without spinning CPU */
            usleep(16000);
        }
    }
}
