---
author: M-Stahl
title: "GetShapeEqCompInternalSaturate"
description: "Gets the internal saturation flag."
kindex: GetShapeEqCompInternalSaturate
ms.topic: reference
edited: 06/27/2019
ms.date: '08/01/2022'
permissioned-type: private
---

# GetShapeEqCompInternalSaturate  

Gets the internal saturation flag.   

## Syntax  
  
```cpp
bool GetShapeEqCompInternalSaturate(  
         const SHAPE_EQCOMP_CONTEXT* context  
)  
```  
  
### Parameters  
  
*context* &nbsp;&nbsp;\_In\_  
Type: [SHAPE_EQCOMP_CONTEXT*](../structs/shape_eqcomp_context.md)  
  
Pointer to a `SHAPE_EQCOMP_CONTEXT` object.
  
  
### Return value 

Type: bool
  
The internal saturation flag. True if saturated.  

## Remarks 

In a title audio engine, managing headroom can be very difficult. For this reason, each Scalable Hardware Audio Processing Engine (SHAPE) block maintains the state associated with signal overhead and gain. Each block other than the Sample Rate Convertor (SRC) maintains a flag that indicates whether internal saturation occurred during processing. 

For more information, see [Overflow, magnitude, and saturation](shape-overview.md#ID4ELAAC) in [Overview of SHAPE](../features\console\audio\overviews/shape-overview.md). 

## Requirements  
  
**Header:** shapeeqcompcontext.h
  
**Supported platforms:** Xbox One family consoles and Xbox Series consoles  
  
## See also  
[GetShapeEqCompPeakMagnitude](./getshapeeqcomppeakmagnitude.md)  
[GetShapeEqCompMixBufferPeakMagnitude](./getshapeeqcompmixbufferpeakmagnitude.md)  
[ShapeEqCompContext](../reference\audio\shapeeqcompcontext/shapeeqcompcontext_members.md)  
  



