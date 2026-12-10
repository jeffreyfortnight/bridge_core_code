---
author: M-Stahl
title: "SHAPE_CONTEXTS"
description: "SHAPE context data."
kindex: SHAPE_CONTEXTS
ms.topic: reference
edited: 06/27/2019
ms.date: '08/01/2022'
permissioned-type: private
---

# SHAPE_CONTEXTS  

Context data for the Scalable Hardware Audio Processing Engine (SHAPE).   

## Syntax  
  
```cpp
typedef struct SHAPE_CONTEXTS {  
    UINT32 numSrcContexts;  
    UINT32 numEqCompContexts;  
    UINT32 numFiltVolContexts;  
    UINT32 numDmaContexts;  
    UINT32 numXmaContexts;  
    UINT32 numPcmContexts;  
    SHAPE_SRC_CONTEXT* srcContextArray;  
    SHAPE_EQCOMP_CONTEXT* eqCompContextArray;  
    SHAPE_FILTVOL_CONTEXT* filtVolContextArray;  
    SHAPE_DMA_CONTEXT* dmaContextArray;  
    SHAPE_XMA_CONTEXT* xmaContextArray;  
    SHAPE_PCM_CONTEXT* pcmContextArray;  
    APU_ADDRESS apuSrcContextArray;  
    APU_ADDRESS apuEqCompContextArray;  
    APU_ADDRESS apuFiltVolContextArray;  
    APU_ADDRESS apuDmaContextArray;  
    APU_ADDRESS apuXmaContextArray;  
    APU_ADDRESS apuPcmContextArray;  
} SHAPE_CONTEXTS  
```
  
### Members  
  
*numSrcContexts*  
Type: UINT32  
  
Number of Sample Rate Convertor (SCR) contexts to allocate.  
  
*numEqCompContexts*  
Type: UINT32  
  
Number of EQ/Comp contexts to allocate.  
  
*numFiltVolContexts*  
Type: UINT32  
  
Number of Filter/Volume contexts to allocate.  
  
*numDmaContexts*  
Type: UINT32  
  
Number of Direct Memory Access (DMA) contexts to allocate.  
  
*numXmaContexts*  
Type: UINT32  
  
Number of Xbox Media Audio (XMA) contexts to allocate.  
  
*numPcmContexts*  
Type: UINT32  
  
Number of pulse-code modulation (PCM) contexts to allocate.  
  
*srcContextArray*  
Type: SHAPE_SRC_CONTEXT*  
  
SRC context array.  
  
*eqCompContextArray*  
Type: SHAPE_EQCOMP_CONTEXT*  
  
EQ/Comp context array.  
  
*filtVolContextArray*  
Type: SHAPE_FILTVOL_CONTEXT*  
  
Filter/Volume context array.  
  
*dmaContextArray*  
Type: SHAPE_DMA_CONTEXT*  
  
DMA context array.  
  
*xmaContextArray*  
Type: SHAPE_XMA_CONTEXT*  
  
XMA context array.  
  
*pcmContextArray*  
Type: SHAPE_PCM_CONTEXT*  
  
PCM context array.  
  
*apuSrcContextArray*  
Type: APU_ADDRESS  
  
Physical address of the SRC context array.  
  
*apuEqCompContextArray*  
Type: APU_ADDRESS  
  
Physical address of the EQ/Comp context array.  
  
*apuFiltVolContextArray*  
Type: APU_ADDRESS  
  
Physical address of the Filter/Volume context array.  
  
*apuDmaContextArray*  
Type: APU_ADDRESS  
  
Physical address of the DMA context array.  
  
*apuXmaContextArray*  
Type: APU_ADDRESS  
  
Physical address of the XMA context array.  
  
*apuPcmContextArray*  
Type: APU_ADDRESS  
  
Physical address of the PCM context array.  
  
## Remarks  
  
This structure is used by the [AcpHalAllocateShapeContexts](../functions/acphalallocateshapecontexts.md) function. The structure specifies sizes of new context arrays and contains allocated arrays returned by the function.

Refer to the following structures: 

* [SHAPE_DMA_CONTEXT](../../shapedmacontext/structs/shape_dma_context.md)
* [SHAPE_EQCOMP_CONTEXT](../../shapeeqcompcontext/structs/shape_eqcomp_context.md)
* [SHAPE_FILTVOL_CONTEXT](../../shapefiltvolcontext/structs/shape_filtvol_context.md)
* [SHAPE_PCM_CONTEXT](../../shapepcmcontext/structs/shape_pcm_context.md)
* [SHAPE_SRC_CONTEXT](../../shapesrccontext/structs/shape_src_context.md)
* [SHAPE_XMA_CONTEXT](../../shapexmacontext/structs/shape_xma_context.md)

## Requirements  
  
**Header:** acphal.h
  
**Supported platforms:** Xbox One family consoles and Xbox Series consoles  
  
## See also  
[AcpHalAllocateShapeContexts](../functions/acphalallocateshapecontexts.md)  
[AcpHal](../reference\audio\acphal/acphal_members.md)  
  


