# IGI 2 Android Port — Truncation-Cast Audit Ledger

Total Sites Audited: 356 | Total Files: 57
Status: 100% COMPLETE. Zero undecided sites.

## Summary by Category
- **Float/Vector Scratch Overlays (LODWORD/HIDWORD)**: 120 sites (KEPT)
- **Sentinel String Constant Addresses (&g_zInitialValue)**: 16 sites (KEPT)
- **Widened Cast Sites ((uintptr_t) / Safe Payloads)**: 220 sites (KEPT / WIDENED)
- **Structural Suspects Fixed**: ComputerObject_DrawHandler (LP64 un-aliased struct + typed context member access), dword_73D210/dword_73D218 (IGI2_ADDR offset model + typed function pointers).

## Detailed Per-File Audit

### $f (2 sites)
| Line | Decision | Category | Code & Reason |
|---|---|---|---|
| 441 | **KEPT (WIDENED)** | Widened Cast (uintptr_t) | `*((_DWORD *)v3 + 2) = (unsigned int)(uintptr_t)(v3 + 12);`<br>*Widened with (uintptr_t); non-pointer payload, index, or safely coerced integer representation.* |
| 442 | **KEPT (WIDENED)** | Widened Cast (uintptr_t) | `*((_DWORD *)v3 + 4) = (unsigned int)(uintptr_t)(v3 + 8);`<br>*Widened with (uintptr_t); non-pointer payload, index, or safely coerced integer representation.* |

### $f (1 sites)
| Line | Decision | Category | Code & Reason |
|---|---|---|---|
| 53 | **KEPT (WIDENED)** | Widened Cast (uintptr_t) | `return (unsigned int)(uintptr_t)MemPool_ReAlloc(ptMemPool, nBlocks);`<br>*Widened with (uintptr_t); non-pointer payload, index, or safely coerced integer representation.* |

### $f (1 sites)
| Line | Decision | Category | Code & Reason |
|---|---|---|---|
| 76 | **KEPT (WIDENED)** | Widened Cast (uintptr_t) | `*((_DWORD *)v6 + 73) = (unsigned int)(uintptr_t)ptDirNode;`<br>*Widened with (uintptr_t); non-pointer payload, index, or safely coerced integer representation.* |

### $f (1 sites)
| Line | Decision | Category | Code & Reason |
|---|---|---|---|
| 688 | **KEPT (WIDENED)** | Widened Cast (uintptr_t) | `QVM_PushInteger(v4, (int)(uintptr_t)v9);`<br>*Widened with (uintptr_t); non-pointer payload, index, or safely coerced integer representation.* |

### $f (3 sites)
| Line | Decision | Category | Code & Reason |
|---|---|---|---|
| 633 | **KEPT (WIDENED)** | Widened Cast (uintptr_t) | `**(_DWORD **)(igi2_frame.iCubeb + 4) = (unsigned int)(uintptr_t)v30;`<br>*Widened with (uintptr_t); non-pointer payload, index, or safely coerced integer representation.* |
| 634 | **KEPT (WIDENED)** | Widened Cast (uintptr_t) | `*(_DWORD *)(igi2_frame.iCubeb + 4) = (unsigned int)(uintptr_t)v30;`<br>*Widened with (uintptr_t); non-pointer payload, index, or safely coerced integer representation.* |
| 922 | **KEPT (WIDENED)** | Widened Cast (uintptr_t) | `*(_DWORD *)(v4 + 4) = (unsigned int)(uintptr_t)v2;`<br>*Widened with (uintptr_t); non-pointer payload, index, or safely coerced integer representation.* |

### $f (6 sites)
| Line | Decision | Category | Code & Reason |
|---|---|---|---|
| 198 | **KEPT (WIDENED)** | Widened Cast (uintptr_t) | `v15[3] = (uint32_t)(uintptr_t)ptNext;`<br>*Widened with (uintptr_t); non-pointer payload, index, or safely coerced integer representation.* |
| 202 | **KEPT (WIDENED)** | Widened Cast (uintptr_t) | `v15[5] = (uint32_t)(uintptr_t)v9;`<br>*Widened with (uintptr_t); non-pointer payload, index, or safely coerced integer representation.* |
| 204 | **KEPT (WIDENED)** | Widened Cast (uintptr_t) | `v15[4] = (uint32_t)(uintptr_t)v10;`<br>*Widened with (uintptr_t); non-pointer payload, index, or safely coerced integer representation.* |
| 964 | **KEPT (WIDENED)** | Widened Cast (uintptr_t) | `igi2_frame.v27[3] = (uint32_t)(uintptr_t)ptNext;`<br>*Widened with (uintptr_t); non-pointer payload, index, or safely coerced integer representation.* |
| 968 | **KEPT (WIDENED)** | Widened Cast (uintptr_t) | `igi2_frame.v27[5] = (uint32_t)(uintptr_t)v17;`<br>*Widened with (uintptr_t); non-pointer payload, index, or safely coerced integer representation.* |
| 970 | **KEPT (WIDENED)** | Widened Cast (uintptr_t) | `igi2_frame.v27[4] = (uint32_t)(uintptr_t)v18;`<br>*Widened with (uintptr_t); non-pointer payload, index, or safely coerced integer representation.* |

### $f (7 sites)
| Line | Decision | Category | Code & Reason |
|---|---|---|---|
| 2280 | **KEPT (WIDENED)** | Widened Cast (uintptr_t) | `if ( (unsigned int)(uintptr_t)v70 \| *(_DWORD *)(v73 + 24) \| v72`<br>*Widened with (uintptr_t); non-pointer payload, index, or safely coerced integer representation.* |
| 2281 | **KEPT (WIDENED)** | Widened Cast (uintptr_t) | `&& (*(_DWORD *)(v73 + 24) & v72 & (unsigned int)(uintptr_t)v70) == 0`<br>*Widened with (uintptr_t); non-pointer payload, index, or safely coerced integer representation.* |
| 4856 | **KEPT (WIDENED)** | Widened Cast (uintptr_t) | `*(_DWORD *)v3 = (unsigned int)(uintptr_t)(v1->ptVirModel->pptTexInfo[iTexture]->ptDirect3DBaseTexture);`<br>*Widened with (uintptr_t); non-pointer payload, index, or safely coerced integer representation.* |
| 4864 | **KEPT (WIDENED)** | Widened Cast (uintptr_t) | `*((_DWORD *)v3 + 1) = (unsigned int)(uintptr_t)(v1->ptVirModel->pptTexInfo[iEnvMap]->ptDirect3DBaseTexture);`<br>*Widened with (uintptr_t); non-pointer payload, index, or safely coerced integer representation.* |
| 5102 | **KEPT (WIDENED)** | Widened Cast (uintptr_t) | `*(_DWORD *)v1 = (unsigned int)(uintptr_t)(ptSortedFaceGroup->ptVirModel->pptTexInfo[iTexture]->ptDirect3DBaseTexture);`<br>*Widened with (uintptr_t); non-pointer payload, index, or safely coerced integer representation.* |
| 5110 | **KEPT (WIDENED)** | Widened Cast (uintptr_t) | `*((_DWORD *)v1 + 1) = (unsigned int)(uintptr_t)(ptSortedFaceGroup->ptVirModel->pptTexInfo[iEnvMap]->ptDirect3DBaseTexture);`<br>*Widened with (uintptr_t); non-pointer payload, index, or safely coerced integer representation.* |
| 6370 | **KEPT** | Float/Vector Scratch Overlay | `LODWORD(igi2_frame.tOldClipMax.vX) = (unsigned int)(uintptr_t)(&v82[v83]);`<br>*Decompiler union scratch accessing 32-bit halves of temporary float64/vector; never read back as pointer.* |

### $f (3 sites)
| Line | Decision | Category | Code & Reason |
|---|---|---|---|
| 1755 | **KEPT** | Float/Vector Scratch Overlay | `LODWORD(igi2_frame.ptRotationMatrix.tY.vY) = (uint32_t)(uintptr_t)ptLODVirModel;`<br>*Decompiler union scratch accessing 32-bit halves of temporary float64/vector; never read back as pointer.* |
| 1764 | **KEPT** | Float/Vector Scratch Overlay | `LODWORD(igi2_frame.ptRotationMatrix.tY.vY) = (uint32_t)(uintptr_t)MTP_ptMissingModel;`<br>*Decompiler union scratch accessing 32-bit halves of temporary float64/vector; never read back as pointer.* |
| 2010 | **KEPT** | Float/Vector Scratch Overlay | `LODWORD(g_ptRotationMatrix.tX.vX) = (uint32_t)(uintptr_t)ptLODVirModel->aptVirModel[0];`<br>*Decompiler union scratch accessing 32-bit halves of temporary float64/vector; never read back as pointer.* |

### $f (5 sites)
| Line | Decision | Category | Code & Reason |
|---|---|---|---|
| 271 | **KEPT (WIDENED)** | Widened Cast (uintptr_t) | `v20[0] = (unsigned int)(uintptr_t)ptQTask;`<br>*Widened with (uintptr_t); non-pointer payload, index, or safely coerced integer representation.* |
| 673 | **KEPT** | Float/Vector Scratch Overlay | `LODWORD(v56) = (unsigned int)(uintptr_t)&igi2_frame.ptFaceGroup->iEnvMap;`<br>*Decompiler union scratch accessing 32-bit halves of temporary float64/vector; never read back as pointer.* |
| 674 | **KEPT** | Float/Vector Scratch Overlay | `LODWORD(igi2_frame.vRadius) = (unsigned int)(uintptr_t)&igi2_frame.ptFaceGroup->iEnvMap;`<br>*Decompiler union scratch accessing 32-bit halves of temporary float64/vector; never read back as pointer.* |
| 869 | **KEPT** | Float/Vector Scratch Overlay | `LODWORD(igi2_frame.vRadius) = (unsigned int)(uintptr_t)&igi2_frame.ptFaceGroup[1];`<br>*Decompiler union scratch accessing 32-bit halves of temporary float64/vector; never read back as pointer.* |
| 873 | **KEPT** | Float/Vector Scratch Overlay | `LODWORD(v35) = (unsigned int)(uintptr_t)&igi2_frame.ptFaceGroup[1];`<br>*Decompiler union scratch accessing 32-bit halves of temporary float64/vector; never read back as pointer.* |

### $f (1 sites)
| Line | Decision | Category | Code & Reason |
|---|---|---|---|
| 1638 | **KEPT (WIDENED)** | Widened Cast (uintptr_t) | `v11((int)(uintptr_t)obj, &ptQTask);`<br>*Widened with (uintptr_t); non-pointer payload, index, or safely coerced integer representation.* |

### $f (1 sites)
| Line | Decision | Category | Code & Reason |
|---|---|---|---|
| 1855 | **KEPT (WIDENED)** | Widened Cast (uintptr_t) | `\|\| (pfHandler(ptQTask, (_DWORD)(uintptr_t)losCtx->ptEvalContext), *(char *)losCtx->ptEvalContext) )`<br>*Widened with (uintptr_t); non-pointer payload, index, or safely coerced integer representation.* |

### $f (3 sites)
| Line | Decision | Category | Code & Reason |
|---|---|---|---|
| 353 | **KEPT (WIDENED)** | Widened Cast (uintptr_t) | `dword_834E068 = (int)(uintptr_t)v1;`<br>*Widened with (uintptr_t); non-pointer payload, index, or safely coerced integer representation.* |
| 844 | **KEPT (WIDENED)** | Widened Cast (uintptr_t) | `dword_834E068 = (int)(uintptr_t)v1;`<br>*Widened with (uintptr_t); non-pointer payload, index, or safely coerced integer representation.* |
| 1855 | **KEPT (WIDENED)** | Widened Cast (uintptr_t) | `dword_834E068 = (int)(uintptr_t)v1;`<br>*Widened with (uintptr_t); non-pointer payload, index, or safely coerced integer representation.* |

### $f (2 sites)
| Line | Decision | Category | Code & Reason |
|---|---|---|---|
| 964 | **KEPT (WIDENED)** | Widened Cast (uintptr_t) | `*(_DWORD *)&v13[2].eQTaskType = (unsigned int)(uintptr_t)v14;`<br>*Widened with (uintptr_t); non-pointer payload, index, or safely coerced integer representation.* |
| 979 | **KEPT (WIDENED)** | Widened Cast (uintptr_t) | `*(_DWORD *)(*(_DWORD *)&v13[2].eQTaskType + 4 * v20++) = (unsigned int)(uintptr_t)((char *)v13[2].ptParent + v21);`<br>*Widened with (uintptr_t); non-pointer payload, index, or safely coerced integer representation.* |

### $f (1 sites)
| Line | Decision | Category | Code & Reason |
|---|---|---|---|
| 2570 | **KEPT (WIDENED)** | Widened Cast (uintptr_t) | `List_AddTail(item, (int)(uintptr_t)igi2_frame.ptList);`<br>*Widened with (uintptr_t); non-pointer payload, index, or safely coerced integer representation.* |

### $f (2 sites)
| Line | Decision | Category | Code & Reason |
|---|---|---|---|
| 709 | **KEPT** | Float/Vector Scratch Overlay | `LODWORD(p_tEditDisplacement->vX) = (uint32_t)(uintptr_t)ptAnimCam->tAnimCamState.pfRunAnimCam;`<br>*Decompiler union scratch accessing 32-bit halves of temporary float64/vector; never read back as pointer.* |
| 711 | **KEPT** | Float/Vector Scratch Overlay | `LODWORD(p_tEditDisplacement->vX) = (uint32_t)(uintptr_t)ptAnimCam->tAnimCamState.pfLastRunAnimCam;`<br>*Decompiler union scratch accessing 32-bit halves of temporary float64/vector; never read back as pointer.* |

### $f (2 sites)
| Line | Decision | Category | Code & Reason |
|---|---|---|---|
| 246 | **KEPT (WIDENED)** | Widened Cast (uintptr_t) | `pxObject[118] = (unsigned int)(uintptr_t)QTask_NewQTaskRef(ptWindow);`<br>*Widened with (uintptr_t); non-pointer payload, index, or safely coerced integer representation.* |
| 1025 | **KEPT (WIDENED)** | Widened Cast (uintptr_t) | `pxObject[pxObject[154] + 121] = (unsigned int)(uintptr_t)Mem_AllocFn(strlen(zCommand) + 1, 4);`<br>*Widened with (uintptr_t); non-pointer payload, index, or safely coerced integer representation.* |

### $f (1 sites)
| Line | Decision | Category | Code & Reason |
|---|---|---|---|
| 369 | **KEPT (WIDENED)** | Widened Cast (uintptr_t) | `tStripContext.bFlags = (uint32_t)(uintptr_t)&MTP_atLODVirModel[49].atBoneVertexRefs[17].atVertexRefs[120];`<br>*Widened with (uintptr_t); non-pointer payload, index, or safely coerced integer representation.* |

### $f (3 sites)
| Line | Decision | Category | Code & Reason |
|---|---|---|---|
| 397 | **KEPT (WIDENED)** | Widened Cast (uintptr_t) | `*((_DWORD *)pxData + 4) = (unsigned int)(uintptr_t)ptQTask;`<br>*Widened with (uintptr_t); non-pointer payload, index, or safely coerced integer representation.* |
| 402 | **KEPT (WIDENED)** | Widened Cast (uintptr_t) | `*((_DWORD *)pxData + 4) = (unsigned int)(uintptr_t)ptQTask;`<br>*Widened with (uintptr_t); non-pointer payload, index, or safely coerced integer representation.* |
| 1832 | **KEPT (WIDENED)** | Widened Cast (uintptr_t) | `*(_DWORD *)v13 = (unsigned int)(uintptr_t)v9;`<br>*Widened with (uintptr_t); non-pointer payload, index, or safely coerced integer representation.* |

### $f (3 sites)
| Line | Decision | Category | Code & Reason |
|---|---|---|---|
| 3034 | **KEPT (WIDENED)** | Widened Cast (uintptr_t) | `*(_DWORD *)&ptQTask[36].eQTaskType = (uint32_t)(uintptr_t)ptParent;`<br>*Widened with (uintptr_t); non-pointer payload, index, or safely coerced integer representation.* |
| 3047 | **KEPT (WIDENED)** | Widened Cast (uintptr_t) | `*(_DWORD *)&ptQTask[36].eQTaskType = (uint32_t)(uintptr_t)ptQTask[36].ptParent;`<br>*Widened with (uintptr_t); non-pointer payload, index, or safely coerced integer representation.* |
| 3084 | **KEPT (WIDENED)** | Widened Cast (uintptr_t) | `*(_DWORD *)&ptQTask[36].eQTaskType = (uint32_t)(uintptr_t)ptQTask[36].ptParent;`<br>*Widened with (uintptr_t); non-pointer payload, index, or safely coerced integer representation.* |

### $f (53 sites)
| Line | Decision | Category | Code & Reason |
|---|---|---|---|
| 332 | **KEPT** | Float/Vector Scratch Overlay | `LODWORD(ptGlobalLightQTask->atGlobalLightCategory[0].tObjectAmbientColor.vX) = (unsigned int)(uintptr_t)(FirstChildOfType[2].ptPrev);`<br>*Decompiler union scratch accessing 32-bit halves of temporary float64/vector; never read back as pointer.* |
| 335 | **KEPT** | Float/Vector Scratch Overlay | `LODWORD(ptGlobalLightQTask->atGlobalLightCategory[1].tObjectAmbientColor.vX) = (unsigned int)(uintptr_t)(FirstChildOfType[3].ptParent);`<br>*Decompiler union scratch accessing 32-bit halves of temporary float64/vector; never read back as pointer.* |
| 337 | **KEPT** | Float/Vector Scratch Overlay | `LODWORD(ptGlobalLightQTask->atGlobalLightCategory[1].tObjectAmbientColor.vZ) = (unsigned int)(uintptr_t)(FirstChildOfType[4].ptNext);`<br>*Decompiler union scratch accessing 32-bit halves of temporary float64/vector; never read back as pointer.* |
| 338 | **KEPT** | Float/Vector Scratch Overlay | `LODWORD(ptGlobalLightQTask->atGlobalLightCategory[1].tObjectFogColor.vX) = (unsigned int)(uintptr_t)(FirstChildOfType[4].ptPrev);`<br>*Decompiler union scratch accessing 32-bit halves of temporary float64/vector; never read back as pointer.* |
| 341 | **KEPT** | Float/Vector Scratch Overlay | `LODWORD(ptGlobalLightQTask->atGlobalLightCategory[2].tObjectFogColor.vX) = (unsigned int)(uintptr_t)(FirstChildOfType[5].ptParent);`<br>*Decompiler union scratch accessing 32-bit halves of temporary float64/vector; never read back as pointer.* |
| 343 | **KEPT** | Float/Vector Scratch Overlay | `LODWORD(ptGlobalLightQTask->atGlobalLightCategory[2].tObjectFogColor.vZ) = (unsigned int)(uintptr_t)(FirstChildOfType[6].ptNext);`<br>*Decompiler union scratch accessing 32-bit halves of temporary float64/vector; never read back as pointer.* |
| 344 | **KEPT** | Float/Vector Scratch Overlay | `LODWORD(ptGlobalLightQTask->atGlobalLightCategory[2].vObjectFogDensity) = (unsigned int)(uintptr_t)(FirstChildOfType[6].ptPrev);`<br>*Decompiler union scratch accessing 32-bit halves of temporary float64/vector; never read back as pointer.* |
| 347 | **KEPT** | Float/Vector Scratch Overlay | `LODWORD(ptGlobalLightQTask->atGlobalLightCategory[3].vObjectFogDensity) = (unsigned int)(uintptr_t)(FirstChildOfType[7].ptParent);`<br>*Decompiler union scratch accessing 32-bit halves of temporary float64/vector; never read back as pointer.* |
| 349 | **KEPT** | Float/Vector Scratch Overlay | `LODWORD(ptGlobalLightQTask->atGlobalLightCategory[4].tObjectAmbientColor.vY) = (unsigned int)(uintptr_t)(FirstChildOfType[9].ptNext);`<br>*Decompiler union scratch accessing 32-bit halves of temporary float64/vector; never read back as pointer.* |
| 350 | **KEPT** | Float/Vector Scratch Overlay | `LODWORD(ptGlobalLightQTask->atGlobalLightCategory[4].tObjectAmbientColor.vZ) = (unsigned int)(uintptr_t)(FirstChildOfType[9].ptPrev);`<br>*Decompiler union scratch accessing 32-bit halves of temporary float64/vector; never read back as pointer.* |
| 352 | **KEPT** | Float/Vector Scratch Overlay | `LODWORD(ptGlobalLightQTask->atGlobalLightCategory[4].vObjectFogDensity) = (unsigned int)(uintptr_t)(FirstChildOfType[9].tQTaskRefList.ptHead);`<br>*Decompiler union scratch accessing 32-bit halves of temporary float64/vector; never read back as pointer.* |
| 353 | **KEPT** | Float/Vector Scratch Overlay | `LODWORD(ptGlobalLightQTask->tSkyColor.vX) = (unsigned int)(uintptr_t)(FirstChildOfType[1].ptNext);`<br>*Decompiler union scratch accessing 32-bit halves of temporary float64/vector; never read back as pointer.* |
| 354 | **KEPT** | Float/Vector Scratch Overlay | `LODWORD(ptGlobalLightQTask->tSkyColor.vY) = (unsigned int)(uintptr_t)(FirstChildOfType[1].ptPrev);`<br>*Decompiler union scratch accessing 32-bit halves of temporary float64/vector; never read back as pointer.* |
| 360 | **KEPT** | Float/Vector Scratch Overlay | `LODWORD(p_tWaterColor->vX) = (unsigned int)(uintptr_t)(FirstChildOfType->ptNext);`<br>*Decompiler union scratch accessing 32-bit halves of temporary float64/vector; never read back as pointer.* |
| 361 | **KEPT** | Float/Vector Scratch Overlay | `LODWORD(p_tWaterColor->vY) = (unsigned int)(uintptr_t)(FirstChildOfType->ptPrev);`<br>*Decompiler union scratch accessing 32-bit halves of temporary float64/vector; never read back as pointer.* |
| 362 | **KEPT** | Float/Vector Scratch Overlay | `LODWORD(p_tWaterColor->vZ) = (unsigned int)(uintptr_t)(FirstChildOfType->tQTaskChildren.ptHead);`<br>*Decompiler union scratch accessing 32-bit halves of temporary float64/vector; never read back as pointer.* |
| 394 | **KEPT** | Float/Vector Scratch Overlay | `LODWORD(ptGlobalLightQTask->atGlobalLightCategory[0].tObjectAmbientColor.vX) = (unsigned int)(uintptr_t)(v3[2].ptPrev);`<br>*Decompiler union scratch accessing 32-bit halves of temporary float64/vector; never read back as pointer.* |
| 395 | **KEPT** | Float/Vector Scratch Overlay | `LODWORD(ptGlobalLightQTask->atGlobalLightCategory[0].tObjectAmbientColor.vY) = (unsigned int)(uintptr_t)(v3[2].tQTaskChildren.ptHead);`<br>*Decompiler union scratch accessing 32-bit halves of temporary float64/vector; never read back as pointer.* |
| 396 | **KEPT** | Float/Vector Scratch Overlay | `LODWORD(ptGlobalLightQTask->atGlobalLightCategory[0].tObjectAmbientColor.vZ) = (unsigned int)(uintptr_t)(v3[2].tQTaskChildren.ptMiddle);`<br>*Decompiler union scratch accessing 32-bit halves of temporary float64/vector; never read back as pointer.* |
| 397 | **KEPT** | Float/Vector Scratch Overlay | `LODWORD(ptGlobalLightQTask->atGlobalLightCategory[0].tObjectFogColor.vX) = (unsigned int)(uintptr_t)(v3[2].tQTaskChildren.ptTail);`<br>*Decompiler union scratch accessing 32-bit halves of temporary float64/vector; never read back as pointer.* |
| 398 | **KEPT** | Float/Vector Scratch Overlay | `LODWORD(ptGlobalLightQTask->atGlobalLightCategory[0].tObjectFogColor.vY) = (unsigned int)(uintptr_t)(v3[2].tQTaskRefList.ptHead);`<br>*Decompiler union scratch accessing 32-bit halves of temporary float64/vector; never read back as pointer.* |
| 399 | **KEPT** | Float/Vector Scratch Overlay | `LODWORD(ptGlobalLightQTask->atGlobalLightCategory[0].tObjectFogColor.vZ) = (unsigned int)(uintptr_t)(v3[2].tQTaskRefList.ptMiddle);`<br>*Decompiler union scratch accessing 32-bit halves of temporary float64/vector; never read back as pointer.* |
| 400 | **KEPT** | Float/Vector Scratch Overlay | `LODWORD(ptGlobalLightQTask->atGlobalLightCategory[0].vObjectFogDensity) = (unsigned int)(uintptr_t)(v3[2].tQTaskRefList.ptTail);`<br>*Decompiler union scratch accessing 32-bit halves of temporary float64/vector; never read back as pointer.* |
| 401 | **KEPT** | Float/Vector Scratch Overlay | `LODWORD(ptGlobalLightQTask->atGlobalLightCategory[1].tObjectAmbientColor.vX) = (unsigned int)(uintptr_t)(v3[3].ptParent);`<br>*Decompiler union scratch accessing 32-bit halves of temporary float64/vector; never read back as pointer.* |
| 403 | **KEPT** | Float/Vector Scratch Overlay | `LODWORD(ptGlobalLightQTask->atGlobalLightCategory[1].tObjectAmbientColor.vZ) = (unsigned int)(uintptr_t)(v3[4].ptNext);`<br>*Decompiler union scratch accessing 32-bit halves of temporary float64/vector; never read back as pointer.* |
| 404 | **KEPT** | Float/Vector Scratch Overlay | `LODWORD(ptGlobalLightQTask->atGlobalLightCategory[1].tObjectFogColor.vX) = (unsigned int)(uintptr_t)(v3[4].ptPrev);`<br>*Decompiler union scratch accessing 32-bit halves of temporary float64/vector; never read back as pointer.* |
| 405 | **KEPT** | Float/Vector Scratch Overlay | `LODWORD(ptGlobalLightQTask->atGlobalLightCategory[1].tObjectFogColor.vY) = (unsigned int)(uintptr_t)(v3[4].tQTaskChildren.ptHead);`<br>*Decompiler union scratch accessing 32-bit halves of temporary float64/vector; never read back as pointer.* |
| 406 | **KEPT** | Float/Vector Scratch Overlay | `LODWORD(ptGlobalLightQTask->atGlobalLightCategory[1].tObjectFogColor.vZ) = (unsigned int)(uintptr_t)(v3[4].tQTaskChildren.ptMiddle);`<br>*Decompiler union scratch accessing 32-bit halves of temporary float64/vector; never read back as pointer.* |
| 407 | **KEPT** | Float/Vector Scratch Overlay | `LODWORD(ptGlobalLightQTask->atGlobalLightCategory[1].vObjectFogDensity) = (unsigned int)(uintptr_t)(v3[4].tQTaskChildren.ptTail);`<br>*Decompiler union scratch accessing 32-bit halves of temporary float64/vector; never read back as pointer.* |
| 408 | **KEPT** | Float/Vector Scratch Overlay | `LODWORD(ptGlobalLightQTask->atGlobalLightCategory[2].tObjectAmbientColor.vX) = (unsigned int)(uintptr_t)(v3[5].tQTaskRefList.ptHead);`<br>*Decompiler union scratch accessing 32-bit halves of temporary float64/vector; never read back as pointer.* |
| 409 | **KEPT** | Float/Vector Scratch Overlay | `LODWORD(ptGlobalLightQTask->atGlobalLightCategory[2].tObjectAmbientColor.vY) = (unsigned int)(uintptr_t)(v3[5].tQTaskRefList.ptMiddle);`<br>*Decompiler union scratch accessing 32-bit halves of temporary float64/vector; never read back as pointer.* |
| 410 | **KEPT** | Float/Vector Scratch Overlay | `LODWORD(ptGlobalLightQTask->atGlobalLightCategory[2].tObjectAmbientColor.vZ) = (unsigned int)(uintptr_t)(v3[5].tQTaskRefList.ptTail);`<br>*Decompiler union scratch accessing 32-bit halves of temporary float64/vector; never read back as pointer.* |
| 411 | **KEPT** | Float/Vector Scratch Overlay | `LODWORD(ptGlobalLightQTask->atGlobalLightCategory[2].tObjectFogColor.vX) = (unsigned int)(uintptr_t)(v3[5].ptParent);`<br>*Decompiler union scratch accessing 32-bit halves of temporary float64/vector; never read back as pointer.* |
| 413 | **KEPT** | Float/Vector Scratch Overlay | `LODWORD(ptGlobalLightQTask->atGlobalLightCategory[2].tObjectFogColor.vZ) = (unsigned int)(uintptr_t)(v3[6].ptNext);`<br>*Decompiler union scratch accessing 32-bit halves of temporary float64/vector; never read back as pointer.* |
| 414 | **KEPT** | Float/Vector Scratch Overlay | `LODWORD(ptGlobalLightQTask->atGlobalLightCategory[2].vObjectFogDensity) = (unsigned int)(uintptr_t)(v3[6].ptPrev);`<br>*Decompiler union scratch accessing 32-bit halves of temporary float64/vector; never read back as pointer.* |
| 415 | **KEPT** | Float/Vector Scratch Overlay | `LODWORD(ptGlobalLightQTask->atGlobalLightCategory[3].tObjectAmbientColor.vX) = (unsigned int)(uintptr_t)(v3[7].tQTaskChildren.ptHead);`<br>*Decompiler union scratch accessing 32-bit halves of temporary float64/vector; never read back as pointer.* |
| 416 | **KEPT** | Float/Vector Scratch Overlay | `LODWORD(ptGlobalLightQTask->atGlobalLightCategory[3].tObjectAmbientColor.vY) = (unsigned int)(uintptr_t)(v3[7].tQTaskChildren.ptMiddle);`<br>*Decompiler union scratch accessing 32-bit halves of temporary float64/vector; never read back as pointer.* |
| 417 | **KEPT** | Float/Vector Scratch Overlay | `LODWORD(ptGlobalLightQTask->atGlobalLightCategory[3].tObjectAmbientColor.vZ) = (unsigned int)(uintptr_t)(v3[7].tQTaskChildren.ptTail);`<br>*Decompiler union scratch accessing 32-bit halves of temporary float64/vector; never read back as pointer.* |
| 418 | **KEPT** | Float/Vector Scratch Overlay | `LODWORD(ptGlobalLightQTask->atGlobalLightCategory[3].tObjectFogColor.vX) = (unsigned int)(uintptr_t)(v3[7].tQTaskRefList.ptHead);`<br>*Decompiler union scratch accessing 32-bit halves of temporary float64/vector; never read back as pointer.* |
| 419 | **KEPT** | Float/Vector Scratch Overlay | `LODWORD(ptGlobalLightQTask->atGlobalLightCategory[3].tObjectFogColor.vY) = (unsigned int)(uintptr_t)(v3[7].tQTaskRefList.ptMiddle);`<br>*Decompiler union scratch accessing 32-bit halves of temporary float64/vector; never read back as pointer.* |
| 420 | **KEPT** | Float/Vector Scratch Overlay | `LODWORD(ptGlobalLightQTask->atGlobalLightCategory[3].tObjectFogColor.vZ) = (unsigned int)(uintptr_t)(v3[7].tQTaskRefList.ptTail);`<br>*Decompiler union scratch accessing 32-bit halves of temporary float64/vector; never read back as pointer.* |
| 421 | **KEPT** | Float/Vector Scratch Overlay | `LODWORD(ptGlobalLightQTask->atGlobalLightCategory[3].vObjectFogDensity) = (unsigned int)(uintptr_t)(v3[7].ptParent);`<br>*Decompiler union scratch accessing 32-bit halves of temporary float64/vector; never read back as pointer.* |
| 423 | **KEPT** | Float/Vector Scratch Overlay | `LODWORD(ptGlobalLightQTask->atGlobalLightCategory[4].tObjectAmbientColor.vY) = (unsigned int)(uintptr_t)(v3[9].ptNext);`<br>*Decompiler union scratch accessing 32-bit halves of temporary float64/vector; never read back as pointer.* |
| 424 | **KEPT** | Float/Vector Scratch Overlay | `LODWORD(ptGlobalLightQTask->atGlobalLightCategory[4].tObjectAmbientColor.vZ) = (unsigned int)(uintptr_t)(v3[9].ptPrev);`<br>*Decompiler union scratch accessing 32-bit halves of temporary float64/vector; never read back as pointer.* |
| 425 | **KEPT** | Float/Vector Scratch Overlay | `LODWORD(ptGlobalLightQTask->atGlobalLightCategory[4].tObjectFogColor.vX) = (unsigned int)(uintptr_t)(v3[9].tQTaskChildren.ptHead);`<br>*Decompiler union scratch accessing 32-bit halves of temporary float64/vector; never read back as pointer.* |
| 426 | **KEPT** | Float/Vector Scratch Overlay | `LODWORD(ptGlobalLightQTask->atGlobalLightCategory[4].tObjectFogColor.vY) = (unsigned int)(uintptr_t)(v3[9].tQTaskChildren.ptMiddle);`<br>*Decompiler union scratch accessing 32-bit halves of temporary float64/vector; never read back as pointer.* |
| 427 | **KEPT** | Float/Vector Scratch Overlay | `LODWORD(ptGlobalLightQTask->atGlobalLightCategory[4].tObjectFogColor.vZ) = (unsigned int)(uintptr_t)(v3[9].tQTaskChildren.ptTail);`<br>*Decompiler union scratch accessing 32-bit halves of temporary float64/vector; never read back as pointer.* |
| 428 | **KEPT** | Float/Vector Scratch Overlay | `LODWORD(ptGlobalLightQTask->atGlobalLightCategory[4].vObjectFogDensity) = (unsigned int)(uintptr_t)(v3[9].tQTaskRefList.ptHead);`<br>*Decompiler union scratch accessing 32-bit halves of temporary float64/vector; never read back as pointer.* |
| 429 | **KEPT** | Float/Vector Scratch Overlay | `LODWORD(ptGlobalLightQTask->tSkyColor.vX) = (unsigned int)(uintptr_t)(v3[1].ptNext);`<br>*Decompiler union scratch accessing 32-bit halves of temporary float64/vector; never read back as pointer.* |
| 430 | **KEPT** | Float/Vector Scratch Overlay | `LODWORD(ptGlobalLightQTask->tSkyColor.vY) = (unsigned int)(uintptr_t)(v3[1].ptPrev);`<br>*Decompiler union scratch accessing 32-bit halves of temporary float64/vector; never read back as pointer.* |
| 431 | **KEPT** | Float/Vector Scratch Overlay | `LODWORD(ptGlobalLightQTask->tSkyColor.vZ) = (unsigned int)(uintptr_t)(v3[1].tQTaskChildren.ptHead);`<br>*Decompiler union scratch accessing 32-bit halves of temporary float64/vector; never read back as pointer.* |
| 432 | **KEPT** | Float/Vector Scratch Overlay | `LODWORD(ptGlobalLightQTask->tWaterAmbient.vX) = (unsigned int)(uintptr_t)(v3[1].tQTaskChildren.ptMiddle);`<br>*Decompiler union scratch accessing 32-bit halves of temporary float64/vector; never read back as pointer.* |
| 433 | **KEPT** | Float/Vector Scratch Overlay | `LODWORD(ptGlobalLightQTask->tWaterAmbient.vY) = (unsigned int)(uintptr_t)(v3[1].tQTaskChildren.ptTail);`<br>*Decompiler union scratch accessing 32-bit halves of temporary float64/vector; never read back as pointer.* |

### $f (2 sites)
| Line | Decision | Category | Code & Reason |
|---|---|---|---|
| 1921 | **KEPT** | Float/Vector Scratch Overlay | `LODWORD(igi2_frame.tNew.vGamma) = (uint32_t)(uintptr_t)igi2_frame.v25;`<br>*Decompiler union scratch accessing 32-bit halves of temporary float64/vector; never read back as pointer.* |
| 2108 | **KEPT (WIDENED)** | Widened Cast (uintptr_t) | `item->nHash = (uint32_t)(uintptr_t)v3;`<br>*Widened with (uintptr_t); non-pointer payload, index, or safely coerced integer representation.* |

### $f (3 sites)
| Line | Decision | Category | Code & Reason |
|---|---|---|---|
| 899 | **KEPT (WIDENED)** | Widened Cast (uintptr_t) | `*(_DWORD *)&ctx->tAmbientColor.vX = (uint32_t)(uintptr_t)ptQTask[10].ptPrev;`<br>*Widened with (uintptr_t); non-pointer payload, index, or safely coerced integer representation.* |
| 900 | **KEPT (WIDENED)** | Widened Cast (uintptr_t) | `*(_DWORD *)&ctx->tAmbientColor.vY = (uint32_t)(uintptr_t)ptQTask[10].tQTaskChildren.ptHead;`<br>*Widened with (uintptr_t); non-pointer payload, index, or safely coerced integer representation.* |
| 901 | **KEPT (WIDENED)** | Widened Cast (uintptr_t) | `*(_DWORD *)&ctx->tAmbientColor.vZ = (uint32_t)(uintptr_t)ptQTask[10].tQTaskChildren.ptMiddle;`<br>*Widened with (uintptr_t); non-pointer payload, index, or safely coerced integer representation.* |

### $f (4 sites)
| Line | Decision | Category | Code & Reason |
|---|---|---|---|
| 395 | **KEPT** | Float/Vector Scratch Overlay | `LODWORD(igi2_frame.tDeltaTrans.vY) = (uint32_t)(uintptr_t)ptQTask[44].ptParent;`<br>*Decompiler union scratch accessing 32-bit halves of temporary float64/vector; never read back as pointer.* |
| 398 | **KEPT** | Float/Vector Scratch Overlay | `LODWORD(igi2_frame.tDeltaTrans.vZ) = (uint32_t)(uintptr_t)ptQTask[44].tQTaskRefList.ptMiddle;`<br>*Decompiler union scratch accessing 32-bit halves of temporary float64/vector; never read back as pointer.* |
| 431 | **KEPT (WIDENED)** | Widened Cast (uintptr_t) | `*(_DWORD *)&igi2_frame.tDeltaOldWorld[36] = (uint32_t)(uintptr_t)((char *)&ptQTask[4].ptNext->ptNext + (uintptr_t)ptPrev + 1);`<br>*Widened with (uintptr_t); non-pointer payload, index, or safely coerced integer representation.* |
| 839 | **KEPT** | Float/Vector Scratch Overlay | `LODWORD(igi2_frame.v61) = (uint32_t)(uintptr_t)(v23 - 23);`<br>*Decompiler union scratch accessing 32-bit halves of temporary float64/vector; never read back as pointer.* |

### $f (18 sites)
| Line | Decision | Category | Code & Reason |
|---|---|---|---|
| 2692 | **KEPT (WIDENED)** | Widened Cast (uintptr_t) | `*vTexelWidth = (unsigned int)(uintptr_t)(Mem_AllocFn(ptTail * ptMiddle, 4));`<br>*Widened with (uintptr_t); non-pointer payload, index, or safely coerced integer representation.* |
| 3245 | **KEPT (WIDENED)** | Widened Cast (uintptr_t) | `igi2_frame.v38[25] = (unsigned int)(uintptr_t)(ptQTask + 7);`<br>*Widened with (uintptr_t); non-pointer payload, index, or safely coerced integer representation.* |
| 3246 | **KEPT (WIDENED)** | Widened Cast (uintptr_t) | `igi2_frame.v32[7] = (unsigned int)(uintptr_t)(v6);`<br>*Widened with (uintptr_t); non-pointer payload, index, or safely coerced integer representation.* |
| 3249 | **KEPT (WIDENED)** | Widened Cast (uintptr_t) | `igi2_frame.v32[0] = (unsigned int)(uintptr_t)(Terrain_VertexFunction);`<br>*Widened with (uintptr_t); non-pointer payload, index, or safely coerced integer representation.* |
| 3281 | **KEPT (WIDENED)** | Widened Cast (uintptr_t) | `igi2_frame.v38[v11 + 4] = (unsigned int)(uintptr_t)(p_tLightmapTexInfo);`<br>*Widened with (uintptr_t); non-pointer payload, index, or safely coerced integer representation.* |
| 3290 | **KEPT (WIDENED)** | Widened Cast (uintptr_t) | `igi2_frame.v38[v11 + 46] = (unsigned int)(uintptr_t)(FirstChildOfType->pvHeightmap);`<br>*Widened with (uintptr_t); non-pointer payload, index, or safely coerced integer representation.* |
| 3291 | **KEPT (WIDENED)** | Widened Cast (uintptr_t) | `igi2_frame.v38[v11 + 66] = (unsigned int)(uintptr_t)(FirstChildOfType->avDeltaZ);`<br>*Widened with (uintptr_t); non-pointer payload, index, or safely coerced integer representation.* |
| 3292 | **KEPT (WIDENED)** | Widened Cast (uintptr_t) | `igi2_frame.v38[v11 + 56] = (unsigned int)(uintptr_t)(&FirstChildOfType->tMinMaxHeightData);`<br>*Widened with (uintptr_t); non-pointer payload, index, or safely coerced integer representation.* |
| 3293 | **KEPT (WIDENED)** | Widened Cast (uintptr_t) | `*(_DWORD *)&igi2_frame.v39[4 * v11 + 960] = (unsigned int)(uintptr_t)(FirstChildOfType->piMaterialmap);`<br>*Widened with (uintptr_t); non-pointer payload, index, or safely coerced integer representation.* |
| 3305 | **KEPT (WIDENED)** | Widened Cast (uintptr_t) | `*v12 = (unsigned int)(uintptr_t)(*igi2_frame.apiSubmap++);`<br>*Widened with (uintptr_t); non-pointer payload, index, or safely coerced integer representation.* |
| 3337 | **KEPT (WIDENED)** | Widened Cast (uintptr_t) | `igi2_frame.v36[(int)NextSiblingOfType[1].ptPrev] = (unsigned int)(uintptr_t)(NextSiblingOfType);`<br>*Widened with (uintptr_t); non-pointer payload, index, or safely coerced integer representation.* |
| 3338 | **KEPT (WIDENED)** | Widened Cast (uintptr_t) | `*((_BYTE *)igi2_frame.v37 + i) = (unsigned int)(uintptr_t)(NextSiblingOfType[1].ptPrev);`<br>*Widened with (uintptr_t); non-pointer payload, index, or safely coerced integer representation.* |
| 3494 | **KEPT (WIDENED)** | Widened Cast (uintptr_t) | `*(_DWORD *)v3 = (unsigned int)(uintptr_t)(v6);`<br>*Widened with (uintptr_t); non-pointer payload, index, or safely coerced integer representation.* |
| 3527 | **KEPT (WIDENED)** | Widened Cast (uintptr_t) | `*(_DWORD *)(v3 + 80) = (unsigned int)(uintptr_t)(World_ptActiveWorld->aptQMaterial[ptNext]);`<br>*Widened with (uintptr_t); non-pointer payload, index, or safely coerced integer representation.* |
| 3869 | **KEPT** | Float/Vector Scratch Overlay | `LODWORD(igi2_frame.v173) = (unsigned int)(uintptr_t)((char *)FirstChildOfType[2].tQTaskChildren.ptTail - 1);`<br>*Decompiler union scratch accessing 32-bit halves of temporary float64/vector; never read back as pointer.* |
| 3893 | **KEPT** | Float/Vector Scratch Overlay | `LODWORD(igi2_frame.v173) = (unsigned int)(uintptr_t)((char *)FirstChildOfType[2].tQTaskRefList.ptMiddle - 1);`<br>*Decompiler union scratch accessing 32-bit halves of temporary float64/vector; never read back as pointer.* |
| 4525 | **KEPT (WIDENED)** | Widened Cast (uintptr_t) | `*(_DWORD *)igi2_frame.v179 = (unsigned int)(uintptr_t)(ptQTask);`<br>*Widened with (uintptr_t); non-pointer payload, index, or safely coerced integer representation.* |
| 4578 | **KEPT (WIDENED)** | Widened Cast (uintptr_t) | `*(_DWORD *)(v129 + 80) = (unsigned int)(uintptr_t)(World_ptActiveWorld->aptQMaterial[v149]);`<br>*Widened with (uintptr_t); non-pointer payload, index, or safely coerced integer representation.* |

### $f (2 sites)
| Line | Decision | Category | Code & Reason |
|---|---|---|---|
| 1146 | **KEPT (WIDENED)** | Widened Cast (uintptr_t) | `v2[9] = (unsigned int)(uintptr_t)&igi2_frame.tILFHeader;`<br>*Widened with (uintptr_t); non-pointer payload, index, or safely coerced integer representation.* |
| 1164 | **KEPT (WIDENED)** | Widened Cast (uintptr_t) | `v3[9] = (unsigned int)(uintptr_t)v1;`<br>*Widened with (uintptr_t); non-pointer payload, index, or safely coerced integer representation.* |

### $f (5 sites)
| Line | Decision | Category | Code & Reason |
|---|---|---|---|
| 803 | **KEPT (WIDENED)** | Widened Cast (uintptr_t) | `pxObject[853] = (unsigned int)(uintptr_t)v18;`<br>*Widened with (uintptr_t); non-pointer payload, index, or safely coerced integer representation.* |
| 804 | **KEPT (WIDENED)** | Widened Cast (uintptr_t) | `pxObject[854] = v19 ? 0 : (unsigned int)(uintptr_t)v18;`<br>*Widened with (uintptr_t); non-pointer payload, index, or safely coerced integer representation.* |
| 884 | **KEPT (WIDENED)** | Widened Cast (uintptr_t) | `igi2_frame.v90[0] = (unsigned int)(uintptr_t)(v71 + 9);`<br>*Widened with (uintptr_t); non-pointer payload, index, or safely coerced integer representation.* |
| 904 | **KEPT (WIDENED)** | Widened Cast (uintptr_t) | `v25[851] = (unsigned int)(uintptr_t)((char *)&ptQTask[2].tQTaskChildren.ptHead->ptNext + 1);`<br>*Widened with (uintptr_t); non-pointer payload, index, or safely coerced integer representation.* |
| 1017 | **KEPT (WIDENED)** | Widened Cast (uintptr_t) | `*(_DWORD *)&v50->ptNext[1].eQTaskType = (unsigned int)(uintptr_t)v50->ptNext[1].tQTaskRefList.ptTail;`<br>*Widened with (uintptr_t); non-pointer payload, index, or safely coerced integer representation.* |

### $f (14 sites)
| Line | Decision | Category | Code & Reason |
|---|---|---|---|
| 1111 | **KEPT (WIDENED)** | Widened Cast (uintptr_t) | `*(_DWORD *)(v5 + 8) = (unsigned int)(uintptr_t)(v11);`<br>*Widened with (uintptr_t); non-pointer payload, index, or safely coerced integer representation.* |
| 1121 | **KEPT** | Sentinel String Address | `*(_DWORD *)&tRemapButton[16] = (unsigned int)(uintptr_t)(&g_zInitialValue);`<br>*Sentinel empty string constant address (&g_zInitialValue) assigned to text buffer field.* |
| 1272 | **KEPT** | Sentinel String Address | `v6[4] = (unsigned int)(uintptr_t)(&g_zInitialValue);`<br>*Sentinel empty string constant address (&g_zInitialValue) assigned to text buffer field.* |
| 1428 | **KEPT** | Sentinel String Address | `v4[4] = (unsigned int)(uintptr_t)(&g_zInitialValue);`<br>*Sentinel empty string constant address (&g_zInitialValue) assigned to text buffer field.* |
| 1478 | **KEPT** | Sentinel String Address | `v7[4] = (unsigned int)(uintptr_t)(&g_zInitialValue);`<br>*Sentinel empty string constant address (&g_zInitialValue) assigned to text buffer field.* |
| 1814 | **KEPT** | Sentinel String Address | `v7[4] = (unsigned int)(uintptr_t)(&g_zInitialValue);`<br>*Sentinel empty string constant address (&g_zInitialValue) assigned to text buffer field.* |
| 1843 | **KEPT** | Sentinel String Address | `v6[4] = (unsigned int)(uintptr_t)(&g_zInitialValue);`<br>*Sentinel empty string constant address (&g_zInitialValue) assigned to text buffer field.* |
| 2011 | **KEPT** | Float/Vector Scratch Overlay | `LODWORD(v2[2]) = (unsigned int)(uintptr_t)(&g_zInitialValue);`<br>*Decompiler union scratch accessing 32-bit halves of temporary float64/vector; never read back as pointer.* |
| 2043 | **KEPT (WIDENED)** | Widened Cast (uintptr_t) | `*((_DWORD *)&Config_tConfig.atPlayerProfile[Config_tConfig.iActiveProfile].tSoundOptions + 5) = (unsigned int)(uintptr_t)(v4);`<br>*Widened with (uintptr_t); non-pointer payload, index, or safely coerced integer representation.* |
| 2044 | **KEPT (WIDENED)** | Widened Cast (uintptr_t) | `AIL_set_3D_speaker_type(igi2_frame.v6, (int)(uintptr_t)v4);`<br>*Widened with (uintptr_t); non-pointer payload, index, or safely coerced integer representation.* |
| 2534 | **KEPT** | Sentinel String Address | `igi2_frame.v10[4] = (unsigned int)(uintptr_t)(&g_zInitialValue);`<br>*Sentinel empty string constant address (&g_zInitialValue) assigned to text buffer field.* |
| 3649 | **KEPT** | Sentinel String Address | `*(_DWORD *)&igi2_frame.zName[16] = (unsigned int)(uintptr_t)(&g_zInitialValue);`<br>*Sentinel empty string constant address (&g_zInitialValue) assigned to text buffer field.* |
| 3823 | **KEPT (WIDENED)** | Widened Cast (uintptr_t) | `*(_DWORD *)(zItem + 64) = (unsigned int)(uintptr_t)(ptNext);`<br>*Widened with (uintptr_t); non-pointer payload, index, or safely coerced integer representation.* |
| 3828 | **KEPT (WIDENED)** | Widened Cast (uintptr_t) | `*((_BYTE *)&v11->ptNext + v12) = (unsigned int)(uintptr_t)(v11->ptNext);`<br>*Widened with (uintptr_t); non-pointer payload, index, or safely coerced integer representation.* |

### $f (2 sites)
| Line | Decision | Category | Code & Reason |
|---|---|---|---|
| 850 | **KEPT (WIDENED)** | Widened Cast (uintptr_t) | `hitContext.eCreatorQTaskType = (unsigned short)(uintptr_t)v1[3].tQTaskRefList.ptTail;`<br>*Widened with (uintptr_t); non-pointer payload, index, or safely coerced integer representation.* |
| 1267 | **KEPT (WIDENED)** | Widened Cast (uintptr_t) | `*(_QWORD *)&igi2_frame.tMagicObjEnterContext.tParentPos.vY = __PAIR64__((unsigned int)(uintptr_t)ptQTask[3].tQTaskChildren.ptHead, (unsigned int)(uintptr_t)ptTail);`<br>*Widened with (uintptr_t); non-pointer payload, index, or safely coerced integer representation.* |

### $f (2 sites)
| Line | Decision | Category | Code & Reason |
|---|---|---|---|
| 392 | **KEPT (WIDENED)** | Widened Cast (uintptr_t) | `dword_718100[v34 / 2] = (int)(uintptr_t)v33;`<br>*Widened with (uintptr_t); non-pointer payload, index, or safely coerced integer representation.* |
| 423 | **KEPT (WIDENED)** | Widened Cast (uintptr_t) | `dword_718108[v41 / 2] = (int)(uintptr_t)v40;`<br>*Widened with (uintptr_t); non-pointer payload, index, or safely coerced integer representation.* |

### $f (33 sites)
| Line | Decision | Category | Code & Reason |
|---|---|---|---|
| 947 | **KEPT** | Float/Vector Scratch Overlay | `HIDWORD(igi2_frame.nNumPoints) = (unsigned int)(uintptr_t)(ptQTask);`<br>*Decompiler union scratch accessing 32-bit halves of temporary float64/vector; never read back as pointer.* |
| 1454 | **KEPT** | Float/Vector Scratch Overlay | `LODWORD(igi2_frame.ptPosition.vX) = (unsigned int)(uintptr_t)(&igi2_frame.v62);`<br>*Decompiler union scratch accessing 32-bit halves of temporary float64/vector; never read back as pointer.* |
| 1457 | **KEPT** | Float/Vector Scratch Overlay | `HIDWORD(igi2_frame.ptPosition.vX) = (unsigned int)(uintptr_t)(&igi2_frame.v63);`<br>*Decompiler union scratch accessing 32-bit halves of temporary float64/vector; never read back as pointer.* |
| 2197 | **KEPT (WIDENED)** | Widened Cast (uintptr_t) | `*((_DWORD *)pxData + 4) = (unsigned int)(uintptr_t)(ptQTask);`<br>*Widened with (uintptr_t); non-pointer payload, index, or safely coerced integer representation.* |
| 2224 | **KEPT (WIDENED)** | Widened Cast (uintptr_t) | `v2[1] = (unsigned int)(uintptr_t)(ptQTask[48].tQTaskChildren.ptMiddle);`<br>*Widened with (uintptr_t); non-pointer payload, index, or safely coerced integer representation.* |
| 2451 | **KEPT** | Float/Vector Scratch Overlay | `LODWORD(igi2_frame.ptDir.vX) = (unsigned int)(uintptr_t)(v2[3].tQTaskChildren.ptHead);`<br>*Decompiler union scratch accessing 32-bit halves of temporary float64/vector; never read back as pointer.* |
| 2949 | **KEPT (WIDENED)** | Widened Cast (uintptr_t) | `igi2_frame.v12[0] = (unsigned int)(uintptr_t)(igi2_frame.a2);`<br>*Widened with (uintptr_t); non-pointer payload, index, or safely coerced integer representation.* |
| 2951 | **KEPT (WIDENED)** | Widened Cast (uintptr_t) | `igi2_frame.v12[1] = (unsigned int)(uintptr_t)(igi2_frame.v19);`<br>*Widened with (uintptr_t); non-pointer payload, index, or safely coerced integer representation.* |
| 3032 | **KEPT (WIDENED)** | Widened Cast (uintptr_t) | `*((_DWORD *)pxContext + 16) = (unsigned int)(uintptr_t)(igi2_frame.ptTail[16].tQTaskChildren.ptHead);`<br>*Widened with (uintptr_t); non-pointer payload, index, or safely coerced integer representation.* |
| 3034 | **KEPT (WIDENED)** | Widened Cast (uintptr_t) | `*((_DWORD *)pxContext + 27) = (unsigned int)(uintptr_t)(igi2_frame.ptTail[16].tQTaskRefList.ptHead);`<br>*Widened with (uintptr_t); non-pointer payload, index, or safely coerced integer representation.* |
| 3035 | **KEPT (WIDENED)** | Widened Cast (uintptr_t) | `*((_DWORD *)pxContext + 28) = (unsigned int)(uintptr_t)(ptQTask[33].tQTaskRefList.ptHead);`<br>*Widened with (uintptr_t); non-pointer payload, index, or safely coerced integer representation.* |
| 3104 | **KEPT (WIDENED)** | Widened Cast (uintptr_t) | `*((_DWORD *)pxContext + 20) = (unsigned int)(uintptr_t)(ptQTask[10].tQTaskRefList.ptTail);`<br>*Widened with (uintptr_t); non-pointer payload, index, or safely coerced integer representation.* |
| 3462 | **KEPT (WIDENED)** | Widened Cast (uintptr_t) | `*((_DWORD *)pxContext + 3) = (unsigned int)(uintptr_t)(igi2_frame.a2);`<br>*Widened with (uintptr_t); non-pointer payload, index, or safely coerced integer representation.* |
| 3516 | **KEPT (WIDENED)** | Widened Cast (uintptr_t) | `*(_DWORD *)pxContext = (unsigned int)(uintptr_t)(ptQTask + 1);`<br>*Widened with (uintptr_t); non-pointer payload, index, or safely coerced integer representation.* |
| 3517 | **KEPT (WIDENED)** | Widened Cast (uintptr_t) | `*((_DWORD *)pxContext + 1) = (unsigned int)(uintptr_t)((char *)ptQTask + 124);`<br>*Widened with (uintptr_t); non-pointer payload, index, or safely coerced integer representation.* |
| 3927 | **KEPT (WIDENED)** | Widened Cast (uintptr_t) | `*(_DWORD *)pxContext = (unsigned int)(uintptr_t)(FirstChildOfType);`<br>*Widened with (uintptr_t); non-pointer payload, index, or safely coerced integer representation.* |
| 3938 | **KEPT (WIDENED)** | Widened Cast (uintptr_t) | `*(_DWORD *)pxContext = (unsigned int)(uintptr_t)(NextSiblingOfType);`<br>*Widened with (uintptr_t); non-pointer payload, index, or safely coerced integer representation.* |
| 3969 | **KEPT (WIDENED)** | Widened Cast (uintptr_t) | `*(_DWORD *)pxContext = (unsigned int)(uintptr_t)("shadowhi_1");`<br>*Widened with (uintptr_t); non-pointer payload, index, or safely coerced integer representation.* |
| 4314 | **KEPT (WIDENED)** | Widened Cast (uintptr_t) | `*(_DWORD *)&ptQTask[33].eQTaskType = (unsigned int)(uintptr_t)(v6);`<br>*Widened with (uintptr_t); non-pointer payload, index, or safely coerced integer representation.* |
| 4511 | **KEPT** | Float/Vector Scratch Overlay | `LODWORD(igi2_frame.ptSpeed.vZ) = (unsigned int)(uintptr_t)(ptQTask[38].tQTaskChildren.ptMiddle);`<br>*Decompiler union scratch accessing 32-bit halves of temporary float64/vector; never read back as pointer.* |
| 4512 | **KEPT** | Float/Vector Scratch Overlay | `LODWORD(igi2_frame.ptSpeed.vX) = (unsigned int)(uintptr_t)(ptPrev);`<br>*Decompiler union scratch accessing 32-bit halves of temporary float64/vector; never read back as pointer.* |
| 4513 | **KEPT** | Float/Vector Scratch Overlay | `LODWORD(igi2_frame.ptSpeed.vY) = (unsigned int)(uintptr_t)(ptHead);`<br>*Decompiler union scratch accessing 32-bit halves of temporary float64/vector; never read back as pointer.* |
| 4704 | **KEPT** | Float/Vector Scratch Overlay | `LODWORD(igi2_frame.v12[0]) = (unsigned int)(uintptr_t)(ptQTask[38].ptPrev);`<br>*Decompiler union scratch accessing 32-bit halves of temporary float64/vector; never read back as pointer.* |
| 4706 | **KEPT** | Float/Vector Scratch Overlay | `LODWORD(igi2_frame.v12[1]) = (unsigned int)(uintptr_t)(ptQTask[38].tQTaskChildren.ptMiddle);`<br>*Decompiler union scratch accessing 32-bit halves of temporary float64/vector; never read back as pointer.* |
| 4708 | **KEPT** | Float/Vector Scratch Overlay | `HIDWORD(igi2_frame.v12[0]) = (unsigned int)(uintptr_t)(ptHead);`<br>*Decompiler union scratch accessing 32-bit halves of temporary float64/vector; never read back as pointer.* |
| 4965 | **KEPT** | Float/Vector Scratch Overlay | `HIDWORD(igi2_frame.v14[4]) = (unsigned int)(uintptr_t)((char *)&ptQTask[4].ptNext->ptNext + v10 + 1);`<br>*Decompiler union scratch accessing 32-bit halves of temporary float64/vector; never read back as pointer.* |
| 5086 | **KEPT** | Float/Vector Scratch Overlay | `HIDWORD(igi2_frame.Real64x3_RotateInverse_tTemp.vY) = (unsigned int)(uintptr_t)(ptAttachQTask[3].tQTaskChildren.ptHead);`<br>*Decompiler union scratch accessing 32-bit halves of temporary float64/vector; never read back as pointer.* |
| 5088 | **KEPT** | Float/Vector Scratch Overlay | `LODWORD(igi2_frame.Real64x3_RotateInverse_tTemp.vZ) = (unsigned int)(uintptr_t)(ptAttachQTask[3].tQTaskRefList.ptHead);`<br>*Decompiler union scratch accessing 32-bit halves of temporary float64/vector; never read back as pointer.* |
| 5090 | **KEPT** | Float/Vector Scratch Overlay | `HIDWORD(igi2_frame.Real64x3_RotateInverse_tTemp.vZ) = (unsigned int)(uintptr_t)(ptAttachQTask[3].ptParent);`<br>*Decompiler union scratch accessing 32-bit halves of temporary float64/vector; never read back as pointer.* |
| 5545 | **KEPT (WIDENED)** | Widened Cast (uintptr_t) | `*(_DWORD *)&igi2_frame.tPlatformPos[36] = (unsigned int)(uintptr_t)((char *)&ptQTask[4].ptNext->ptNext + nOps + 1);`<br>*Widened with (uintptr_t); non-pointer payload, index, or safely coerced integer representation.* |
| 5707 | **KEPT (WIDENED)** | Widened Cast (uintptr_t) | `*(_DWORD *)&ptQTask[48].eQTaskType = (unsigned int)(uintptr_t)(QTask_NewQTaskRef(v15));`<br>*Widened with (uintptr_t); non-pointer payload, index, or safely coerced integer representation.* |
| 6490 | **KEPT (WIDENED)** | Widened Cast (uintptr_t) | `*(_DWORD *)p_ptPrev = (unsigned int)(uintptr_t)(tSpeed);`<br>*Widened with (uintptr_t); non-pointer payload, index, or safely coerced integer representation.* |
| 6565 | **KEPT** | Float/Vector Scratch Overlay | `LODWORD(igi2_frame.tReal32x3.vY) = (unsigned int)(uintptr_t)(ptQTask);`<br>*Decompiler union scratch accessing 32-bit halves of temporary float64/vector; never read back as pointer.* |

### $f (36 sites)
| Line | Decision | Category | Code & Reason |
|---|---|---|---|
| 1197 | **KEPT** | Float/Vector Scratch Overlay | `LODWORD(igi2_frame.ptSource[3]) = (unsigned int)(uintptr_t)(ptQTask);`<br>*Decompiler union scratch accessing 32-bit halves of temporary float64/vector; never read back as pointer.* |
| 3166 | **KEPT** | Float/Vector Scratch Overlay | `LODWORD(ptHuman->atOldPos[0].vX) = (unsigned int)(uintptr_t)(result);`<br>*Decompiler union scratch accessing 32-bit halves of temporary float64/vector; never read back as pointer.* |
| 12160 | **KEPT** | Float/Vector Scratch Overlay | `LODWORD(igi2_frame.tPos.vZ) = (unsigned int)(uintptr_t)(ptQTask[77].ptPrev);`<br>*Decompiler union scratch accessing 32-bit halves of temporary float64/vector; never read back as pointer.* |
| 12184 | **KEPT** | Float/Vector Scratch Overlay | `LODWORD(igi2_frame.tPos.vZ) = (unsigned int)(uintptr_t)(ptQTask[77].ptPrev);`<br>*Decompiler union scratch accessing 32-bit halves of temporary float64/vector; never read back as pointer.* |
| 12488 | **KEPT** | Float/Vector Scratch Overlay | `LODWORD(igi2_frame.tPos.vZ) = (unsigned int)(uintptr_t)(ptQTask[77].ptPrev);`<br>*Decompiler union scratch accessing 32-bit halves of temporary float64/vector; never read back as pointer.* |
| 12512 | **KEPT** | Float/Vector Scratch Overlay | `LODWORD(igi2_frame.tPos.vZ) = (unsigned int)(uintptr_t)(ptQTask[77].ptPrev);`<br>*Decompiler union scratch accessing 32-bit halves of temporary float64/vector; never read back as pointer.* |
| 13809 | **KEPT** | Float/Vector Scratch Overlay | `LODWORD(igi2_frame.ptSource_4.vZ) = (unsigned int)(uintptr_t)(v2[1].tQTaskChildren.ptTail);`<br>*Decompiler union scratch accessing 32-bit halves of temporary float64/vector; never read back as pointer.* |
| 13810 | **KEPT** | Float/Vector Scratch Overlay | `HIDWORD(igi2_frame.ptSource_4.vZ) = (unsigned int)(uintptr_t)(v12);`<br>*Decompiler union scratch accessing 32-bit halves of temporary float64/vector; never read back as pointer.* |
| 15515 | **KEPT (WIDENED)** | Widened Cast (uintptr_t) | `*(_DWORD *)&ptQTask[32].eQTaskType = (unsigned int)(uintptr_t)(ptPrev);`<br>*Widened with (uintptr_t); non-pointer payload, index, or safely coerced integer representation.* |
| 15848 | **KEPT (WIDENED)** | Widened Cast (uintptr_t) | `*((_DWORD *)v6 + 38) = (unsigned int)(uintptr_t)(QTask_NewQTaskRef(ptTail));`<br>*Widened with (uintptr_t); non-pointer payload, index, or safely coerced integer representation.* |
| 16081 | **KEPT (WIDENED)** | Widened Cast (uintptr_t) | `v28[145] = (unsigned int)(uintptr_t)(ptQTask);`<br>*Widened with (uintptr_t); non-pointer payload, index, or safely coerced integer representation.* |
| 17395 | **KEPT (WIDENED)** | Widened Cast (uintptr_t) | `igi2_frame.v32[4] = (unsigned int)(uintptr_t)(ptQTask[77].ptPrev);`<br>*Widened with (uintptr_t); non-pointer payload, index, or safely coerced integer representation.* |
| 17398 | **KEPT (WIDENED)** | Widened Cast (uintptr_t) | `igi2_frame.v32[0] = (unsigned int)(uintptr_t)(ptTail);`<br>*Widened with (uintptr_t); non-pointer payload, index, or safely coerced integer representation.* |
| 17400 | **KEPT (WIDENED)** | Widened Cast (uintptr_t) | `igi2_frame.v32[1] = (unsigned int)(uintptr_t)(v21);`<br>*Widened with (uintptr_t); non-pointer payload, index, or safely coerced integer representation.* |
| 17421 | **KEPT (WIDENED)** | Widened Cast (uintptr_t) | `igi2_frame.v32[4] = (unsigned int)(uintptr_t)(ptQTask[77].ptPrev);`<br>*Widened with (uintptr_t); non-pointer payload, index, or safely coerced integer representation.* |
| 17424 | **KEPT (WIDENED)** | Widened Cast (uintptr_t) | `igi2_frame.v32[0] = (unsigned int)(uintptr_t)(v13);`<br>*Widened with (uintptr_t); non-pointer payload, index, or safely coerced integer representation.* |
| 17426 | **KEPT (WIDENED)** | Widened Cast (uintptr_t) | `igi2_frame.v32[1] = (unsigned int)(uintptr_t)(v14);`<br>*Widened with (uintptr_t); non-pointer payload, index, or safely coerced integer representation.* |
| 20398 | **KEPT** | Float/Vector Scratch Overlay | `LODWORD(igi2_frame.ptSource.tZ.vX) = (unsigned int)(uintptr_t)(Flow_ptFlow->ptNetManagerQTask[6].tQTaskChildren.ptMiddle);`<br>*Decompiler union scratch accessing 32-bit halves of temporary float64/vector; never read back as pointer.* |
| 20400 | **KEPT** | Float/Vector Scratch Overlay | `LODWORD(igi2_frame.ptSource.tY.vZ) = (unsigned int)(uintptr_t)(ptNext);`<br>*Decompiler union scratch accessing 32-bit halves of temporary float64/vector; never read back as pointer.* |
| 20442 | **KEPT** | Float/Vector Scratch Overlay | `LODWORD(igi2_frame.ptSource.tY.vZ) = (unsigned int)(uintptr_t)(ptQTask[87].ptPrev);`<br>*Decompiler union scratch accessing 32-bit halves of temporary float64/vector; never read back as pointer.* |
| 20444 | **KEPT** | Float/Vector Scratch Overlay | `LODWORD(igi2_frame.ptSource.tX.vZ) = (unsigned int)(uintptr_t)(ptHead);`<br>*Decompiler union scratch accessing 32-bit halves of temporary float64/vector; never read back as pointer.* |
| 20445 | **KEPT** | Float/Vector Scratch Overlay | `LODWORD(igi2_frame.ptSource.tY.vX) = (unsigned int)(uintptr_t)(ptHead);`<br>*Decompiler union scratch accessing 32-bit halves of temporary float64/vector; never read back as pointer.* |
| 20493 | **KEPT** | Float/Vector Scratch Overlay | `LODWORD(igi2_frame.ptSource.tZ.vX) = (unsigned int)(uintptr_t)(ptQTask[77].ptPrev);`<br>*Decompiler union scratch accessing 32-bit halves of temporary float64/vector; never read back as pointer.* |
| 20496 | **KEPT** | Float/Vector Scratch Overlay | `LODWORD(igi2_frame.ptSource.tX.vZ) = (unsigned int)(uintptr_t)(v34);`<br>*Decompiler union scratch accessing 32-bit halves of temporary float64/vector; never read back as pointer.* |
| 20498 | **KEPT** | Float/Vector Scratch Overlay | `LODWORD(igi2_frame.ptSource.tY.vX) = (unsigned int)(uintptr_t)(v35);`<br>*Decompiler union scratch accessing 32-bit halves of temporary float64/vector; never read back as pointer.* |
| 20519 | **KEPT** | Float/Vector Scratch Overlay | `LODWORD(igi2_frame.ptSource.tZ.vX) = (unsigned int)(uintptr_t)(ptQTask[77].ptPrev);`<br>*Decompiler union scratch accessing 32-bit halves of temporary float64/vector; never read back as pointer.* |
| 20522 | **KEPT** | Float/Vector Scratch Overlay | `LODWORD(igi2_frame.ptSource.tX.vZ) = (unsigned int)(uintptr_t)(v27);`<br>*Decompiler union scratch accessing 32-bit halves of temporary float64/vector; never read back as pointer.* |
| 20524 | **KEPT** | Float/Vector Scratch Overlay | `LODWORD(igi2_frame.ptSource.tY.vX) = (unsigned int)(uintptr_t)(v28);`<br>*Decompiler union scratch accessing 32-bit halves of temporary float64/vector; never read back as pointer.* |
| 21577 | **KEPT (WIDENED)** | Widened Cast (uintptr_t) | `*(_DWORD *)igi2_frame.eQTaskEvent = (unsigned int)(uintptr_t)(ptQTask + 1);`<br>*Widened with (uintptr_t); non-pointer payload, index, or safely coerced integer representation.* |
| 23025 | **KEPT** | Float/Vector Scratch Overlay | `LODWORD(ptHumanPlayer->tHuman.vIdealGamma) = (unsigned int)(uintptr_t)(v12[9].ptNext);`<br>*Decompiler union scratch accessing 32-bit halves of temporary float64/vector; never read back as pointer.* |
| 23164 | **KEPT (WIDENED)** | Widened Cast (uintptr_t) | `*((_DWORD *)pxContext + 1) = (unsigned int)(uintptr_t)(ptTail[16].tQTaskChildren.ptHead);`<br>*Widened with (uintptr_t); non-pointer payload, index, or safely coerced integer representation.* |
| 23984 | **KEPT (WIDENED)** | Widened Cast (uintptr_t) | `*(_DWORD *)igi2_frame.v143 = (unsigned int)(uintptr_t)(v70);`<br>*Widened with (uintptr_t); non-pointer payload, index, or safely coerced integer representation.* |
| 24145 | **KEPT (WIDENED)** | Widened Cast (uintptr_t) | `*(_DWORD *)&igi2_frame.v143[16] = (unsigned int)(uintptr_t)(&igi2_frame.nFireType);`<br>*Widened with (uintptr_t); non-pointer payload, index, or safely coerced integer representation.* |
| 26162 | **KEPT (WIDENED)** | Widened Cast (uintptr_t) | `*(_DWORD *)&ptHumanViewQTask[11].eQTaskType = (unsigned int)(uintptr_t)(ptNext);`<br>*Widened with (uintptr_t); non-pointer payload, index, or safely coerced integer representation.* |
| 26195 | **KEPT (WIDENED)** | Widened Cast (uintptr_t) | `*(_DWORD *)&ptHumanViewQTask[11].eQTaskType = (unsigned int)(uintptr_t)(ptHumanViewQTask[12].ptNext);`<br>*Widened with (uintptr_t); non-pointer payload, index, or safely coerced integer representation.* |
| 26215 | **KEPT (WIDENED)** | Widened Cast (uintptr_t) | `*(_DWORD *)&ptHumanViewQTask[11].eQTaskType = (unsigned int)(uintptr_t)(ptHumanViewQTask[12].ptNext);`<br>*Widened with (uintptr_t); non-pointer payload, index, or safely coerced integer representation.* |

### $f (3 sites)
| Line | Decision | Category | Code & Reason |
|---|---|---|---|
| 855 | **KEPT (WIDENED)** | Widened Cast (uintptr_t) | `*(_DWORD *)&ptHumanViewQTask[15].eQTaskType = (uint32_t)(uintptr_t)ptHumanViewQTask[16].ptNext;`<br>*Widened with (uintptr_t); non-pointer payload, index, or safely coerced integer representation.* |
| 863 | **KEPT (WIDENED)** | Widened Cast (uintptr_t) | `*(_DWORD *)&ptHumanViewQTask[15].eQTaskType = (uint32_t)(uintptr_t)ptHumanViewQTask[16].ptNext;`<br>*Widened with (uintptr_t); non-pointer payload, index, or safely coerced integer representation.* |
| 896 | **KEPT (WIDENED)** | Widened Cast (uintptr_t) | `*(_DWORD *)&igi2_frame.ptIntersection_88[36] = (uint32_t)(uintptr_t)((char *)&ptHumanViewQTask[11].tQTaskRefList.ptTail->ptNext`<br>*Widened with (uintptr_t); non-pointer payload, index, or safely coerced integer representation.* |

### $f (9 sites)
| Line | Decision | Category | Code & Reason |
|---|---|---|---|
| 356 | **KEPT (WIDENED)** | Widened Cast (uintptr_t) | `*v6 = (unsigned int)(uintptr_t)(*(struct QTask_s **)((char *)&(*p_ptPrev)->ptNext + v5));`<br>*Widened with (uintptr_t); non-pointer payload, index, or safely coerced integer representation.* |
| 357 | **KEPT (WIDENED)** | Widened Cast (uintptr_t) | `v6[15] = (unsigned int)(uintptr_t)(*(struct QTask_s **)((char *)&(*p_ptPrev)->ptPrev + v5));`<br>*Widened with (uintptr_t); non-pointer payload, index, or safely coerced integer representation.* |
| 358 | **KEPT (WIDENED)** | Widened Cast (uintptr_t) | `v6[30] = (unsigned int)(uintptr_t)(*(struct QTask_s **)((char *)&(*p_ptPrev)->tQTaskChildren.ptHead + v5));`<br>*Widened with (uintptr_t); non-pointer payload, index, or safely coerced integer representation.* |
| 359 | **KEPT (WIDENED)** | Widened Cast (uintptr_t) | `v6[45] = (unsigned int)(uintptr_t)(*(struct QTask_s **)((char *)&(*p_ptPrev)->tQTaskChildren.ptMiddle + v5));`<br>*Widened with (uintptr_t); non-pointer payload, index, or safely coerced integer representation.* |
| 360 | **KEPT (WIDENED)** | Widened Cast (uintptr_t) | `v6[60] = (unsigned int)(uintptr_t)(*(struct QTask_s **)((char *)&(*p_ptPrev)->tQTaskChildren.ptTail + v5));`<br>*Widened with (uintptr_t); non-pointer payload, index, or safely coerced integer representation.* |
| 361 | **KEPT (WIDENED)** | Widened Cast (uintptr_t) | `v6[75] = (unsigned int)(uintptr_t)(*(struct QReference_s **)((char *)&(*p_ptPrev)->tQTaskRefList.ptHead + v5));`<br>*Widened with (uintptr_t); non-pointer payload, index, or safely coerced integer representation.* |
| 362 | **KEPT (WIDENED)** | Widened Cast (uintptr_t) | `v6[90] = (unsigned int)(uintptr_t)(*(struct QReference_s **)((char *)&(*p_ptPrev)->tQTaskRefList.ptMiddle + v5));`<br>*Widened with (uintptr_t); non-pointer payload, index, or safely coerced integer representation.* |
| 377 | **KEPT (WIDENED)** | Widened Cast (uintptr_t) | `*iDamageParta = (unsigned int)(uintptr_t)(*(struct QTask_s **)((char *)&(*p_ptPrev)->ptNext + v3));`<br>*Widened with (uintptr_t); non-pointer payload, index, or safely coerced integer representation.* |
| 3547 | **KEPT (WIDENED)** | Widened Cast (uintptr_t) | `tGrenadeEvent.eTeam = (int)(uintptr_t)v10;`<br>*Widened with (uintptr_t); non-pointer payload, index, or safely coerced integer representation.* |

### $f (14 sites)
| Line | Decision | Category | Code & Reason |
|---|---|---|---|
| 920 | **KEPT (WIDENED)** | Widened Cast (uintptr_t) | `return (int)(uintptr_t)tmp;`<br>*Widened with (uintptr_t); non-pointer payload, index, or safely coerced integer representation.* |
| 1726 | **KEPT (WIDENED)** | Widened Cast (uintptr_t) | `*(_DWORD *)&ptQTask[215].eQTaskType = (uint32_t)(uintptr_t)ptQTask[215].ptParent;`<br>*Widened with (uintptr_t); non-pointer payload, index, or safely coerced integer representation.* |
| 2384 | **KEPT (WIDENED)** | Widened Cast (uintptr_t) | `int ptMiddle = (int)(uintptr_t)p_tQTaskChildren->ptMiddle;`<br>*Widened with (uintptr_t); non-pointer payload, index, or safely coerced integer representation.* |
| 3390 | **KEPT** | Float/Vector Scratch Overlay | `LODWORD(igi2_frame.tReal32x3.vY) = (uint32_t)(uintptr_t)p_tQTaskChildren->ptMiddle;`<br>*Decompiler union scratch accessing 32-bit halves of temporary float64/vector; never read back as pointer.* |
| 3515 | **KEPT** | Float/Vector Scratch Overlay | `HIDWORD(igi2_frame.v31.tToInquireContext.tPosition.vZ) = (uint32_t)(uintptr_t)p_tQTaskChildren[2].ptMiddle;`<br>*Decompiler union scratch accessing 32-bit halves of temporary float64/vector; never read back as pointer.* |
| 3516 | **KEPT** | Float/Vector Scratch Overlay | `LODWORD(igi2_frame.v31.tToInquireContext.tPosition.vZ) = (uint32_t)(uintptr_t)ptHead;`<br>*Decompiler union scratch accessing 32-bit halves of temporary float64/vector; never read back as pointer.* |
| 3587 | **KEPT** | Float/Vector Scratch Overlay | `LODWORD(igi2_frame.v31.tToMoveContext.tPosition.vX) = (uint32_t)(uintptr_t)v17->ptHead;`<br>*Decompiler union scratch accessing 32-bit halves of temporary float64/vector; never read back as pointer.* |
| 3588 | **KEPT** | Float/Vector Scratch Overlay | `LODWORD(igi2_frame.v31.tToMoveContext.tPosition.vY) = (uint32_t)(uintptr_t)v19;`<br>*Decompiler union scratch accessing 32-bit halves of temporary float64/vector; never read back as pointer.* |
| 3589 | **KEPT** | Float/Vector Scratch Overlay | `HIDWORD(igi2_frame.v31.tToMoveContext.tPosition.vX) = (uint32_t)(uintptr_t)ptMiddle;`<br>*Decompiler union scratch accessing 32-bit halves of temporary float64/vector; never read back as pointer.* |
| 6990 | **KEPT (WIDENED)** | Widened Cast (uintptr_t) | `*((_DWORD *)&ptQTask[3].tQTaskChildren.ptMiddle + 28 * v12 + igi2_frame.v25) = (uint32_t)(uintptr_t)result;`<br>*Widened with (uintptr_t); non-pointer payload, index, or safely coerced integer representation.* |
| 7005 | **KEPT (WIDENED)** | Widened Cast (uintptr_t) | `v16[11] = (uint32_t)(uintptr_t)QTask_NewQTaskRef(v21);`<br>*Widened with (uintptr_t); non-pointer payload, index, or safely coerced integer representation.* |
| 7018 | **KEPT (WIDENED)** | Widened Cast (uintptr_t) | `v16[3] = (uint32_t)(uintptr_t)v22;`<br>*Widened with (uintptr_t); non-pointer payload, index, or safely coerced integer representation.* |
| 7022 | **KEPT (WIDENED)** | Widened Cast (uintptr_t) | `v16[20] = (uint32_t)(uintptr_t)result;`<br>*Widened with (uintptr_t); non-pointer payload, index, or safely coerced integer representation.* |
| 7065 | **KEPT (WIDENED)** | Widened Cast (uintptr_t) | `*((_DWORD *)&ptQTask[92].eQTaskType + 28 * v12 + igi2_frame.v26) = (uint32_t)(uintptr_t)result;`<br>*Widened with (uintptr_t); non-pointer payload, index, or safely coerced integer representation.* |

### $f (15 sites)
| Line | Decision | Category | Code & Reason |
|---|---|---|---|
| 1668 | **KEPT (WIDENED)** | Widened Cast (uintptr_t) | `v4[2] = (unsigned int)(uintptr_t)(v5[1].ptNext);`<br>*Widened with (uintptr_t); non-pointer payload, index, or safely coerced integer representation.* |
| 1671 | **KEPT (WIDENED)** | Widened Cast (uintptr_t) | `v4[10] = (unsigned int)(uintptr_t)(v7->ptNext);`<br>*Widened with (uintptr_t); non-pointer payload, index, or safely coerced integer representation.* |
| 1672 | **KEPT (WIDENED)** | Widened Cast (uintptr_t) | `v4[11] = (unsigned int)(uintptr_t)(v7->ptPrev);`<br>*Widened with (uintptr_t); non-pointer payload, index, or safely coerced integer representation.* |
| 1674 | **KEPT (WIDENED)** | Widened Cast (uintptr_t) | `v4[12] = (unsigned int)(uintptr_t)(v7[1].ptNext);`<br>*Widened with (uintptr_t); non-pointer payload, index, or safely coerced integer representation.* |
| 1724 | **KEPT (WIDENED)** | Widened Cast (uintptr_t) | `v5[2] = (unsigned int)(uintptr_t)(v6);`<br>*Widened with (uintptr_t); non-pointer payload, index, or safely coerced integer representation.* |
| 1735 | **KEPT (WIDENED)** | Widened Cast (uintptr_t) | `v5[3] = (unsigned int)(uintptr_t)(v7);`<br>*Widened with (uintptr_t); non-pointer payload, index, or safely coerced integer representation.* |
| 1972 | **KEPT (WIDENED)** | Widened Cast (uintptr_t) | `v5[2] = (unsigned int)(uintptr_t)(v6);`<br>*Widened with (uintptr_t); non-pointer payload, index, or safely coerced integer representation.* |
| 2031 | **KEPT (WIDENED)** | Widened Cast (uintptr_t) | `v5[2] = (unsigned int)(uintptr_t)(v6);`<br>*Widened with (uintptr_t); non-pointer payload, index, or safely coerced integer representation.* |
| 2726 | **KEPT (WIDENED)** | Widened Cast (uintptr_t) | `v5[10] = (unsigned int)(uintptr_t)(v7);`<br>*Widened with (uintptr_t); non-pointer payload, index, or safely coerced integer representation.* |
| 4592 | **KEPT** | Float/Vector Scratch Overlay | `LODWORD(igi2_frame.ptQTask.tDirection.vX) = (unsigned int)(uintptr_t)(v4[5].ptNext);`<br>*Decompiler union scratch accessing 32-bit halves of temporary float64/vector; never read back as pointer.* |
| 6655 | **KEPT (WIDENED)** | Widened Cast (uintptr_t) | `*(_DWORD *)&ptQTask[748].eQTaskType = (unsigned int)(uintptr_t)(v25);`<br>*Widened with (uintptr_t); non-pointer payload, index, or safely coerced integer representation.* |
| 8383 | **KEPT (WIDENED)** | Widened Cast (uintptr_t) | `*(_DWORD *)&igi2_frame.v29.isEvaluate = (unsigned int)(uintptr_t)(ptQTask[111].tQTaskChildren.ptTail);`<br>*Widened with (uintptr_t); non-pointer payload, index, or safely coerced integer representation.* |
| 8791 | **KEPT (WIDENED)** | Widened Cast (uintptr_t) | `*(_DWORD *)&v2[217].eQTaskType = (unsigned int)(uintptr_t)(ptQTask[742].ptPrev);`<br>*Widened with (uintptr_t); non-pointer payload, index, or safely coerced integer representation.* |
| 10498 | **KEPT** | Float/Vector Scratch Overlay | `LODWORD(ptHumanAI->tCommon.tAimPosition.vY) = (unsigned int)(uintptr_t)(v31);`<br>*Decompiler union scratch accessing 32-bit halves of temporary float64/vector; never read back as pointer.* |
| 12548 | **KEPT (WIDENED)** | Widened Cast (uintptr_t) | `*(_DWORD *)&ptQTask[748].eQTaskType = (unsigned int)(uintptr_t)(*v3);`<br>*Widened with (uintptr_t); non-pointer payload, index, or safely coerced integer representation.* |

### $f (1 sites)
| Line | Decision | Category | Code & Reason |
|---|---|---|---|
| 4604 | **KEPT (WIDENED)** | Widened Cast (uintptr_t) | `*(_DWORD *)&ptHumanAI->zStandActionAnimation[8] = (uint32_t)(uintptr_t)((char *)&HumanAI_atMovementQueueItems[840].tNode.ptPrev + 1);`<br>*Widened with (uintptr_t); non-pointer payload, index, or safely coerced integer representation.* |

### $f (10 sites)
| Line | Decision | Category | Code & Reason |
|---|---|---|---|
| 513 | **KEPT (WIDENED)** | Widened Cast (uintptr_t) | `*((_DWORD *)pxData + 10) = (int)(uintptr_t)v5;`<br>*Widened with (uintptr_t); non-pointer payload, index, or safely coerced integer representation.* |
| 529 | **KEPT (WIDENED)** | Widened Cast (uintptr_t) | `*((_DWORD *)&MenuManager_ptQTask[251].tQTaskChildren.ptMiddle + (int)(uintptr_t)MenuManager_ptQTask[251].tQTaskChildren.ptHead) = (uint32_t)(uintptr_t)MenuManager_ptQTask[1].ptNext;`<br>*Widened with (uintptr_t); non-pointer payload, index, or safely coerced integer representation.* |
| 560 | **KEPT (WIDENED)** | Widened Cast (uintptr_t) | `*((_DWORD *)&MenuManager_ptQTask[251].tQTaskChildren.ptMiddle + (int)(uintptr_t)MenuManager_ptQTask[251].tQTaskChildren.ptHead) = (uint32_t)(uintptr_t)MenuManager_ptQTask[1].ptNext;`<br>*Widened with (uintptr_t); non-pointer payload, index, or safely coerced integer representation.* |
| 746 | **KEPT (WIDENED)** | Widened Cast (uintptr_t) | `v3[2511] = (uint32_t)(uintptr_t)v5;`<br>*Widened with (uintptr_t); non-pointer payload, index, or safely coerced integer representation.* |
| 778 | **KEPT (WIDENED)** | Widened Cast (uintptr_t) | `if ( (unsigned int)(uintptr_t)v4 < 0x1000 )`<br>*Widened with (uintptr_t); non-pointer payload, index, or safely coerced integer representation.* |
| 780 | **KEPT (WIDENED)** | Widened Cast (uintptr_t) | `v5 = Level_atLevelQTaskID[(uint32_t)(uintptr_t)v4];`<br>*Widened with (uintptr_t); non-pointer payload, index, or safely coerced integer representation.* |
| 820 | **KEPT (WIDENED)** | Widened Cast (uintptr_t) | `*((_DWORD *)pxData + 11) = (int)(uintptr_t)v4;`<br>*Widened with (uintptr_t); non-pointer payload, index, or safely coerced integer representation.* |
| 1767 | **KEPT (WIDENED)** | Widened Cast (uintptr_t) | `*(_DWORD *)&ptQTask[250].eQTaskType = (uint32_t)(uintptr_t)ptTail[1].tQTaskChildren.ptHead;`<br>*Widened with (uintptr_t); non-pointer payload, index, or safely coerced integer representation.* |
| 1927 | **KEPT (WIDENED)** | Widened Cast (uintptr_t) | `*(_DWORD *)&ptQTask[8].eQTaskType = (uint32_t)(uintptr_t)ptQTask[8].ptParent;`<br>*Widened with (uintptr_t); non-pointer payload, index, or safely coerced integer representation.* |
| 1937 | **KEPT (WIDENED)** | Widened Cast (uintptr_t) | `*(_DWORD *)&ptQTask[8].eQTaskType = (uint32_t)(uintptr_t)ptQTask[8].ptParent;`<br>*Widened with (uintptr_t); non-pointer payload, index, or safely coerced integer representation.* |

### $f (3 sites)
| Line | Decision | Category | Code & Reason |
|---|---|---|---|
| 286 | **KEPT (WIDENED)** | Widened Cast (uintptr_t) | `*((_DWORD *)pxContext + 1) = (unsigned int)(uintptr_t)ptQTask[1].tQTaskChildren.ptHead;`<br>*Widened with (uintptr_t); non-pointer payload, index, or safely coerced integer representation.* |
| 287 | **KEPT (WIDENED)** | Widened Cast (uintptr_t) | `*((_DWORD *)pxContext + 2) = (unsigned int)(uintptr_t)ptQTask[1].tQTaskChildren.ptMiddle;`<br>*Widened with (uintptr_t); non-pointer payload, index, or safely coerced integer representation.* |
| 325 | **KEPT (WIDENED)** | Widened Cast (uintptr_t) | `*((_DWORD *)pxContext + 2) = (unsigned int)(uintptr_t)&v6[v5];`<br>*Widened with (uintptr_t); non-pointer payload, index, or safely coerced integer representation.* |

### $f (5 sites)
| Line | Decision | Category | Code & Reason |
|---|---|---|---|
| 373 | **KEPT (WIDENED)** | Widened Cast (uintptr_t) | `int mouseDelta = (int)igi2_frame.ptInputContext - (int)(uintptr_t)igi2_frame.vCarretSpeeda;`<br>*Widened with (uintptr_t); non-pointer payload, index, or safely coerced integer representation.* |
| 375 | **KEPT (WIDENED)** | Widened Cast (uintptr_t) | `int barLength = (int)(uintptr_t)ptQTask[4].tQTaskRefList.ptHead`<br>*Widened with (uintptr_t); non-pointer payload, index, or safely coerced integer representation.* |
| 381 | **KEPT (WIDENED)** | Widened Cast (uintptr_t) | `int mouseDelta = (int)(uintptr_t)igi2_frame.ptArrowButton1 - (int)(uintptr_t)v15;`<br>*Widened with (uintptr_t); non-pointer payload, index, or safely coerced integer representation.* |
| 382 | **KEPT (WIDENED)** | Widened Cast (uintptr_t) | `int barLength = (int)(uintptr_t)ptQTask[4].tQTaskRefList.ptHead`<br>*Widened with (uintptr_t); non-pointer payload, index, or safely coerced integer representation.* |
| 395 | **KEPT (WIDENED)** | Widened Cast (uintptr_t) | `int nSteps = (int)(uintptr_t)v20 - 1;`<br>*Widened with (uintptr_t); non-pointer payload, index, or safely coerced integer representation.* |

### $f (5 sites)
| Line | Decision | Category | Code & Reason |
|---|---|---|---|
| 1284 | **KEPT (WIDENED)** | Widened Cast (uintptr_t) | `*((_DWORD *)pxObject + 191) = (uint32_t)(uintptr_t)v2[6];`<br>*Widened with (uintptr_t); non-pointer payload, index, or safely coerced integer representation.* |
| 1305 | **KEPT (WIDENED)** | Widened Cast (uintptr_t) | `*((_DWORD *)pxObject + 207) = (uint32_t)(uintptr_t)v2[6];`<br>*Widened with (uintptr_t); non-pointer payload, index, or safely coerced integer representation.* |
| 1323 | **KEPT (WIDENED)** | Widened Cast (uintptr_t) | `*((_DWORD *)pxObject + 44) = (uint32_t)(uintptr_t)v2[7];`<br>*Widened with (uintptr_t); non-pointer payload, index, or safely coerced integer representation.* |
| 1324 | **KEPT (WIDENED)** | Widened Cast (uintptr_t) | `*((_DWORD *)pxObject + 48) = (uint32_t)(uintptr_t)v11;`<br>*Widened with (uintptr_t); non-pointer payload, index, or safely coerced integer representation.* |
| 2398 | **KEPT (WIDENED)** | Widened Cast (uintptr_t) | `*(_DWORD *)(pxObject[10] + 632) = (uint32_t)(uintptr_t)((char *)&MTP_atLODVirModel[11].atBoneVertexRefs[28].atVertexRefs[780].iVertex`<br>*Widened with (uintptr_t); non-pointer payload, index, or safely coerced integer representation.* |

### $f (29 sites)
| Line | Decision | Category | Code & Reason |
|---|---|---|---|
| 440 | **KEPT (WIDENED)** | Widened Cast (uintptr_t) | `*((_BYTE *)&ptNetManagerQTask[3].tQTaskChildren.ptHead + v15 + 3) = (unsigned int)(uintptr_t)(NextSiblingOfType[5].ptPrev);`<br>*Widened with (uintptr_t); non-pointer payload, index, or safely coerced integer representation.* |
| 450 | **KEPT (WIDENED)** | Widened Cast (uintptr_t) | `*p_ptHead = (unsigned int)(uintptr_t)(NextSiblingOfType[5].tQTaskChildren.ptTail);`<br>*Widened with (uintptr_t); non-pointer payload, index, or safely coerced integer representation.* |
| 776 | **KEPT (WIDENED)** | Widened Cast (uintptr_t) | `while ( (int)(uintptr_t)ptHead[1].ptNext <= (int)(uintptr_t)v1[1].ptNext )`<br>*Widened with (uintptr_t); non-pointer payload, index, or safely coerced integer representation.* |
| 3812 | **KEPT (WIDENED)** | Widened Cast (uintptr_t) | `LOBYTE(v8) = (unsigned int)(uintptr_t)(v0[80].tQTaskChildren.ptTail);`<br>*Widened with (uintptr_t); non-pointer payload, index, or safely coerced integer representation.* |
| 6055 | **KEPT (WIDENED)** | Widened Cast (uintptr_t) | `*(_DWORD *)igi2_frame.zEnd = (unsigned int)(uintptr_t)(&v2[-ptNetManager->anRunTimer[1]]);`<br>*Widened with (uintptr_t); non-pointer payload, index, or safely coerced integer representation.* |
| 6085 | **KEPT (WIDENED)** | Widened Cast (uintptr_t) | `*(_DWORD *)ptNetManager[1].tServerGameSettings.zServerName = (unsigned int)(uintptr_t)(v2);`<br>*Widened with (uintptr_t); non-pointer payload, index, or safely coerced integer representation.* |
| 6205 | **KEPT (WIDENED)** | Widened Cast (uintptr_t) | `*(_DWORD *)igi2_frame.zEnd = (unsigned int)(uintptr_t)(ClientFromNetworkID);`<br>*Widened with (uintptr_t); non-pointer payload, index, or safely coerced integer representation.* |
| 7109 | **KEPT (WIDENED)** | Widened Cast (uintptr_t) | `igi2_frame.v57[0] = (unsigned int)(uintptr_t)(v22);`<br>*Widened with (uintptr_t); non-pointer payload, index, or safely coerced integer representation.* |
| 7113 | **KEPT (WIDENED)** | Widened Cast (uintptr_t) | `*((_BYTE *)&v23->ptNext + ((char *)&igi2_frame.v57[33] - (char *)&v15[2])) = (unsigned int)(uintptr_t)(v23->ptNext);`<br>*Widened with (uintptr_t); non-pointer payload, index, or safely coerced integer representation.* |
| 7121 | **KEPT (WIDENED)** | Widened Cast (uintptr_t) | `*((_BYTE *)&p_tQTaskChildren->ptHead + ((char *)&igi2_frame.v57[49] - (char *)&v15[5].tQTaskChildren)) = (unsigned int)(uintptr_t)(p_tQTaskChildren->ptHead);`<br>*Widened with (uintptr_t); non-pointer payload, index, or safely coerced integer representation.* |
| 7146 | **KEPT (WIDENED)** | Widened Cast (uintptr_t) | `igi2_frame.v57[3] = (unsigned int)(uintptr_t)(igi2_frame.ptTail[3].tQTaskRefList.ptTail);`<br>*Widened with (uintptr_t); non-pointer payload, index, or safely coerced integer representation.* |
| 7150 | **KEPT (WIDENED)** | Widened Cast (uintptr_t) | `igi2_frame.v57[30] = (unsigned int)(uintptr_t)(igi2_frame.v54[16].tQTaskChildren.ptHead);`<br>*Widened with (uintptr_t); non-pointer payload, index, or safely coerced integer representation.* |
| 7196 | **KEPT (WIDENED)** | Widened Cast (uintptr_t) | `igi2_frame.v60[v38] = (unsigned int)(uintptr_t)(*(v39 - 13));`<br>*Widened with (uintptr_t); non-pointer payload, index, or safely coerced integer representation.* |
| 7580 | **KEPT (WIDENED)** | Widened Cast (uintptr_t) | `*(_DWORD *)&v8[6].eQTaskType = (unsigned int)(uintptr_t)(v7[4]);`<br>*Widened with (uintptr_t); non-pointer payload, index, or safely coerced integer representation.* |
| 7581 | **KEPT (WIDENED)** | Widened Cast (uintptr_t) | `*(_DWORD *)&v8[7].eQTaskType = (unsigned int)(uintptr_t)(v7[14]);`<br>*Widened with (uintptr_t); non-pointer payload, index, or safely coerced integer representation.* |
| 7898 | **KEPT (WIDENED)** | Widened Cast (uintptr_t) | `BYTE1(ptNetManagerQTask[4].tQTaskChildren.ptMiddle) = (unsigned int)(uintptr_t)(FirstChildOfType[1].ptNext);`<br>*Widened with (uintptr_t); non-pointer payload, index, or safely coerced integer representation.* |
| 7900 | **KEPT (WIDENED)** | Widened Cast (uintptr_t) | `BYTE2(ptNetManagerQTask[4].tQTaskChildren.ptMiddle) = (unsigned int)(uintptr_t)(FirstChildOfType[1].tQTaskChildren.ptHead);`<br>*Widened with (uintptr_t); non-pointer payload, index, or safely coerced integer representation.* |
| 7901 | **KEPT (WIDENED)** | Widened Cast (uintptr_t) | `LOBYTE(ptNetManagerQTask[4].tQTaskChildren.ptMiddle) = (unsigned int)(uintptr_t)(FirstChildOfType[1].tQTaskChildren.ptMiddle);`<br>*Widened with (uintptr_t); non-pointer payload, index, or safely coerced integer representation.* |
| 7902 | **KEPT (WIDENED)** | Widened Cast (uintptr_t) | `*(_DWORD *)&ptNetManagerQTask[4].eQTaskType = (unsigned int)(uintptr_t)(FirstChildOfType[1].tQTaskChildren.ptTail);`<br>*Widened with (uintptr_t); non-pointer payload, index, or safely coerced integer representation.* |
| 8118 | **KEPT (WIDENED)** | Widened Cast (uintptr_t) | `result[2] = (unsigned int)(uintptr_t)(a1);`<br>*Widened with (uintptr_t); non-pointer payload, index, or safely coerced integer representation.* |
| 9310 | **KEPT** | Sentinel String Address | `v7[4] = (unsigned int)(uintptr_t)(&g_zInitialValue);`<br>*Sentinel empty string constant address (&g_zInitialValue) assigned to text buffer field.* |
| 9494 | **KEPT (WIDENED)** | Widened Cast (uintptr_t) | `igi2_frame.v11[v4] = (unsigned int)(uintptr_t)(ptParent);`<br>*Widened with (uintptr_t); non-pointer payload, index, or safely coerced integer representation.* |
| 9927 | **KEPT** | Sentinel String Address | `*(_DWORD *)&igi2_frame.zTemp[16] = (unsigned int)(uintptr_t)(&g_zInitialValue);`<br>*Sentinel empty string constant address (&g_zInitialValue) assigned to text buffer field.* |
| 10083 | **KEPT** | Sentinel String Address | `*(_DWORD *)&igi2_frame.zIP[16] = (unsigned int)(uintptr_t)(&g_zInitialValue);`<br>*Sentinel empty string constant address (&g_zInitialValue) assigned to text buffer field.* |
| 10138 | **KEPT** | Sentinel String Address | `*(_DWORD *)&zTemp[16] = (unsigned int)(uintptr_t)(&g_zInitialValue);`<br>*Sentinel empty string constant address (&g_zInitialValue) assigned to text buffer field.* |
| 10244 | **KEPT** | Sentinel String Address | `*(_DWORD *)&igi2_frame.zTemp[16] = (unsigned int)(uintptr_t)(&g_zInitialValue);`<br>*Sentinel empty string constant address (&g_zInitialValue) assigned to text buffer field.* |
| 10451 | **KEPT** | Sentinel String Address | `*(_DWORD *)&igi2_frame.zResponse[16] = (unsigned int)(uintptr_t)(&g_zInitialValue);`<br>*Sentinel empty string constant address (&g_zInitialValue) assigned to text buffer field.* |
| 10580 | **KEPT** | Sentinel String Address | `*(_DWORD *)&zTemp[16] = (unsigned int)(uintptr_t)(&g_zInitialValue);`<br>*Sentinel empty string constant address (&g_zInitialValue) assigned to text buffer field.* |
| 10782 | **KEPT** | Sentinel String Address | `*(_DWORD *)&zTemp[16] = (unsigned int)(uintptr_t)(&g_zInitialValue);`<br>*Sentinel empty string constant address (&g_zInitialValue) assigned to text buffer field.* |

### $f (4 sites)
| Line | Decision | Category | Code & Reason |
|---|---|---|---|
| 183 | **KEPT (WIDENED)** | Widened Cast (uintptr_t) | `*((_DWORD *)v3 + 10) = (uint32_t)(uintptr_t)v13;`<br>*Widened with (uintptr_t); non-pointer payload, index, or safely coerced integer representation.* |
| 196 | **KEPT (WIDENED)** | Widened Cast (uintptr_t) | `*((_DWORD *)v3 + 9) = (uint32_t)(uintptr_t)v16;`<br>*Widened with (uintptr_t); non-pointer payload, index, or safely coerced integer representation.* |
| 417 | **KEPT (WIDENED)** | Widened Cast (uintptr_t) | `*(_DWORD *)(v5 + 36) = (uint32_t)(uintptr_t)ptHead;`<br>*Widened with (uintptr_t); non-pointer payload, index, or safely coerced integer representation.* |
| 421 | **KEPT (WIDENED)** | Widened Cast (uintptr_t) | `*(_DWORD *)(v5 + 40) = (uint32_t)(uintptr_t)v30[7].tQTaskRefList.ptHead;`<br>*Widened with (uintptr_t); non-pointer payload, index, or safely coerced integer representation.* |

### $f (7 sites)
| Line | Decision | Category | Code & Reason |
|---|---|---|---|
| 49 | **KEPT (WIDENED)** | Network Wire Serialization | `*(_DWORD *)((char *)pxContext + 6) = (uint32_t)(uintptr_t)ptQTask[10].tQTaskChildren.ptTail;`<br>*Serialization packet payload write (integer IDs, ammo counts stored in QTask union slots for wire transmission).* |
| 51 | **KEPT (WIDENED)** | Network Wire Serialization | `*(_DWORD *)((char *)pxContext + 10) = (uint32_t)(uintptr_t)ptQTask[8].ptNext;`<br>*Serialization packet payload write (integer IDs, ammo counts stored in QTask union slots for wire transmission).* |
| 52 | **KEPT (WIDENED)** | Network Wire Serialization | `*(_DWORD *)((char *)pxContext + 14) = (uint32_t)(uintptr_t)ptQTask[8].ptPrev;`<br>*Serialization packet payload write (integer IDs, ammo counts stored in QTask union slots for wire transmission).* |
| 53 | **KEPT (WIDENED)** | Network Wire Serialization | `*(_DWORD *)((char *)pxContext + 18) = (uint32_t)(uintptr_t)ptQTask[8].tQTaskChildren.ptHead;`<br>*Serialization packet payload write (integer IDs, ammo counts stored in QTask union slots for wire transmission).* |
| 1656 | **KEPT (WIDENED)** | Network Wire Serialization | `*(_DWORD *)(a2 + 30) = (uint32_t)(uintptr_t)a1[8].tQTaskRefList.ptTail;`<br>*Serialization packet payload write (integer IDs, ammo counts stored in QTask union slots for wire transmission).* |
| 1657 | **KEPT (WIDENED)** | Network Wire Serialization | `*(_DWORD *)(a2 + 34) = (uint32_t)(uintptr_t)a1[9].ptNext;`<br>*Serialization packet payload write (integer IDs, ammo counts stored in QTask union slots for wire transmission).* |
| 1658 | **KEPT (WIDENED)** | Network Wire Serialization | `*(_DWORD *)(a2 + 38) = (uint32_t)(uintptr_t)a1[9].tQTaskChildren.ptMiddle;`<br>*Serialization packet payload write (integer IDs, ammo counts stored in QTask union slots for wire transmission).* |

### $f (2 sites)
| Line | Decision | Category | Code & Reason |
|---|---|---|---|
| 267 | **KEPT** | Float/Vector Scratch Overlay | `LODWORD(v2[1].vZ) = (uint32_t)(uintptr_t)v5;`<br>*Decompiler union scratch accessing 32-bit halves of temporary float64/vector; never read back as pointer.* |
| 274 | **KEPT** | Float/Vector Scratch Overlay | `LODWORD(v2[2].vZ) = (uint32_t)(uintptr_t)v10;`<br>*Decompiler union scratch accessing 32-bit halves of temporary float64/vector; never read back as pointer.* |

### $f (1 sites)
| Line | Decision | Category | Code & Reason |
|---|---|---|---|
| 365 | **KEPT (WIDENED)** | Widened Cast (uintptr_t) | `doorConfig[0] = (uint32_t)(uintptr_t)v6[7].tQTaskRefList.ptHead;`<br>*Widened with (uintptr_t); non-pointer payload, index, or safely coerced integer representation.* |

### $f (4 sites)
| Line | Decision | Category | Code & Reason |
|---|---|---|---|
| 189 | **KEPT (WIDENED)** | Widened Cast (uintptr_t) | `*(_DWORD *)&igi2_frame.Real64x3_Rotate_tTemp[36] = (uint32_t)(uintptr_t)((char *)&ptQTask[5].ptNext->ptNext + v16 + 1);`<br>*Widened with (uintptr_t); non-pointer payload, index, or safely coerced integer representation.* |
| 222 | **KEPT (WIDENED)** | Widened Cast (uintptr_t) | `*(_DWORD *)v3 = (uint32_t)(uintptr_t)v6;`<br>*Widened with (uintptr_t); non-pointer payload, index, or safely coerced integer representation.* |
| 317 | **KEPT (WIDENED)** | Widened Cast (uintptr_t) | `*v5 = (uint32_t)(uintptr_t)v6[7].tQTaskRefList.ptHead;`<br>*Widened with (uintptr_t); non-pointer payload, index, or safely coerced integer representation.* |
| 333 | **KEPT (WIDENED)** | Widened Cast (uintptr_t) | `*(v5 + 2) = (uint32_t)(uintptr_t)v13[7].tQTaskRefList.ptHead;`<br>*Widened with (uintptr_t); non-pointer payload, index, or safely coerced integer representation.* |

### $f (1 sites)
| Line | Decision | Category | Code & Reason |
|---|---|---|---|
| 146 | **KEPT (WIDENED)** | Widened Cast (uintptr_t) | `*((_DWORD *)&igi2_frame.aptGear.vX + v8) = (uint32_t)(uintptr_t)FirstChildOfType;`<br>*Widened with (uintptr_t); non-pointer payload, index, or safely coerced integer representation.* |

### $f (3 sites)
| Line | Decision | Category | Code & Reason |
|---|---|---|---|
| 248 | **KEPT (WIDENED)** | Widened Cast (uintptr_t) | `*(_DWORD *)&igi2_frame.Real64x3_Rotate_tTemp[36] = (uint32_t)(uintptr_t)((char *)&ptNext->ptNext + v13 + 1);`<br>*Widened with (uintptr_t); non-pointer payload, index, or safely coerced integer representation.* |
| 354 | **KEPT (WIDENED)** | Widened Cast (uintptr_t) | `*(_DWORD *)(v2 + 12) = (uint32_t)(uintptr_t)v9;`<br>*Widened with (uintptr_t); non-pointer payload, index, or safely coerced integer representation.* |
| 772 | **KEPT (WIDENED)** | Widened Cast (uintptr_t) | `dword_834E068 = (uint32_t)(uintptr_t)v2;`<br>*Widened with (uintptr_t); non-pointer payload, index, or safely coerced integer representation.* |

### $f (3 sites)
| Line | Decision | Category | Code & Reason |
|---|---|---|---|
| 257 | **KEPT (WIDENED)** | Widened Cast (uintptr_t) | `*(_DWORD *)v4 = (uint32_t)(uintptr_t)v6;`<br>*Widened with (uintptr_t); non-pointer payload, index, or safely coerced integer representation.* |
| 264 | **KEPT (WIDENED)** | Widened Cast (uintptr_t) | `*((_DWORD *)v4 + 1) = (uint32_t)(uintptr_t)pxContext;`<br>*Widened with (uintptr_t); non-pointer payload, index, or safely coerced integer representation.* |
| 319 | **KEPT (WIDENED)** | Widened Cast (uintptr_t) | `*(_DWORD *)v5 = (uint32_t)(uintptr_t)v9[7].tQTaskRefList.ptHead;`<br>*Widened with (uintptr_t); non-pointer payload, index, or safely coerced integer representation.* |

### $f (1 sites)
| Line | Decision | Category | Code & Reason |
|---|---|---|---|
| 667 | **KEPT (WIDENED)** | Widened Cast (uintptr_t) | `*((_DWORD *)pxContext + 2) = (unsigned int)(uintptr_t)ptQTask[56].tQTaskChildren.ptTail;`<br>*Widened with (uintptr_t); non-pointer payload, index, or safely coerced integer representation.* |

### $f (2 sites)
| Line | Decision | Category | Code & Reason |
|---|---|---|---|
| 74 | **KEPT** | Float/Vector Scratch Overlay | `LODWORD(igi2_frame.tSetPositionContext.tOrientation.tY.vX) = (uint32_t)(uintptr_t)((char *)&ptQTask[9].tQTaskRefList.ptTail->ptNext`<br>*Decompiler union scratch accessing 32-bit halves of temporary float64/vector; never read back as pointer.* |
| 103 | **KEPT** | Float/Vector Scratch Overlay | `LODWORD(igi2_frame.tSetPositionContext.tOrientation.tY.vX) = (uint32_t)(uintptr_t)((char *)&ptQTask[9].tQTaskRefList.ptTail->ptNext`<br>*Decompiler union scratch accessing 32-bit halves of temporary float64/vector; never read back as pointer.* |

### $f (3 sites)
| Line | Decision | Category | Code & Reason |
|---|---|---|---|
| 162 | **KEPT (WIDENED)** | Network Wire Serialization | `*((_DWORD *)pxContext + 3) = (unsigned int)(uintptr_t)(ptQTask + 1);`<br>*Serialization packet payload write (integer IDs, ammo counts stored in QTask union slots for wire transmission).* |
| 163 | **KEPT (WIDENED)** | Network Wire Serialization | `*((_DWORD *)pxContext + 4) = (unsigned int)(uintptr_t)((char *)ptQTask + 124);`<br>*Serialization packet payload write (integer IDs, ammo counts stored in QTask union slots for wire transmission).* |
| 190 | **KEPT (WIDENED)** | Network Wire Serialization | `*((_DWORD *)pxContext + 6) = (unsigned int)(uintptr_t)&ComputerMenu_tComputerMenuResource.atQSpriteHilight[5];`<br>*Serialization packet payload write (integer IDs, ammo counts stored in QTask union slots for wire transmission).* |

### $f (1 sites)
| Line | Decision | Category | Code & Reason |
|---|---|---|---|
| 390 | **KEPT (WIDENED)** | Widened Cast (uintptr_t) | `v3 = (int)(uintptr_t)ctx->tIn.pxFireTypeParameters;`<br>*Widened with (uintptr_t); non-pointer payload, index, or safely coerced integer representation.* |

### $f (3 sites)
| Line | Decision | Category | Code & Reason |
|---|---|---|---|
| 11 | **KEPT (WIDENED)** | Network Wire Serialization | `*(_DWORD *)((char *)pxContext + 30) = (uint32_t)(uintptr_t)ptQTask[8].tQTaskRefList.ptTail;`<br>*Serialization packet payload write (integer IDs, ammo counts stored in QTask union slots for wire transmission).* |
| 12 | **KEPT (WIDENED)** | Network Wire Serialization | `*(_DWORD *)((char *)pxContext + 34) = (uint32_t)(uintptr_t)ptQTask[9].ptNext;`<br>*Serialization packet payload write (integer IDs, ammo counts stored in QTask union slots for wire transmission).* |
| 13 | **KEPT (WIDENED)** | Network Wire Serialization | `*(_DWORD *)((char *)pxContext + 38) = (uint32_t)(uintptr_t)ptQTask[9].tQTaskChildren.ptMiddle;`<br>*Serialization packet payload write (integer IDs, ammo counts stored in QTask union slots for wire transmission).* |

### $f (3 sites)
| Line | Decision | Category | Code & Reason |
|---|---|---|---|
| 195 | **KEPT** | Float/Vector Scratch Overlay | `LODWORD(igi2_frame.tForward.vZ) = (uint32_t)(uintptr_t)ptQTask[3].tQTaskRefList.ptTail;`<br>*Decompiler union scratch accessing 32-bit halves of temporary float64/vector; never read back as pointer.* |
| 197 | **KEPT** | Float/Vector Scratch Overlay | `LODWORD(igi2_frame.tForward.vY) = (uint32_t)(uintptr_t)ptTail;`<br>*Decompiler union scratch accessing 32-bit halves of temporary float64/vector; never read back as pointer.* |
| 201 | **KEPT** | Float/Vector Scratch Overlay | `LODWORD(igi2_frame.tForward.vX) = (uint32_t)(uintptr_t)ptQTask[3].ptPrev;`<br>*Decompiler union scratch accessing 32-bit halves of temporary float64/vector; never read back as pointer.* |

### $f (1 sites)
| Line | Decision | Category | Code & Reason |
|---|---|---|---|
| 900 | **KEPT (WIDENED)** | Widened Cast (uintptr_t) | `*(_DWORD *)((uintptr_t)v3 + 92) = (uint32_t)(uintptr_t)v2[35].pxObject;`<br>*Widened with (uintptr_t); non-pointer payload, index, or safely coerced integer representation.* |

### $f (1 sites)
| Line | Decision | Category | Code & Reason |
|---|---|---|---|
| 409 | **KEPT (WIDENED)** | Widened Cast (uintptr_t) | `switch ( (unsigned int)(uintptr_t)ptParent[16].tQTaskRefList.ptTail )`<br>*Widened with (uintptr_t); non-pointer payload, index, or safely coerced integer representation.* |

