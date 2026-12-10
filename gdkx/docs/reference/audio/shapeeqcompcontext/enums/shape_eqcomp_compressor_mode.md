---
author: M-Stahl
title: "SHAPE_EQCOMP_COMPRESSOR_MODE"
description: "Compressor modes."
kindex: SHAPE_EQCOMP_COMPRESSOR_MODE
ms.topic: reference
edited: 06/27/2019
ms.date: '08/01/2022'
permissioned-type: private
---

# SHAPE_EQCOMP_COMPRESSOR_MODE  

Compressor modes.   

## Syntax  
  
```cpp
enum SHAPE_EQCOMP_COMPRESSOR_MODE    
{  
    SHAPE_EQCOMP_COMPRESSOR_MODE_PEAK,  
    SHAPE_EQCOMP_COMPRESSOR_MODE_RUNNING_AVERAGE  
}  
```  
  
## Constants  
  
| Constant | Description |
| --- | --- |
| SHAPE_EQCOMP_COMPRESSOR_MODE_PEAK | In Peak detection mode, the input signal is presented directly to the comparator, such that each individual audio sample is compared with the threshold. |  
| SHAPE_EQCOMP_COMPRESSOR_MODE_RUNNING_AVERAGE | In Running Average detection mode, an approximation of the RMS level of the input signal is presented to the comparator. |  
  
## Remarks

This enumeration is used in the [SHAPE_EQCOMP_CONTEXT](../structs/shape_eqcomp_context.md) structure. It is also used by the [SetShapeEqCompCompressorMode](../functions/setshapeeqcompcompressormode.md) and [GetShapeEqCompCompressorMode](../functions/getshapeeqcompcompressormode.md) functions.

For more information, see [Equalization and compression](shape-overview.md#ID4ECF) in [Overview of SHAPE](../features\console\audio\overviews/shape-overview.md). 

## Requirements  
  
**Header:** shapeeqcompcontext.h
  
**Supported platforms:** Xbox One family consoles and Xbox Series consoles  
  
## See also  
[ShapeEqCompContext](../reference\audio\shapeeqcompcontext/shapeeqcompcontext_members.md)  
  



