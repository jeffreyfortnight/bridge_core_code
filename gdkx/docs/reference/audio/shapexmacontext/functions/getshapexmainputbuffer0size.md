---
author: M-Stahl
title: "GetShapeXmaInputBuffer0Size"
description: "Gets the size of the left input buffer."
kindex: GetShapeXmaInputBuffer0Size
ms.topic: reference
edited: 06/27/2019
ms.date: '08/01/2022'
permissioned-type: private
---

# GetShapeXmaInputBuffer0Size  

Gets the size of the left input buffer.  

<a id="syntaxSection"></a>

## Syntax  
  
```cpp
UINT32 GetShapeXmaInputBuffer0Size(  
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
  
The size of the left input buffer in bytes.  

<a id="remarksSection"></a>

## Remarks  

To get the size of the right input buffer, use [GetShapeXmaInputBuffer1Size](./getshapexmainputbuffer1.md). 

To set the size of the left input buffer, use [SetShapeXmaInputBuffer0Size](./setshapexmainputbuffer0size.md).  

For more information, see the [XMA](shape-overview.md#ID4EYD) section of [Overview of SHAPE](../features\console\audio\overviews/shape-overview.md). 

<a id="requirementsSection"></a>

## Requirements  
  
**Header:** shapexmacontext.h
  
**Supported platforms:** Xbox One family consoles and Xbox Series consoles  
  
<a id="seealsoSection"></a>

## See also  

[ShapeXmaContext](../reference\audio\shapexmacontext/shapexmacontext_members.md)  
  



