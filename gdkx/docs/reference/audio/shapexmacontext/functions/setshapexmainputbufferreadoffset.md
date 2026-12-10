---
author: M-Stahl
title: "SetShapeXmaInputBufferReadOffset"
description: "Sets the read offset of the current input buffer."
kindex: SetShapeXmaInputBufferReadOffset
ms.topic: reference
edited: 06/27/2019
ms.date: '08/01/2022'
permissioned-type: private
---

# SetShapeXmaInputBufferReadOffset  

Sets the read offset of the current input buffer.  

<a id="syntaxSection"></a>

## Syntax  
  
```cpp
HRESULT SetShapeXmaInputBufferReadOffset(  
         SHAPE_XMA_CONTEXT* context,  
         UINT32 offsetInBits  
)  
```  
  
<a id="parametersSection"></a>

### Parameters  
  
*context* &nbsp;&nbsp;\_Inout\_  
Type: [SHAPE_XMA_CONTEXT](../structs/shape_xma_context.md)\*  
  
Pointer to a [SHAPE_XMA_CONTEXT](../structs/shape_xma_context.md) object.  

*offsetInBits* &nbsp;&nbsp;  
Type: UINT32  
  
The offset, in bits, from the beginning of the input buffer.  

<a id="retvalSection"></a>

### Return value  

Type: HRESULT
  
HRESULT success or error code.  
  
<a id="remarksSection"></a>

## Remarks  
  
For the hardware XMA decoder, the read offset for XMA contexts should normally be initialized to 32, or 32 plus some multiple of 2048 bytes. 
To get the current input buffer, use [GetShapeXmaCurrentInputBuffer](./getshapexmacurrentinputbuffer.md).  

To get the read offset of the current input buffer, use [GetShapeXmaInputBufferReadOffset](./getshapexmainputbufferreadoffset.md).  

For more information, see the [XMA](shape-overview.md#ID4EYD) section of [Overview of SHAPE](../features\console\audio\overviews/shape-overview.md).  
  
<a id="requirementsSection"></a>

## Requirements  
  
**Header:** shapexmacontext.h
  
**Supported platforms:** Xbox One family consoles and Xbox Series consoles  
  
<a id="seealsoSection"></a>

## See also   

[ShapeXmaContext](../reference\audio\shapexmacontext/shapexmacontext_members.md)  
  



