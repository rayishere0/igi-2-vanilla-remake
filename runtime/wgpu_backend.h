#pragma once

#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

/* Initialize the wgpu graphics context using the given ANativeWindow.
 * Falls back automatically to EGL/GLES3 if Vulkan/wgpu is unavailable.
 * Returns 1 on success, 0 on failure. */
int wgpu_backend_init(void *native_window, int width, int height);

/* Check if the graphics backend is initialized and ready to render. */
int wgpu_backend_is_initialized(void);

/* Render a frame with a clear color. Returns 1 on successful present, 0 on failure. */
int wgpu_backend_render_frame(float r, float g, float b, float a);

/* Resize or reconfigure the swapchain surface. */
void wgpu_backend_resize(int width, int height);

/* --- Accessors for the D3D8 renderer (runtime/android_d3d8_wgpu.c) ---
 * The backend owns the instance/surface/adapter/device/queue and the window
 * lifecycle; the renderer owns every other GPU object. Handles are returned
 * as void* so callers need not include webgpu.h just to ask.
 * wgpu_backend_is_wgpu() is 0 on the EGL/GLES3 fallback: that path is a
 * diagnostic clear only and cannot render the D3D8 pipeline, so the renderer
 * must refuse to draw on it rather than pretend. */
int wgpu_backend_is_wgpu(void);
void *wgpu_backend_device(void);        /* WGPUDevice */
void *wgpu_backend_queue(void);         /* WGPUQueue */
int wgpu_backend_surface_format(void);  /* WGPUTextureFormat */
void wgpu_backend_surface_size(int *width, int *height);
/* Acquire the current swapchain texture (WGPUTexture), reconfiguring once on
 * Timeout/Outdated/Suboptimal. NULL when unavailable. Caller releases the
 * texture after wgpu_backend_present_surface(). */
void *wgpu_backend_acquire_texture(void);
int wgpu_backend_present_surface(void);

/* Shutdown and release all graphics resources. */
void wgpu_backend_shutdown(void);

#ifdef __cplusplus
}
#endif
