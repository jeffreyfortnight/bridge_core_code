---
author: M-Stahl
title: "SHAPE_XMA_SAMPLE_RATE"
description: "Valid sample rates."
kindex: SHAPE_XMA_SAMPLE_RATE
ms.topic: reference
edited: 06/27/2019
ms.date: '08/01/2022'
permissioned-type: private
---

# SHAPE_XMA_SAMPLE_RATE  

Valid sample rates.  

<a id="syntaxSection"></a>

## Syntax  

```cpp
enum SHAPE_XMA_SAMPLE_RATE  
{  
    SHAPE_XMA_SAMPLE_RATE_24K,  
    SHAPE_XMA_SAMPLE_RATE_32K,  
    SHAPE_XMA_SAMPLE_RATE_44_1K,  
    SHAPE_XMA_SAMPLE_RATE_48K  
}  
```  

<a id="constantsSection"></a>

## Constants  

| Constant | Description |  
| --- | --- |  
| SHAPE_XMA_SAMPLE_RATE_24K | 24 KHz |  
| SHAPE_XMA_SAMPLE_RATE_32K | 32 KHz |  
| SHAPE_XMA_SAMPLE_RATE_44_1K | 44.1 KHz |  
| SHAPE_XMA_SAMPLE_RATE_48K | 48 KHz |  

<a id="remarksSection"></a>

## Remarks  

This enumeration is used in the [GetShapeXmaSampleRate](../functions/getshapexmasamplerate.md) and [SetShapeXmaSampleRate(SHAPE_XMA_CONTEXT\*, SHAPE_XMA_SAMPLE_RATE)](../functions/setshapexmasamplerate.md) functions. A value passed to the [SetShapeXmaSampleRate(SHAPE_XMA_CONTEXT\*, UINT32)](../functions/setshapexmasamplerate_2.md) function is converted to a member of this enumeration before being stored in the context.  

For more information, see the [XMA](shape-overview.md#ID4EYD) section of [Overview of SHAPE](../features\console\audio\overviews/shape-overview.md).  

<a id="requirementsSection"></a>

## Requirements  

**Header:** shapexmacontext.h  

**Supported platforms:** Xbox One family consoles and Xbox Series consoles  

<a id="seealsoSection"></a>

## See also  

[ShapeXmaContext](../reference\audio\shapexmacontext/shapexmacontext_members.md)  
  



