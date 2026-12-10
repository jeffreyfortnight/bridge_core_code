---
author: M-Stahl
title: "GetShapeXmaInputBuffer1Valid"
description: "Gets the validity flag of the right input buffer."
kindex: GetShapeXmaInputBuffer1Valid
ms.topic: reference
edited: 06/27/2019
ms.date: '08/01/2022'
permissioned-type: private
---

# GetShapeXmaInputBuffer1Valid  

Gets the validity flag of the right input buffer.  

<a id="syntaxSection"></a>

## Syntax  
  
```cpp
bool GetShapeXmaInputBuffer1Valid(  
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

Type: bool
  
True if the right input buffer is valid.  

<a id="remarksSection"></a>

## Remarks  

To get the validity flag of the left input buffer, use [GetShapeXmaInputBuffer0Valid](./getshapexmainputbuffer0valid.md). 

To set the validity flag of the right input buffer, use [SetShapeXmaInputBuffer1Valid](./setshapexmainputbuffer1.md).  

For more information, see the [XMA](shape-overview.md#ID4EYD) section of [Overview of SHAPE](../features\console\audio\overviews/shape-overview.md). 

<a id="requirementsSection"></a>

## Requirements  
  
**Header:** shapexmacontext.h
  
**Supported platforms:** Xbox One family consoles and Xbox Series consoles  
  
<a id="seealsoSection"></a>

## See also  

[ShapeXmaContext](../reference\audio\shapexmacontext/shapexmacontext_members.md)  
  



