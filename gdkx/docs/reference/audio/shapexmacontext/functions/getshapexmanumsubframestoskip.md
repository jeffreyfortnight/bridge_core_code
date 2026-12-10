---
author: M-Stahl
title: "GetShapeXmaNumSubframesToSkip"
description: "Gets the number of subframes to skip."
kindex: GetShapeXmaNumSubframesToSkip
ms.topic: reference
edited: 06/27/2019
ms.date: '08/01/2022'
permissioned-type: private
---

# GetShapeXmaNumSubframesToSkip  

Gets the number of subframes to skip.  

<a id="syntaxSection"></a>

## Syntax  

```cpp
UINT32 GetShapeXmaNumSubframesToSkip(  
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

Number of subframes to skip. Valid values are 0 through 4.  

<a id="remarksSection"></a>

## Remarks  

To set the number of subframes to skip, use [SetShapeXmaNumSubframesToSkip](./setshapexmanumsubframestoskip.md).  

To get the current number of subframes to decode per pass, use [GetShapeXmaNumSubframesToDecode](./getshapexmanumsubframestodecode.md).  

For more information, see the [XMA](shape-overview.md#ID4EYD) section of [Overview of SHAPE](../features\console\audio\overviews/shape-overview.md).  

<a id="requirementsSection"></a>

## Requirements  

**Header:** shapexmacontext.h  

**Supported platforms:** Xbox One family consoles and Xbox Series consoles  

<a id="seealsoSection"></a>

## See also  

[ShapeXmaContext](../reference\audio\shapexmacontext/shapexmacontext_members.md)  
  



