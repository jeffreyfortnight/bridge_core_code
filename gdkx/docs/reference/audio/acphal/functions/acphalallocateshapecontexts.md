---
author: M-Stahl
title: "AcpHalAllocateShapeContexts"
description: "Allocates context arrays for SHAPE and XMA."
kindex: AcpHalAllocateShapeContexts
ms.topic: reference
edited: 06/27/2019
ms.date: '08/01/2022'
permissioned-type: private
---

# AcpHalAllocateShapeContexts  

Allocates context arrays for the Scalable Hardware Audio Processing Engine (SHAPE) and Xbox Media Audio (XMA).   

## Syntax  
  
```cpp
HRESULT AcpHalAllocateShapeContexts(  
         SHAPE_CONTEXTS* contextArrays  
)  
```  
  
### Parameters  
  
*contextArrays* &nbsp;&nbsp;\_Inout\_  
Type: [SHAPE_CONTEXTS*](../structs/shape_contexts.md)  

On input, the context should contain the requested size of the context arrays. If the function succeeds, the context is populated with the allocated arrays. Refer to the [SHAPE_DMA_CONTEXT](../../shapedmacontext/structs/shape_dma_context.md), [SHAPE_EQCOMP_CONTEXT](../../shapeeqcompcontext/structs/shape_eqcomp_context.md), [SHAPE_FILTVOL_CONTEXT](../../shapefiltvolcontext/structs/shape_filtvol_context.md), [SHAPE_PCM_CONTEXT](../../shapepcmcontext/structs/shape_pcm_context.md), [SHAPE_SRC_CONTEXT](../../shapesrccontext/structs/shape_src_context.md), and [SHAPE_XMA_CONTEXT](../../shapexmacontext/structs/shape_xma_context.md) structures.  

### Return value
Type: HRESULT
  
If the method succeeds, it returns `S_OK`. If the method fails, it returns one of the following codes (partial list):

| Return code | Description |  
| --- | --- |
| E_INVALIDARG | One or more of the arguments are invalid. |
| E_OUTOFMEMORY | Memory allocation failed. |
| ACP_E_ALREADY_ALLOCATED | The context arrays are already allocated. |  
  
## Remarks  
  
Call this method to allocate contexts for an Audio Control Processor (ACP) client before calling [AcpHalCreate](./acphalcreate.md).

Unless there's a subsequent call to [AcpHalReleaseShapeContexts](./acphalreleaseshapecontexts.md), this method should be called only once.  

The number of Sample Rate Convertor (SRC) contexts must equal the sum of the number of pulse-code modulation (PCM) contexts and the number of XMA contexts.  
  
## Requirements  
  
**Header:** acphal.h  
  
**Library:** acphal.lib  

**Supported platforms:** Xbox One family consoles and Xbox Series consoles  
  
## See also  
[AcpHalReleaseShapeContexts](./acphalreleaseshapecontexts.md)  
[AcpHalCreate](./acphalcreate.md)  
[AcpHal](../reference\audio\acphal/acphal_members.md)  
  



