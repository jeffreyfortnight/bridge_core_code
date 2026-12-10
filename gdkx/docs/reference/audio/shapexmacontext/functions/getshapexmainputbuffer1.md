---
author: M-Stahl
title: "GetShapeXmaInputBuffer1"
description: "Gets the address of the right input buffer."
kindex: GetShapeXmaInputBuffer1
ms.topic: reference
edited: 06/27/2019
ms.date: '08/01/2022'
permissioned-type: private
---

# GetShapeXmaInputBuffer1  

Gets the address of the right input buffer.  

<a id="syntaxSection"></a>

## Syntax  
  
```cpp
void* GetShapeXmaInputBuffer1(  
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
  
Pointer to the right input buffer.  

<a id="remarksSection"></a>

## Remarks  

To get the address of the left input buffer, use [GetShapeXmaInputBuffer0](./getshapexmainputbuffer0valid.md). 

To set the address of the right input buffer, use [SetShapeXmaInputBuffer1(SHAPE_XMA_CONTEXT\*, const void\*)](./setshapexmainputbuffer1.md) or [SetShapeXmaInputBuffer1(SHAPE_XMA_CONTEXT\*, APU_ADDRESS)](./setshapexmainputbuffer1.md).  

For more information, see the [XMA](shape-overview.md#ID4EYD) section of [Overview of SHAPE](../features\console\audio\overviews/shape-overview.md). 
  
<a id="requirementsSection"></a>

## Requirements  
  
**Header:** shapexmacontext.h
  
**Supported platforms:** Xbox One family consoles and Xbox Series consoles  
  
<a id="seealsoSection"></a>

## See also  

[ShapeXmaContext](../reference\audio\shapexmacontext/shapexmacontext_members.md)  
  



