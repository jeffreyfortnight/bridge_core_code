---
author: M-Stahl
title: "GetShapeXmaInputBuffer0"
description: "Gets the address of the left input buffer."
kindex: GetShapeXmaInputBuffer0
ms.topic: reference
edited: 06/27/2019
ms.date: '08/01/2022'
permissioned-type: private
---

# GetShapeXmaInputBuffer0  

Gets the address of the left input buffer.  

<a id="syntaxSection"></a>

## Syntax  
  
```cpp
void* GetShapeXmaInputBuffer0(  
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

Type: void*  
  
Pointer to the left input buffer. 
 
<a id="remarksSection"></a>

## Remarks  

To get the address of the right input buffer, use [GetShapeXmaInputBuffer1](./getshapexmainputbuffer1valid.md). 

To set the address of the left input buffer, use [SetShapeXmaInputBuffer0(SHAPE_XMA_CONTEXT\*, const void\*)](./setshapexmainputbuffer0size.md) or [SetShapeXmaInputBuffer0(SHAPE_XMA_CONTEXT\*, APU_ADDRESS)](./setshapexmainputbuffer0.md).  

For more information, see the [XMA](shape-overview.md#ID4EYD) section of [Overview of SHAPE](../features\console\audio\overviews/shape-overview.md). 
  
<a id="requirementsSection"></a>

## Requirements  
  
**Header:** shapexmacontext.h
  
**Supported platforms:** Xbox One family consoles and Xbox Series consoles  
  
<a id="seealsoSection"></a>

## See also  

[ShapeXmaContext](../reference\audio\shapexmacontext/shapexmacontext_members.md)  
  



