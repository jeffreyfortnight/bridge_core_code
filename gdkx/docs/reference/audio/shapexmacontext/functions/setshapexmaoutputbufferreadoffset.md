---
author: M-Stahl
title: "SetShapeXmaOutputBufferReadOffset"
description: "Sets the read offset of the output buffer."
kindex: SetShapeXmaOutputBufferReadOffset
ms.topic: reference
edited: 06/27/2019
ms.date: '08/01/2022'
permissioned-type: private
---

# SetShapeXmaOutputBufferReadOffset  

Sets the read offset of the output buffer.  

<a id="syntaxSection"></a>

## Syntax  
  
```cpp
HRESULT SetShapeXmaOutputBufferReadOffset(  
         SHAPE_XMA_CONTEXT* context,  
         UINT32 offset  
)  
```  
  
<a id="parametersSection"></a>

### Parameters  
  
*context* &nbsp;&nbsp;\_Inout\_  
Type: [SHAPE_XMA_CONTEXT](../structs/shape_xma_context.md)\*  
  
Pointer to a [SHAPE_XMA_CONTEXT](../structs/shape_xma_context.md) object.  

*offset* &nbsp;&nbsp;  
Type: UINT32  
  
The offset, in bytes, from the beginning of the output buffer. Must be a multiple of 256.  

<a id="retvalSection"></a>

### Return value  

Type: HRESULT
  
HRESULT success or error code.
  
<a id="remarksSection"></a>

## Remarks  

To get the read offset of the output buffer, use [GetShapeXmaOutputBufferReadOffset](./getshapexmaoutputbuffer.md). 

To set the read offset of the current input buffer, use [SetShapeXmaInputBufferReadOffset](./setshapexmainputbufferreadoffset.md).  

For more information, see the [XMA](shape-overview.md#ID4EYD) section of [Overview of SHAPE](../features\console\audio\overviews/shape-overview.md).  

<a id="requirementsSection"></a>

## Requirements  
  
**Header:** shapexmacontext.h
  
**Supported platforms:** Xbox One family consoles and Xbox Series consoles  
  
<a id="seealsoSection"></a>

## See also   

[ShapeXmaContext](../reference\audio\shapexmacontext/shapexmacontext_members.md)  
  



