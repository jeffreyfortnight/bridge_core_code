---
author: M-Stahl
title: "SetShapeXmaCurrentInputBuffer"
description: "Sets the current input buffer."
kindex: SetShapeXmaCurrentInputBuffer
ms.topic: reference
edited: 06/27/2019
ms.date: '08/01/2022'
permissioned-type: private
---

# SetShapeXmaCurrentInputBuffer  

Sets the current input buffer.  

<a id="syntaxSection"></a>

## Syntax  
  
```cpp
HRESULT SetShapeXmaCurrentInputBuffer(  
         SHAPE_XMA_CONTEXT* context,  
         UINT32 currentBuffer  
)  
```  
  
<a id="parametersSection"></a>

### Parameters  
  
*context* &nbsp;&nbsp;\_Inout\_  
Type: [SHAPE_XMA_CONTEXT](../structs/shape_xma_context.md)\*  
  
Pointer to a [SHAPE_XMA_CONTEXT](../structs/shape_xma_context.md) object.  

*currentBuffer* &nbsp;&nbsp;  
Type: UINT32  
  
The current input buffer. 0 specifies the left buffer, and 1 specifies the right buffer.  

<a id="retvalSection"></a>

### Return value  

Type: HRESULT
  
HRESULT success or error code.   

<a id="remarksSection"></a>

## Remarks  

To set the address of the left input buffer, use [SetShapeXmaInputBuffer0(SHAPE_XMA_CONTEXT\*, const void\*)](./setshapexmainputbuffer0size.md) or [SetShapeXmaInputBuffer0(SHAPE_XMA_CONTEXT\*, APU_ADDRESS)](./setshapexmainputbuffer0.md). To set the address of the right input buffer, use [SetShapeXmaInputBuffer1(SHAPE_XMA_CONTEXT\*, const void\*)](./setshapexmainputbuffer1.md) or [SetShapeXmaInputBuffer1(SHAPE_XMA_CONTEXT\*, APU_ADDRESS)](./setshapexmainputbuffer1.md). 

To get the current input buffer, use [GetShapeXmaCurrentInputBuffer](./getshapexmacurrentinputbuffer.md). 

For more information, see the [XMA](shape-overview.md#ID4EYD) section of [Overview of SHAPE](../features\console\audio\overviews/shape-overview.md). 

<a id="requirementsSection"></a>

## Requirements  
  
**Header:** shapexmacontext.h
  
**Supported platforms:** Xbox One family consoles and Xbox Series consoles  
  
<a id="seealsoSection"></a>

## See also  

[ShapeXmaContext](../reference\audio\shapexmacontext/shapexmacontext_members.md)  
  



