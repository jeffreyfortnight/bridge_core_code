---
author: M-Stahl
title: "GetShapeXmaOutputBufferReadOffset"
description: "Gets the read offset of the output buffer."
kindex: GetShapeXmaOutputBufferReadOffset
ms.topic: reference
edited: 06/27/2019
ms.date: '08/01/2022'
permissioned-type: private
---

# GetShapeXmaOutputBufferReadOffset  

Gets the read offset of the output buffer.  

<a id="syntaxSection"></a>

## Syntax  
  
```cpp
UINT32 GetShapeXmaOutputBufferReadOffset(  
         const SHAPE_XMA_CONTEXT* context  
)  
```  
  
<a id="parametersSection"></a>

### Parameters  
  
*context* &nbsp;&nbsp;\_In\_  
Type: [SHAPE_XMA_CONTEXT](../structs/shape_xma_context.md)\*  
  
Pointer to a [SHAPE_XMA_CONTEXT](../structs/shape_xma_context.md) object.  

<a id="retvalSection"></a>

### Return value  

Type: UINT32
  
The offset, in bytes, from the beginning of the output buffer.  

<a id="remarksSection"></a>

## Remarks  

To set the read offset of the output buffer, use [SetShapeXmaOutputBufferReadOffset](./setshapexmaoutputbufferreadoffset.md). 

To get the write offset of the output buffer, use [GetShapeXmaOutputBufferWriteOffset](./getshapexmaoutputbufferwriteoffset.md). 

For more information, see the [XMA](shape-overview.md#ID4EYD) section of [Overview of SHAPE](../features\console\audio\overviews/shape-overview.md).  

<a id="requirementsSection"></a>

## Requirements  
  
**Header:** shapexmacontext.h
  
**Supported platforms:** Xbox One family consoles and Xbox Series consoles  
  
<a id="seealsoSection"></a>

## See also   

[ShapeXmaContext](../reference\audio\shapexmacontext/shapexmacontext_members.md)  
  



