/* runtime/wgpu_backend.c -- WebGPU / wgpu-native graphics backend for Android ARM64.
 *
 * Implements native window surface acquisition, device creation, and frame presentation.
 * Includes automatic EGL/GLES3 fallback if Vulkan/wgpu is unavailable on the hardware.
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>
#include <unistd.h>
#include <android/log.h>
#include <android/native_window.h>
#include <EGL/egl.h>
#include <GLES3/gl3.h>

#include "webgpu/webgpu.h"
#include "webgpu/wgpu.h"
#include "wgpu_backend.h"

#define LOG_TAG "IGI2-WGPU"
#define LOGI(...) __android_log_print(ANDROID_LOG_INFO, LOG_TAG, __VA_ARGS__)
#define LOGW(...) __android_log_print(ANDROID_LOG_WARN, LOG_TAG, __VA_ARGS__)
#define LOGE(...) __android_log_print(ANDROID_LOG_ERROR, LOG_TAG, __VA_ARGS__)

#define WGPU_STR(s) ((WGPUStringView){ .data = (s), .length = (s) ? strlen(s) : 0 })

static WGPUInstance        g_instance = NULL;
static WGPUSurface         g_surface = NULL;
static WGPUAdapter         g_adapter = NULL;
static WGPUDevice          g_device = NULL;
static WGPUQueue           g_queue = NULL;
static WGPUTextureFormat   g_surfaceFormat = WGPUTextureFormat_Undefined;
static WGPUCompositeAlphaMode g_surfaceAlphaMode = WGPUCompositeAlphaMode_Auto;
static uint32_t            g_surfaceWidth = 0;
static uint32_t            g_surfaceHeight = 0;
static bool                g_bWgpuReady = false;

/* Fallback EGL/GLES3 state */
static bool                g_bUseEglFallback = false;
static EGLDisplay          g_eglDisplay = EGL_NO_DISPLAY;
static EGLSurface          g_eglSurface = EGL_NO_SURFACE;
static EGLContext          g_eglContext = EGL_NO_CONTEXT;

typedef struct {
    WGPUAdapter adapter;
    bool completed;
} AdapterResponse;

static void on_adapter_received(WGPURequestAdapterStatus status, WGPUAdapter adapter, WGPUStringView message, void *userdata1, void *userdata2)
{
    (void)userdata2;
    AdapterResponse *resp = (AdapterResponse *)userdata1;
    if (status == WGPURequestAdapterStatus_Success) {
        resp->adapter = adapter;
        LOGI("WGPU Adapter acquired successfully: %p", (void *)adapter);
    } else {
        LOGE("Failed to acquire WGPU Adapter: status=%d, message=%.*s",
             (int)status, (int)message.length, message.data ? message.data : "");
    }
    resp->completed = true;
}

typedef struct {
    WGPUDevice device;
    bool completed;
} DeviceResponse;

static void on_device_received(WGPURequestDeviceStatus status, WGPUDevice device, WGPUStringView message, void *userdata1, void *userdata2)
{
    (void)userdata2;
    DeviceResponse *resp = (DeviceResponse *)userdata1;
    if (status == WGPURequestDeviceStatus_Success) {
        resp->device = device;
        LOGI("WGPU Device acquired successfully: %p", (void *)device);
    } else {
        LOGE("Failed to acquire WGPU Device: status=%d, message=%.*s",
             (int)status, (int)message.length, message.data ? message.data : "");
    }
    resp->completed = true;
}

static bool init_egl_fallback(void *native_window)
{
    LOGI("Attempting fallback EGL/GLES3 context initialization...");
    g_eglDisplay = eglGetDisplay(EGL_DEFAULT_DISPLAY);
    if (g_eglDisplay == EGL_NO_DISPLAY) {
        LOGE("eglGetDisplay failed: 0x%x", eglGetError());
        return false;
    }

    if (!eglInitialize(g_eglDisplay, NULL, NULL)) {
        LOGE("eglInitialize failed: 0x%x", eglGetError());
        return false;
    }

    const EGLint attribs[] = {
        EGL_RENDERABLE_TYPE, EGL_OPENGL_ES3_BIT,
        EGL_SURFACE_TYPE,    EGL_WINDOW_BIT,
        EGL_RED_SIZE,        8,
        EGL_GREEN_SIZE,      8,
        EGL_BLUE_SIZE,       8,
        EGL_ALPHA_SIZE,      8,
        EGL_DEPTH_SIZE,      24,
        EGL_NONE
    };

    EGLConfig config;
    EGLint numConfigs = 0;
    if (!eglChooseConfig(g_eglDisplay, attribs, &config, 1, &numConfigs) || numConfigs <= 0) {
        LOGE("eglChooseConfig failed: 0x%x", eglGetError());
        return false;
    }

    g_eglSurface = eglCreateWindowSurface(g_eglDisplay, config, (EGLNativeWindowType)native_window, NULL);
    if (g_eglSurface == EGL_NO_SURFACE) {
        LOGE("eglCreateWindowSurface failed: 0x%x", eglGetError());
        return false;
    }

    const EGLint ctxAttribs[] = {
        EGL_CONTEXT_CLIENT_VERSION, 3,
        EGL_NONE
    };

    g_eglContext = eglCreateContext(g_eglDisplay, config, EGL_NO_CONTEXT, ctxAttribs);
    if (g_eglContext == EGL_NO_CONTEXT) {
        LOGE("eglCreateContext failed: 0x%x", eglGetError());
        return false;
    }

    if (!eglMakeCurrent(g_eglDisplay, g_eglSurface, g_eglSurface, g_eglContext)) {
        LOGE("eglMakeCurrent failed: 0x%x", eglGetError());
        return false;
    }

    LOGI("Fallback EGL/GLES3 context successfully initialized and made current.");
    g_bUseEglFallback = true;
    return true;
}

static bool render_egl_frame(float r, float g, float b, float a)
{
    if (g_eglDisplay == EGL_NO_DISPLAY || g_eglSurface == EGL_NO_SURFACE) {
        return false;
    }
    glClearColor(r, g, b, a);
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    eglSwapBuffers(g_eglDisplay, g_eglSurface);
    return true;
}

static void on_wgpu_log(WGPULogLevel level, WGPUStringView message, void *userdata)
{
    (void)userdata;
    LOGI("[wgpu-native][%d] %.*s", (int)level, (int)message.length, message.data ? message.data : "");
}

static void on_wgpu_uncaptured_error(WGPUDevice const *device, WGPUErrorType type,
                                     WGPUStringView message, void *userdata1, void *userdata2)
{
    (void)device; (void)userdata1; (void)userdata2;
    LOGE("[wgpu-uncaptured][type=%d] %.*s", (int)type, (int)message.length,
         message.data ? message.data : "");
}

int wgpu_backend_init(void *native_window, int width, int height)
{
    if (!native_window) {
        LOGE("wgpu_backend_init called with NULL native_window!");
        return false;
    }

    wgpuSetLogLevel(WGPULogLevel_Warn); /* V2: keep warnings/errors, drop WGSL debug spam */
    wgpuSetLogCallback(on_wgpu_log, NULL);

    g_surfaceWidth = (width > 0) ? (uint32_t)width : (uint32_t)ANativeWindow_getWidth((ANativeWindow *)native_window);
    g_surfaceHeight = (height > 0) ? (uint32_t)height : (uint32_t)ANativeWindow_getHeight((ANativeWindow *)native_window);

    LOGI("wgpu_backend_init: target surface dimensions %ux%u", g_surfaceWidth, g_surfaceHeight);

    /* 1. Create WGPUInstance */
    WGPUInstanceDescriptor instanceDesc = {
        .nextInChain = NULL,
    };
    g_instance = wgpuCreateInstance(&instanceDesc);
    if (!g_instance) {
        LOGW("wgpuCreateInstance failed; routing to EGL fallback.");
        return init_egl_fallback(native_window);
    }
    LOGI("wgpuCreateInstance succeeded: %p", (void *)g_instance);

    /* 2. Create Surface wrapping ANativeWindow */
    WGPUSurfaceSourceAndroidNativeWindow androidSource = {
        .chain = {
            .next = NULL,
            .sType = WGPUSType_SurfaceSourceAndroidNativeWindow,
        },
        .window = native_window,
    };
    WGPUSurfaceDescriptor surfDesc = {
        .nextInChain = (WGPUChainedStruct *)&androidSource,
        .label = WGPU_STR("IGI2 Android Surface"),
    };
    g_surface = wgpuInstanceCreateSurface(g_instance, &surfDesc);
    if (!g_surface) {
        LOGW("wgpuInstanceCreateSurface failed; routing to EGL fallback.");
        return init_egl_fallback(native_window);
    }
    LOGI("wgpuInstanceCreateSurface succeeded: %p", (void *)g_surface);

    /* 3. Request Adapter */
    WGPURequestAdapterOptions adapterOpts = {
        .nextInChain = NULL,
        .featureLevel = WGPUFeatureLevel_Undefined,
        .powerPreference = WGPUPowerPreference_HighPerformance,
        .forceFallbackAdapter = WGPU_FALSE,
        .backendType = WGPUBackendType_Undefined,
        .compatibleSurface = g_surface,
    };
    AdapterResponse adapterResp = { .adapter = NULL, .completed = false };
    WGPURequestAdapterCallbackInfo adapterCallbackInfo = {
        .nextInChain = NULL,
        .mode = WGPUCallbackMode_AllowProcessEvents,
        .callback = on_adapter_received,
        .userdata1 = &adapterResp,
        .userdata2 = NULL,
    };
    wgpuInstanceRequestAdapter(g_instance, &adapterOpts, adapterCallbackInfo);
    for (int timeout = 0; !adapterResp.completed && timeout < 3000; ++timeout) {
        wgpuInstanceProcessEvents(g_instance);
        if (!adapterResp.completed) {
            usleep(1000);
        }
    }

    if (!adapterResp.adapter) {
        LOGW("No compatible WGPU Adapter returned; routing to EGL fallback.");
        return init_egl_fallback(native_window);
    }
    g_adapter = adapterResp.adapter;

    /* 4. Request Device */
    DeviceResponse devResp = { .device = NULL, .completed = false };
    WGPUDeviceDescriptor devDesc = {
        .nextInChain = NULL,
        .label = WGPU_STR("IGI2 Primary Device"),
        .requiredFeatureCount = 0,
        .requiredFeatures = NULL,
        .requiredLimits = NULL,
        .defaultQueue = {
            .nextInChain = NULL,
            .label = WGPU_STR("IGI2 Queue"),
        },
        .uncapturedErrorCallbackInfo = {
            .nextInChain = NULL,
            .callback = on_wgpu_uncaptured_error,
            .userdata1 = NULL,
            .userdata2 = NULL,
        },
    };
    WGPURequestDeviceCallbackInfo devCallbackInfo = {
        .nextInChain = NULL,
        .mode = WGPUCallbackMode_AllowProcessEvents,
        .callback = on_device_received,
        .userdata1 = &devResp,
        .userdata2 = NULL,
    };
    wgpuAdapterRequestDevice(g_adapter, &devDesc, devCallbackInfo);
    for (int timeout = 0; !devResp.completed && timeout < 3000; ++timeout) {
        wgpuInstanceProcessEvents(g_instance);
        if (!devResp.completed) {
            usleep(1000);
        }
    }

    if (!devResp.device) {
        LOGW("Failed to obtain WGPU Device; routing to EGL fallback.");
        return init_egl_fallback(native_window);
    }
    g_device = devResp.device;
    g_queue = wgpuDeviceGetQueue(g_device);

    /* 5. Determine preferred format from surface capabilities */
    WGPUSurfaceCapabilities caps = {0};
    if (wgpuSurfaceGetCapabilities(g_surface, g_adapter, &caps) == WGPUStatus_Success) {
        if (caps.formatCount > 0) {
            g_surfaceFormat = caps.formats[0];
            LOGI("Surface format chosen from adapter capabilities: %d (available: %zu)",
                 g_surfaceFormat, caps.formatCount);
        }
        if (caps.alphaModeCount > 0) {
            g_surfaceAlphaMode = caps.alphaModes[0];
            for (size_t i = 0; i < caps.alphaModeCount; ++i) {
                if (caps.alphaModes[i] == WGPUCompositeAlphaMode_Opaque) {
                    g_surfaceAlphaMode = WGPUCompositeAlphaMode_Opaque;
                    break;
                }
            }
            LOGI("Surface alpha mode chosen: %d (available: %zu)", (int)g_surfaceAlphaMode, caps.alphaModeCount);
        }
        wgpuSurfaceCapabilitiesFreeMembers(caps);
    } else {
        g_surfaceFormat = WGPUTextureFormat_RGBA8Unorm;
        g_surfaceAlphaMode = WGPUCompositeAlphaMode_Auto;
        LOGI("Defaulting surface format to RGBA8Unorm (%d)", g_surfaceFormat);
    }

    /* 6. Configure Surface */
    WGPUSurfaceConfiguration config = {
        .nextInChain = NULL,
        .device = g_device,
        .format = g_surfaceFormat,
        .usage = WGPUTextureUsage_RenderAttachment,
        .width = g_surfaceWidth,
        .height = g_surfaceHeight,
        .viewFormatCount = 0,
        .viewFormats = NULL,
        .alphaMode = g_surfaceAlphaMode,
        .presentMode = WGPUPresentMode_Fifo,
    };
    wgpuSurfaceConfigure(g_surface, &config);
    LOGI("WGPU surface configured successfully (%ux%u, format=%d, alphaMode=%d, presentMode=Fifo)",
         g_surfaceWidth, g_surfaceHeight, g_surfaceFormat, (int)g_surfaceAlphaMode);

    g_bWgpuReady = true;
    return true;
}

int wgpu_backend_is_initialized(void)
{
    return g_bWgpuReady || g_bUseEglFallback;
}

int wgpu_backend_render_frame(float r, float g, float b, float a)
{
    static int s_renderLogCount = 0;

    if (g_bUseEglFallback) {
        return render_egl_frame(r, g, b, a);
    }

    if (!g_bWgpuReady || !g_surface || !g_device || !g_queue) {
        return false;
    }

    WGPUSurfaceTexture surfaceTexture = {0};
    wgpuSurfaceGetCurrentTexture(g_surface, &surfaceTexture);

    if (s_renderLogCount < 5) {
        LOGI("render_frame #%d: getTexture status=%d, texture=%p",
             s_renderLogCount, (int)surfaceTexture.status, (void *)surfaceTexture.texture);
    }

    if (surfaceTexture.status == WGPUSurfaceGetCurrentTextureStatus_Timeout ||
        surfaceTexture.status == WGPUSurfaceGetCurrentTextureStatus_Outdated ||
        surfaceTexture.status == WGPUSurfaceGetCurrentTextureStatus_SuccessSuboptimal) {
        WGPUSurfaceConfiguration config = {
            .nextInChain = NULL,
            .device = g_device,
            .format = g_surfaceFormat,
            .usage = WGPUTextureUsage_RenderAttachment,
            .width = g_surfaceWidth,
            .height = g_surfaceHeight,
            .viewFormatCount = 0,
            .viewFormats = NULL,
            .alphaMode = g_surfaceAlphaMode,
            .presentMode = WGPUPresentMode_Fifo,
        };
        wgpuSurfaceConfigure(g_surface, &config);
        if (surfaceTexture.texture) {
            wgpuTextureRelease(surfaceTexture.texture);
            surfaceTexture.texture = NULL;
        }
        wgpuSurfaceGetCurrentTexture(g_surface, &surfaceTexture);
    }

    if (!surfaceTexture.texture ||
        (surfaceTexture.status != WGPUSurfaceGetCurrentTextureStatus_SuccessOptimal &&
         surfaceTexture.status != WGPUSurfaceGetCurrentTextureStatus_SuccessSuboptimal)) {
        if (s_renderLogCount < 5) {
            LOGW("render_frame #%d failed: invalid texture or status=%d",
                 s_renderLogCount, (int)surfaceTexture.status);
        }
        if (surfaceTexture.texture) {
            wgpuTextureRelease(surfaceTexture.texture);
        }
        return false;
    }

    WGPUTextureViewDescriptor viewDesc = {
        .nextInChain = NULL,
        .label = WGPU_STR("Surface Texture View"),
        .format = g_surfaceFormat,
        .dimension = WGPUTextureViewDimension_2D,
        .baseMipLevel = 0,
        .mipLevelCount = 1,
        .baseArrayLayer = 0,
        .arrayLayerCount = 1,
        .aspect = WGPUTextureAspect_All,
    };
    WGPUTextureView targetView = wgpuTextureCreateView(surfaceTexture.texture, &viewDesc);

    WGPUCommandEncoderDescriptor encDesc = {
        .nextInChain = NULL,
        .label = WGPU_STR("Clear Command Encoder"),
    };
    WGPUCommandEncoder encoder = wgpuDeviceCreateCommandEncoder(g_device, &encDesc);

    WGPURenderPassColorAttachment colorAttachment = {
        .nextInChain = NULL,
        .view = targetView,
        .depthSlice = WGPU_DEPTH_SLICE_UNDEFINED,
        .resolveTarget = NULL,
        .loadOp = WGPULoadOp_Clear,
        .storeOp = WGPUStoreOp_Store,
        .clearValue = (WGPUColor){ .r = (double)r, .g = (double)g, .b = (double)b, .a = (double)a },
    };

    WGPURenderPassDescriptor passDesc = {
        .nextInChain = NULL,
        .label = WGPU_STR("Clear Render Pass"),
        .colorAttachmentCount = 1,
        .colorAttachments = &colorAttachment,
        .depthStencilAttachment = NULL,
        .occlusionQuerySet = NULL,
        .timestampWrites = NULL,
    };

    WGPURenderPassEncoder pass = wgpuCommandEncoderBeginRenderPass(encoder, &passDesc);
    wgpuRenderPassEncoderEnd(pass);
    wgpuRenderPassEncoderRelease(pass);

    WGPUCommandBufferDescriptor cmdDesc = {
        .nextInChain = NULL,
        .label = WGPU_STR("Clear Command Buffer"),
    };
    WGPUCommandBuffer cmd = wgpuCommandEncoderFinish(encoder, &cmdDesc);
    wgpuCommandEncoderRelease(encoder);

    wgpuQueueSubmit(g_queue, 1, &cmd);
    wgpuCommandBufferRelease(cmd);

    wgpuTextureViewRelease(targetView);

    WGPUStatus presentStatus = wgpuSurfacePresent(g_surface);
    if (s_renderLogCount < 5) {
        LOGI("surfacePresent #%d: status=%d", s_renderLogCount, (int)presentStatus);
        s_renderLogCount++;
    }

    wgpuTextureRelease(surfaceTexture.texture);
    return (presentStatus == WGPUStatus_Success);
}

void wgpu_backend_resize(int width, int height)
{
    if (width <= 0 || height <= 0) return;
    g_surfaceWidth = (uint32_t)width;
    g_surfaceHeight = (uint32_t)height;

    if (g_bWgpuReady && g_surface && g_device) {
        WGPUSurfaceConfiguration config = {
            .nextInChain = NULL,
            .device = g_device,
            .format = g_surfaceFormat,
            .usage = WGPUTextureUsage_RenderAttachment,
            .width = g_surfaceWidth,
            .height = g_surfaceHeight,
            .viewFormatCount = 0,
            .viewFormats = NULL,
            .alphaMode = g_surfaceAlphaMode,
            .presentMode = WGPUPresentMode_Fifo,
        };
        wgpuSurfaceConfigure(g_surface, &config);
        LOGI("wgpu_backend_resize: surface reconfigured to %ux%u", g_surfaceWidth, g_surfaceHeight);
    }
}

void wgpu_backend_shutdown(void)
{
    LOGI("wgpu_backend_shutdown: releasing graphics resources...");
    g_bWgpuReady = false;

    if (g_queue) {
        wgpuQueueRelease(g_queue);
        g_queue = NULL;
    }
    if (g_device) {
        wgpuDeviceRelease(g_device);
        g_device = NULL;
    }
    if (g_adapter) {
        wgpuAdapterRelease(g_adapter);
        g_adapter = NULL;
    }
    if (g_surface) {
        wgpuSurfaceRelease(g_surface);
        g_surface = NULL;
    }
    if (g_instance) {
        wgpuInstanceRelease(g_instance);
        g_instance = NULL;
    }

    if (g_bUseEglFallback) {
        if (g_eglDisplay != EGL_NO_DISPLAY) {
            eglMakeCurrent(g_eglDisplay, EGL_NO_SURFACE, EGL_NO_SURFACE, EGL_NO_CONTEXT);
            if (g_eglContext != EGL_NO_CONTEXT) eglDestroyContext(g_eglDisplay, g_eglContext);
            if (g_eglSurface != EGL_NO_SURFACE) eglDestroySurface(g_eglDisplay, g_eglSurface);
            eglTerminate(g_eglDisplay);
        }
        g_eglDisplay = EGL_NO_DISPLAY;
        g_eglSurface = EGL_NO_SURFACE;
        g_eglContext = EGL_NO_CONTEXT;
        g_bUseEglFallback = false;
    }

    LOGI("wgpu_backend_shutdown completed.");
}

/* --- D3D8 renderer accessors (see wgpu_backend.h) --- */

int wgpu_backend_is_wgpu(void)
{
    return g_bWgpuReady && g_surface && g_device && g_queue;
}

void *wgpu_backend_device(void) { return (void *)g_device; }
void *wgpu_backend_queue(void) { return (void *)g_queue; }
int wgpu_backend_surface_format(void) { return (int)g_surfaceFormat; }

void wgpu_backend_surface_size(int *width, int *height)
{
    if (width) *width = (int)g_surfaceWidth;
    if (height) *height = (int)g_surfaceHeight;
}

void *wgpu_backend_acquire_texture(void)
{
    if (!wgpu_backend_is_wgpu()) return NULL;
    WGPUSurfaceTexture surfaceTexture = {0};
    wgpuSurfaceGetCurrentTexture(g_surface, &surfaceTexture);
    if (surfaceTexture.status == WGPUSurfaceGetCurrentTextureStatus_Timeout ||
        surfaceTexture.status == WGPUSurfaceGetCurrentTextureStatus_Outdated ||
        surfaceTexture.status == WGPUSurfaceGetCurrentTextureStatus_SuccessSuboptimal) {
        WGPUSurfaceConfiguration config = {
            .nextInChain = NULL,
            .device = g_device,
            .format = g_surfaceFormat,
            .usage = WGPUTextureUsage_RenderAttachment,
            .width = g_surfaceWidth,
            .height = g_surfaceHeight,
            .viewFormatCount = 0,
            .viewFormats = NULL,
            .alphaMode = g_surfaceAlphaMode,
            .presentMode = WGPUPresentMode_Fifo,
        };
        wgpuSurfaceConfigure(g_surface, &config);
        if (surfaceTexture.texture) {
            wgpuTextureRelease(surfaceTexture.texture);
            surfaceTexture.texture = NULL;
        }
        wgpuSurfaceGetCurrentTexture(g_surface, &surfaceTexture);
    }
    if (!surfaceTexture.texture ||
        (surfaceTexture.status != WGPUSurfaceGetCurrentTextureStatus_SuccessOptimal &&
         surfaceTexture.status != WGPUSurfaceGetCurrentTextureStatus_SuccessSuboptimal)) {
        static int s_logCount = 0;
        if (s_logCount++ < 5) LOGW("acquire_texture failed: status=%d", (int)surfaceTexture.status);
        if (surfaceTexture.texture) wgpuTextureRelease(surfaceTexture.texture);
        return NULL;
    }
    return (void *)surfaceTexture.texture;
}

int wgpu_backend_present_surface(void)
{
    if (!wgpu_backend_is_wgpu()) return 0;
    return wgpuSurfacePresent(g_surface) == WGPUStatus_Success;
}
