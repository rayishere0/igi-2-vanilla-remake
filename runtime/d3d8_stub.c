/* runtime/d3d8_stub.c -- D3D8 abstraction backend for ARM64 Android.
 *
 * Stage 3 Milestone 1: Routes device creation and presentation to the real wgpu backend
 * (with automatic EGL/GLES3 fallback), clearing and presenting Cornflower Blue frames.
 */

#include "igi2.h"
#include "d3d8_abstraction.h"
#include "wgpu_backend.h"
#include <stdio.h>

struct D3D8_Device {
    int dummy;
};

static D3D8_Device g_static_d3d8_device;

static int wgpu_d3d8_create_device(void **ppDevice) {
    if (ppDevice) {
        *ppDevice = &g_static_d3d8_device;
    }
    g_d3d8_device = &g_static_d3d8_device;
    return 0;
}

static void wgpu_d3d8_release_device(D3D8_Device *pDevice) {
    (void)pDevice;
    wgpu_backend_shutdown();
    g_d3d8_device = NULL;
}

static int wgpu_d3d8_reset(D3D8_Device *pDevice) {
    (void)pDevice;
    return 0;
}

static void wgpu_d3d8_present(D3D8_Device *pDevice) {
    (void)pDevice;
    /* Milestone 1: Non-black clear frame (Cornflower Blue: RGBA 0.392, 0.584, 0.929, 1.0) */
    wgpu_backend_render_frame(0.392f, 0.584f, 0.929f, 1.0f);
}

static void stub_set_render_state(D3D8_Device *dev, D3DRENDERSTATETYPE state, unsigned int val) {
    (void)dev; (void)state; (void)val;
}
static void stub_set_texture_stage_state(D3D8_Device *dev, unsigned int stage, D3DTEXTURESTAGESTATETYPE type, unsigned int val) {
    (void)dev; (void)stage; (void)type; (void)val;
}

static int stub_create_vertex_buffer(D3D8_Device *dev, unsigned int length, unsigned int usage, unsigned int fvf, D3DPOOL pool, D3D8_VertexBuffer **ppVB) {
    (void)dev; (void)length; (void)usage; (void)fvf; (void)pool; (void)ppVB;
    return -1;
}
static void stub_release_vertex_buffer(D3D8_VertexBuffer *pVB) { (void)pVB; }
static int stub_lock_vertex_buffer(D3D8_VertexBuffer *pVB, unsigned int offset, unsigned int size, void **ppData, unsigned int flags) {
    (void)pVB; (void)offset; (void)size; (void)ppData; (void)flags;
    return -1;
}
static void stub_unlock_vertex_buffer(D3D8_VertexBuffer *pVB) { (void)pVB; }

static int stub_create_index_buffer(D3D8_Device *dev, unsigned int length, unsigned int usage, D3DFORMAT format, D3DPOOL pool, D3D8_IndexBuffer **ppIB) {
    (void)dev; (void)length; (void)usage; (void)format; (void)pool; (void)ppIB;
    return -1;
}
static void stub_release_index_buffer(D3D8_IndexBuffer *pIB) { (void)pIB; }
static int stub_lock_index_buffer(D3D8_IndexBuffer *pIB, unsigned int offset, unsigned int size, void **ppData, unsigned int flags) {
    (void)pIB; (void)offset; (void)size; (void)ppData; (void)flags;
    return -1;
}
static void stub_unlock_index_buffer(D3D8_IndexBuffer *pIB) { (void)pIB; }

static int stub_create_texture(D3D8_Device *dev, unsigned int w, unsigned int h, unsigned int levels, unsigned int usage, D3DFORMAT format, D3DPOOL pool, D3D8_Texture **ppTex) {
    (void)dev; (void)w; (void)h; (void)levels; (void)usage; (void)format; (void)pool; (void)ppTex;
    return -1;
}
static void stub_release_texture(D3D8_Texture *pTex) { (void)pTex; }
static int stub_set_texture(D3D8_Device *dev, unsigned int stage, D3D8_Texture *pTex) {
    (void)dev; (void)stage; (void)pTex;
    return 0;
}

static int stub_draw_primitive(D3D8_Device *dev, unsigned int primType, unsigned int startVertex, unsigned int primCount) {
    (void)dev; (void)primType; (void)startVertex; (void)primCount;
    return 0;
}
static int stub_draw_indexed_primitive(D3D8_Device *dev, unsigned int primType, int baseVertexIndex, unsigned int minVertexIndex, unsigned int numVertices, unsigned int startIndex, unsigned int primCount) {
    (void)dev; (void)primType; (void)baseVertexIndex; (void)minVertexIndex; (void)numVertices; (void)startIndex; (void)primCount;
    return 0;
}

struct D3D8_Backend g_d3d8_backend = {
    wgpu_d3d8_create_device,
    wgpu_d3d8_release_device,
    wgpu_d3d8_reset,
    wgpu_d3d8_present,
    stub_set_render_state,
    stub_set_texture_stage_state,
    stub_create_vertex_buffer,
    stub_release_vertex_buffer,
    stub_lock_vertex_buffer,
    stub_unlock_vertex_buffer,
    stub_create_index_buffer,
    stub_release_index_buffer,
    stub_lock_index_buffer,
    stub_unlock_index_buffer,
    stub_create_texture,
    stub_release_texture,
    stub_set_texture,
    stub_draw_primitive,
    stub_draw_indexed_primitive,
};

D3D8_Device *g_d3d8_device = &g_static_d3d8_device;
