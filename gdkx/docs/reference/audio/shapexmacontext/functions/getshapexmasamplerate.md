---
author: M-Stahl
title: "GetShapeXmaSampleRate"
description: "Gets the sample rate."
kindex: GetShapeXmaSampleRate
ms.topic: reference
edited: 06/27/2019
ms.date: '08/01/2022'
permissioned-type: private
---

# GetShapeXmaSampleRate  

Gets the sample rate.  

<a id="syntaxSection"></a>

## Syntax  

```cpp
SHAPE_XMA_SAMPLE_RATE GetShapeXmaSampleRate(  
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

Type: [SHAPE_XMA_SAMPLE_RATE](../enums/shape_xma_sample_rate.md)  

A member of the [SHAPE_XMA_SAMPLE_RATE](../enums/shape_xma_sample_rate.md) enumeration.  

<a id="remarksSection"></a>

## Remarks  

To set the sample rate by using a member of the [SHAPE_XMA_SAMPLE_RATE](../enums/shape_xma_sample_rate.md) enumeration, use [SetShapeXmaSampleRate(SHAPE_XMA_CONTEXT\*, SHAPE_XMA_SAMPLE_RATE)](./setshapexmasamplerate_2.md).  

To set the sample rate by specifying an integer, use [SetShapeXmaSampleRate(SHAPE_XMA_CONTEXT\*, UINT32)](./setshapexmasamplerate_2.md).  

For more information, see the [XMA](shape-overview.md#ID4EYD) section of [Overview of SHAPE](../features\console\audio\overviews/shape-overview.md).  

<a id="requirementsSection"></a>

## Requirements  

**Header:** shapexmacontext.h  

**Supported platforms:** Xbox One family consoles and Xbox Series consoles  

<a id="seealsoSection"></a>

## See also  

[ShapeXmaContext](../reference\audio\shapexmacontext/shapexmacontext_members.md)  
  



