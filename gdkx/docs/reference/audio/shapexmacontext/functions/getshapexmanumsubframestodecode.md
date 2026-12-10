---
author: M-Stahl
title: "GetShapeXmaNumSubframesToDecode"
description: "Gets the number of subframes to decode per pass."
kindex: GetShapeXmaNumSubframesToDecode
ms.topic: reference
edited: 06/27/2019
ms.date: '08/01/2022'
permissioned-type: private
---

# GetShapeXmaNumSubframesToDecode  

Gets the number of subframes to decode per pass.  

<a id="syntaxSection"></a>

## Syntax  

```cpp
UINT32 GetShapeXmaNumSubframesToDecode(  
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

Number of subframes to decode. Valid values are 1, 2, 4, and 8.  

<a id="remarksSection"></a>

## Remarks  

To set the number of subframes to decode during each pass, use [SetShapeXmaNumSubframesToDecode](./setshapexmanumsubframestodecode.md).  

To get the current number of subframes to skip, use [GetShapeXmaNumSubframesToSkip](./getshapexmanumsubframestoskip.md).  

For more information, see the [XMA](shape-overview.md#ID4EYD) section of [Overview of SHAPE](../features\console\audio\overviews/shape-overview.md).  

<a id="requirementsSection"></a>

## Requirements  

**Header:** shapexmacontext.h  

**Supported platforms:** Xbox One family consoles and Xbox Series consoles  

<a id="seealsoSection"></a>

## See also  

[ShapeXmaContext](../reference\audio\shapexmacontext/shapexmacontext_members.md)  
  



