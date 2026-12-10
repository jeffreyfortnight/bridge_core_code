---
author: M-Stahl
title: "SetShapeXmaSampleRate(SHAPE_XMA_CONTEXT*, UINT32)"
description: "Sets the sample rate."
kindex: SetShapeXmaSampleRate
ms.topic: reference
edited: 06/27/2019
ms.date: '08/01/2022'
permissioned-type: private
---

# SetShapeXmaSampleRate(SHAPE_XMA_CONTEXT*, UINT32)  

Sets the sample rate.  

<a id="syntaxSection"></a>

## Syntax  

```cpp
HRESULT SetShapeXmaSampleRate(  
         SHAPE_XMA_CONTEXT* context,  
         UINT32 sampleRate  
)  
```  

<a id="parametersSection"></a>

### Parameters  

*context* &nbsp;&nbsp;\_Inout\_  
Type: [SHAPE_XMA_CONTEXT](../structs/shape_xma_context.md)\*  

Pointer to a [SHAPE_XMA_CONTEXT](../structs/shape_xma_context.md) object.  

*sampleRate* &nbsp;&nbsp;  
Type: UINT32  

The sample rate, in hertz.  

<a id="retvalSection"></a>

### Return value  

Type: HRESULT  

HRESULT success or error code.  

<a id="remarksSection"></a>

## Remarks  

The *sampleRate* parameter is converted to a member of the [SHAPE_XMA_SAMPLE_RATE](../enums/shape_xma_sample_rate.md) enumeration, as shown in the following table.  

| Value | Member |  
| --- | --- |  
| <= 24000 | SHAPE_XMA_SAMPLE_RATE_24K |  
| 24001-32000 | SHAPE_XMA_SAMPLE_RATE_32K |  
| 32001-44100 | SHAPE_XMA_SAMPLE_RATE_44_1K |  
| >= 44101 | SHAPE_XMA_SAMPLE_RATE_48K |  

To set the sample rate by using a member of the [SHAPE_XMA_SAMPLE_RATE](../enums/shape_xma_sample_rate.md) enumeration instead of an integer, use [SetShapeXmaSampleRate(SHAPE_XMA_CONTEXT\*, SHAPE_XMA_SAMPLE_RATE)](./setshapexmasamplerate_2.md).  

To get the current sample rate, use [GetShapeXmaSampleRate](./getshapexmasamplerate.md).  

For more information, see the [XMA](shape-overview.md#ID4EYD) section of [Overview of SHAPE](../features\console\audio\overviews/shape-overview.md).  

<a id="requirementsSection"></a>

## Requirements  

**Header:** shapexmacontext.h  

**Supported platforms:** Xbox One family consoles and Xbox Series consoles  

<a id="seealsoSection"></a>

## See also  

[ShapeXmaContext](../reference\audio\shapexmacontext/shapexmacontext_members.md)  
  



