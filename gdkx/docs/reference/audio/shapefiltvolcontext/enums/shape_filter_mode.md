---
author: M-Stahl
title: "SHAPE_FILTER_MODE"
description: "Modes of the state variable filter."
kindex: SHAPE_FILTER_MODE
ms.topic: reference
edited: 06/27/2019
ms.date: '08/01/2022'
permissioned-type: private
---

# SHAPE_FILTER_MODE  

Modes of the state variable filter. 

## Syntax  
  
```cpp
enum SHAPE_FILTER_MODE    
{  
    SHAPE_FILTER_MODE_BYPASS,  
    SHAPE_FILTER_MODE_LOWPASS,  
    SHAPE_FILTER_MODE_BANDPASS,  
    SHAPE_FILTER_MODE_HIGHPASS  
}  
```  
  
## Constants  
  
| Constant | Description |
| --- | --- |
| SHAPE_FILTER_MODE_BYPASS | Bypass mode |  
| SHAPE_FILTER_MODE_LOWPASS | Low-pass mode |  
| SHAPE_FILTER_MODE_BANDPASS | Band-pass mode |  
| SHAPE_FILTER_MODE_HIGHPASS | High-pass mode |  

## Remarks

This enumeration is used in the [SHAPE_FILTVOL_CONTEXT](../structs/shape_filtvol_context.md) structure. It is also used by the [GetShapeFiltVolMode](../functions/getshapefiltvolmode.md) and [SetShapeFiltVolMode](../functions/setshapefiltvolmode.md) functions. 

For more information, see the [Filter/volume block (FLTVOL)](shape-overview.md#ID4EBH) section of [Overview of SHAPE](../features\console\audio\overviews/shape-overview.md). 
  
## Requirements  
  
**Header:** shapefiltvolcontext.h
  
**Supported platforms:** Xbox One family consoles and Xbox Series consoles  
  
## See also  
[ShapeFiltVolContext](../reference\audio\shapefiltvolcontext/shapefiltvolcontext_members.md)  
  



