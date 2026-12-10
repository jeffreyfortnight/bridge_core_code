---
author: M-Stahl
title: "GetShapeXmaCurrentInputBuffer"
description: "Gets the current input buffer."
kindex: GetShapeXmaCurrentInputBuffer
ms.topic: reference
edited: 06/27/2019
ms.date: '08/01/2022'
permissioned-type: private
---

# GetShapeXmaCurrentInputBuffer  

Gets the current input buffer.  

<a id="syntaxSection"></a>

## Syntax  
  
```cpp
UINT32 GetShapeXmaCurrentInputBuffer(  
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
  
The current input buffer. 0 specifies the left buffer, and 1 specifies the right buffer. 

<a id="remarksSection"></a>

## Remarks  

To get a pointer to the left input buffer, use [GetShapeXmaInputBuffer0](./getshapexmainputbuffer0valid.md). To get a pointer to the right input buffer, use [GetShapeXmaInputBuffer1](./getshapexmainputbuffer1valid.md). 

To set the current input buffer, use [SetShapeXmaCurrentInputBuffer](./setshapexmacurrentinputbuffer.md). 

For more information, see the [XMA](shape-overview.md#ID4EYD) section of [Overview of SHAPE](../features\console\audio\overviews/shape-overview.md). 

<a id="requirementsSection"></a>

## Requirements  
  
**Header:** shapexmacontext.h
  
**Supported platforms:** Xbox One family consoles and Xbox Series consoles  
  
<a id="seealsoSection"></a>

## See also  

[ShapeXmaContext](../reference\audio\shapexmacontext/shapexmacontext_members.md)  
  



