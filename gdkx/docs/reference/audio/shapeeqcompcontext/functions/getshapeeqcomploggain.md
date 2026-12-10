---
author: M-Stahl
title: "GetShapeEqCompLogGain"
description: "Gets the log gain mode of the compressor."
kindex: GetShapeEqCompLogGain
ms.topic: reference
edited: 06/27/2019
ms.date: '08/01/2022'
permissioned-type: private
---

# GetShapeEqCompLogGain  

Gets the log gain mode of the compressor. 

## Syntax  
  
```cpp
SHAPE_EQCOMP_LOG_GAIN GetShapeEqCompLogGain(  
         const SHAPE_EQCOMP_CONTEXT* context  
)  
```  
  
### Parameters  
  
*context* &nbsp;&nbsp;\_In\_  
Type: [SHAPE_EQCOMP_CONTEXT*](../structs/shape_eqcomp_context.md)  
  
Pointer to a `SHAPE_EQCOMP_CONTEXT` object.
  
### Return value 

Type: [SHAPE_EQCOMP_LOG_GAIN](../enums/shape_eqcomp_log_gain.md) 
  
A member of the `SHAPE_EQCOMP_LOG_GAIN` enumeration. 
  
## Remarks 

The attack and release values specify how quickly the compressor is to vary the output gain in response to a signal that exceeds the threshold or falls below it. These adjustments can be linear or log based. 

For more information, see [Equalization and compression](shape-overview.md#ID4ECF) in [Overview of SHAPE](../features\console\audio\overviews/shape-overview.md). 

## Requirements  
  
**Header:** shapeeqcompcontext.h
  
**Supported platforms:** Xbox One family consoles and Xbox Series consoles  
  
## See also  
[SetShapeEqCompLogGain](./setshapeeqcomploggain.md)  
[SHAPE_EQCOMP_LOG_GAIN](../enums/shape_eqcomp_log_gain.md)  
[ShapeEqCompContext](../reference\audio\shapeeqcompcontext/shapeeqcompcontext_members.md)  
  



