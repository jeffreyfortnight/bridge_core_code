---
author: M-Stahl
title: "SHAPE_EQCOMP_LOG_GAIN"
description: "Compressor gain modes."
kindex: SHAPE_EQCOMP_LOG_GAIN
ms.topic: reference
edited: 06/27/2019
ms.date: '08/01/2022'
permissioned-type: private
---

# SHAPE_EQCOMP_LOG_GAIN  

Compressor gain modes. 

## Syntax  
  
```cpp
enum SHAPE_EQCOMP_LOG_GAIN    
{  
    SHAPE_EQCOMP_LOG_GAIN_NORMAL,  
    SHAPE_EQCOMP_LOG_GAIN_LOG  
}  
```  
  
## Constants  
  
| Constant | Description |
| --- | --- |
| SHAPE_EQCOMP_LOG_GAIN_NORMAL | Normal mode. |  
| SHAPE_EQCOMP_LOG_GAIN_LOG | Log gain mode. |  

## Remarks 

This enumeration is used in the [GetShapeEqCompLogGain](../functions/getshapeeqcomploggain.md) and [SetShapeEqCompLogGain](../functions/setshapeeqcomploggain.md) functions. 

The attack and release values specify how quickly the compressor is to vary the output gain in response to a signal that exceeds the threshold or falls below it. These adjustments can be linear (`SHAPE_EQCOMP_LOG_GAIN_NORMAL`) or log based (`SHAPE_EQCOMP_LOG_GAIN_LOG`). 

For more information, see [Equalization and compression](shape-overview.md#ID4ECF) in [Overview of SHAPE](../features\console\audio\overviews/shape-overview.md). 
  
## Requirements  
  
**Header:** shapeeqcompcontext.h
  
**Supported platforms:** Xbox One family consoles and Xbox Series consoles  
  
## See also  
[ShapeEqCompContext](../reference\audio\shapeeqcompcontext/shapeeqcompcontext_members.md)  
  



