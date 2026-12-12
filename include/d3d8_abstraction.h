#pragma once

/* Direct3D 8 abstraction layer for ARM64 Android port.
 *
 * The game uses Direct3D 8 COM interfaces extensively through lpVtbl calls.
 * This header defines an abstract interface that the platform layer implements
 * on top of wgpu/Vulkan/OpenGL ES. Ray must fill in the real implementation;
 * these stubs compile but do nothing visible (black screen until implemented).
 *
 * Design: instead of calling IDirect3DDevice8->lpVtbl->SetRenderState(...)
 * directly, the game calls g_d3d8.set_render_state(...). The platform backend
 * maps each call to the equivalent wgpu/Vulkan operation.
 */

#include <stddef.h>
#include <stdint.h>

/* D3D types come from igi2_types.h (included via igi2.h) */
#if defined(__ANDROID__) || defined(ANDROID)
#include "generated/igi2_types.android.h"
#else
#include "generated/igi2_types.h"
#endif

/* D3DFVF is not defined in igi2_types.h — DirectX 8 defines it as DWORD */
#ifndef D3DFVF
typedef uint32_t D3DFVF;
#endif

/* D3D8 vector types - only needed on Windows, where igi2_types.h leaves _D3DVECTOR
   forward-declared.  On Android it is already defined in igi2_types.android.h. */
#if !defined(__ANDROID__) && !defined(ANDROID)
typedef struct _D3DVECTOR {
    float x, y, z;
} D3DVECTOR, *LPD3DVECTOR;

typedef struct _D3DVECTOR D3DXVECTOR3;
#endif

typedef struct D3D8_Device       D3D8_Device;
typedef struct D3D8_VertexBuffer D3D8_VertexBuffer;
typedef struct D3D8_IndexBuffer  D3D8_IndexBuffer;
typedef struct D3D8_Texture      D3D8_Texture;
typedef struct D3D8_Surface      D3D8_Surface;
typedef struct D3D8_StateBlock   D3D8_StateBlock;

/* ===== Platform backend: implemented by Ray for wgpu/Vulkan ===== */

/* Device lifecycle */
typedef int  (*D3D8_CreateDevice_t)(void **ppDevice);
typedef void (*D3D8_ReleaseDevice_t)(D3D8_Device *pDevice);
typedef int  (*D3D8_Reset_t)(D3D8_Device *pDevice);
typedef void (*D3D8_Present_t)(D3D8_Device *pDevice);

/* Render state */
typedef void (*D3D8_SetRenderState_t)(D3D8_Device *pDevice, D3DRENDERSTATETYPE state, uint32_t value);

/* Texture stage state */
typedef void (*D3D8_SetTextureStageState_t)(D3D8_Device *pDevice, uint32_t stage, D3DTEXTURESTAGESTATETYPE type, uint32_t value);

/* Vertex buffers */
typedef int  (*D3D8_CreateVertexBuffer_t)(D3D8_Device *pDevice, uint32_t length, uint32_t usage, D3DFVF fvf, D3DPOOL pool, D3D8_VertexBuffer **ppVB);
typedef void (*D3D8_ReleaseVertexBuffer_t)(D3D8_VertexBuffer *pVB);
typedef int  (*D3D8_LockVertexBuffer_t)(D3D8_VertexBuffer *pVB, uint32_t offset, uint32_t size, void **ppData, uint32_t flags);
typedef void (*D3D8_UnlockVertexBuffer_t)(D3D8_VertexBuffer *pVB);

/* Index buffers */
typedef int  (*D3D8_CreateIndexBuffer_t)(D3D8_Device *pDevice, uint32_t length, uint32_t usage, D3DFORMAT format, D3DPOOL pool, D3D8_IndexBuffer **ppIB);
typedef void (*D3D8_ReleaseIndexBuffer_t)(D3D8_IndexBuffer *pIB);
typedef int  (*D3D8_LockIndexBuffer_t)(D3D8_IndexBuffer *pIB, uint32_t offset, uint32_t size, void **ppData, uint32_t flags);
typedef void (*D3D8_UnlockIndexBuffer_t)(D3D8_IndexBuffer *pIB);

/* Textures */
typedef int  (*D3D8_CreateTexture_t)(D3D8_Device *pDevice, uint32_t width, uint32_t height, uint32_t levels, uint32_t usage, D3DFORMAT format, D3DPOOL pool, D3D8_Texture **ppTexture);
typedef void (*D3D8_ReleaseTexture_t)(D3D8_Texture *pTexture);
typedef int  (*D3D8_SetTexture_t)(D3D8_Device *pDevice, uint32_t stage, D3D8_Texture *pTexture);

/* Draw */
typedef int  (*D3D8_DrawPrimitive_t)(D3D8_Device *pDevice, uint32_t primType, uint32_t startVertex, uint32_t primCount);
typedef int  (*D3D8_DrawIndexedPrimitive_t)(D3D8_Device *pDevice, uint32_t primType, int32_t baseVertexIndex, uint32_t minVertexIndex, uint32_t numVertices, uint32_t startIndex, uint32_t primCount);

/* ===== Global backend table ===== */

struct D3D8_Backend {
    D3D8_CreateDevice_t        create_device;
    D3D8_ReleaseDevice_t       release_device;
    D3D8_Reset_t               reset;
    D3D8_Present_t             present;

    D3D8_SetRenderState_t      set_render_state;
    D3D8_SetTextureStageState_t set_texture_stage_state;

    D3D8_CreateVertexBuffer_t  create_vertex_buffer;
    D3D8_ReleaseVertexBuffer_t release_vertex_buffer;
    D3D8_LockVertexBuffer_t    lock_vertex_buffer;
    D3D8_UnlockVertexBuffer_t  unlock_vertex_buffer;

    D3D8_CreateIndexBuffer_t   create_index_buffer;
    D3D8_ReleaseIndexBuffer_t  release_index_buffer;
    D3D8_LockIndexBuffer_t     lock_index_buffer;
    D3D8_UnlockIndexBuffer_t   unlock_index_buffer;

    D3D8_CreateTexture_t       create_texture;
    D3D8_ReleaseTexture_t      release_texture;
    D3D8_SetTexture_t          set_texture;

    D3D8_DrawPrimitive_t       draw_primitive;
    D3D8_DrawIndexedPrimitive_t draw_indexed_primitive;
};

extern struct D3D8_Backend g_d3d8_backend;
extern D3D8_Device          *g_d3d8_device;

/* ===== Convenience inline wrappers ===== */

static inline int d3d8_create_device(void **ppDevice) {
    return g_d3d8_backend.create_device ? g_d3d8_backend.create_device(ppDevice) : -1;
}
static inline void d3d8_release_device(D3D8_Device *pDevice) {
    if (g_d3d8_backend.release_device) g_d3d8_backend.release_device(pDevice);
}
static inline void d3d8_set_render_state(D3D8_Device *dev, D3DRENDERSTATETYPE state, uint32_t val) {
    if (g_d3d8_backend.set_render_state) g_d3d8_backend.set_render_state(dev, state, val);
}
static inline void d3d8_set_texture_stage_state(D3D8_Device *dev, uint32_t stage, D3DTEXTURESTAGESTATETYPE type, uint32_t val) {
    if (g_d3d8_backend.set_texture_stage_state) g_d3d8_backend.set_texture_stage_state(dev, stage, type, val);
}
