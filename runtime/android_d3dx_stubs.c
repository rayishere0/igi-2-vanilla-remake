#include "igi2.h"

/* The legacy Direct3D 8 render path is not the Android renderer. These ABI
 * placeholders keep the Stage 1 Android link complete until the wgpu backend
 * replaces the D3DX call sites. */
int D3DXAssembleShader(void) { return 0; }
int D3DXCheckTextureRequirements(void) { return 0; }
int D3DXCreateTextureFromFileInMemoryEx(void) { return 0; }
int D3DXLoadSurfaceFromFileInMemory(void) { return 0; }
int D3DXLoadSurfaceFromMemory(void) { return 0; }
int D3DXMatrixInverse(void) { return 0; }
int D3DXMatrixLookAtLH(void) { return 0; }
int D3DXMatrixMultiply(void) { return 0; }
int D3DXMatrixTranspose(void) { return 0; }
int D3DXVec4Transform(void) { return 0; }
