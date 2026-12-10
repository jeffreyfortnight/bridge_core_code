---
author: M-Stahl
title: "SetShapeXmaOverlapAddBuffer(SHAPE_XMA_CONTEXT*, void*)"
description: "Sets the address of the overlap-add buffer."
kindex: SetShapeXmaOverlapAddBuffer
ms.topic: reference
edited: 06/27/2019
ms.date: '08/01/2022'
permissioned-type: private
---

# SetShapeXmaOverlapAddBuffer(SHAPE_XMA_CONTEXT*, void*)  

Sets the address of the overlap-add buffer.  

<a id="syntaxSection"></a>

## Syntax  

```cpp
HRESULT SetShapeXmaOverlapAddBuffer(  
         SHAPE_XMA_CONTEXT* context,  
         void* buffer  
)  
```  

<a id="parametersSection"></a>

### Parameters  

*context* &nbsp;&nbsp;\_Inout\_  
Type: [SHAPE_XMA_CONTEXT](../structs/shape_xma_context.md)\*  

Pointer to a [SHAPE_XMA_CONTEXT](../structs/shape_xma_context.md) object.  

*buffer* &nbsp;&nbsp;\_In\_  
Type: void*  

Pointer to the overlap-add buffer. Must be 128-byte aligned.  

<a id="retvalSection"></a>

### Return value  

Type: HRESULT  

HRESULT success or error code.  

<a id="remarksSection"></a>

## Remarks  

The size of the overlap-add buffer must be 256 bytes for mono or 512 bytes for stereo.  

To set the address of the overlap-add buffer by using a physical address, use [SetShapeXmaOverlapAddBuffer(SHAPE_XMA_CONTEXT\*, APU_ADDRESS)](./setshapexmaoverlapaddbuffer.md).  

To get the current size of the overlap-add buffer, use [GetShapeXmaOverlapAddBuffer](./getshapexmaoverlapaddbuffer.md).  

For more information, see the [XMA](shape-overview.md#ID4EYD) section of [Overview of SHAPE](../features\console\audio\overviews/shape-overview.md).  

<a id="requirementsSection"></a>

## Requirements  

**Header:** shapexmacontext.h  

**Supported platforms:** Xbox One family consoles and Xbox Series consoles  

<a id="seealsoSection"></a>

## See also  

[ShapeXmaContext](../reference\audio\shapexmacontext/shapexmacontext_members.md)  
  



