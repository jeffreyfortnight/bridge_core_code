---
author: M-Stahl
title: "SetShapeXmaNumSubframesToDecode"
description: "Sets the number of subframes to decode per pass."
kindex: SetShapeXmaNumSubframesToDecode
ms.topic: reference
edited: 06/27/2019
ms.date: '08/01/2022'
permissioned-type: private
---

# SetShapeXmaNumSubframesToDecode  

Sets the number of subframes to decode per pass.  

<a id="syntaxSection"></a>

## Syntax  

```cpp
HRESULT SetShapeXmaNumSubframesToDecode(  
         SHAPE_XMA_CONTEXT* context,  
         UINT32 numSubframes  
)  
```  

<a id="parametersSection"></a>

### Parameters  

*context* &nbsp;&nbsp;\_Inout\_  
Type: [SHAPE_XMA_CONTEXT](../structs/shape_xma_context.md)\*  

Pointer to a [SHAPE_XMA_CONTEXT](../structs/shape_xma_context.md) object.  

*numSubframes* &nbsp;&nbsp;  
Type: UINT32  

Number of subframes to decode. Valid values are 1, 2, 4, and 8.  

<a id="retvalSection"></a>

### Return value  

Type: HRESULT  

HRESULT success or error code.  

<a id="remarksSection"></a>

## Remarks  

To get the current number of subframes to decode during each pass, use [GetShapeXmaNumSubframesToDecode](./getshapexmanumsubframestodecode.md).  

To set the number of subframes to skip, use [SetShapeXmaNumSubframesToSkip](./setshapexmanumsubframestoskip.md).  

For more information, see the [XMA](shape-overview.md#ID4EYD) section of [Overview of SHAPE](../features\console\audio\overviews/shape-overview.md).  

<a id="requirementsSection"></a>

## Requirements  

**Header:** shapexmacontext.h  

**Supported platforms:** Xbox One family consoles and Xbox Series consoles  

<a id="seealsoSection"></a>

## See also  

[ShapeXmaContext](../reference\audio\shapexmacontext/shapexmacontext_members.md)  
  



