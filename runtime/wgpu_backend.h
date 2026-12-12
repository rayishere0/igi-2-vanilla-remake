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

/* Shutdown and release all graphics resources. */
void wgpu_backend_shutdown(void);

#ifdef __cplusplus
}
#endif
