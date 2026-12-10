---
author: M-Stahl
title: "GetShapeEqCompPeakMagnitude"
description: "Gets the peak magnitude."
kindex: GetShapeEqCompPeakMagnitude
ms.topic: reference
edited: 06/27/2019
ms.date: '08/01/2022'
permissioned-type: private
---

# GetShapeEqCompPeakMagnitude  

Gets the peak magnitude. 

## Syntax  
  
```cpp
float GetShapeEqCompPeakMagnitude(  
         const SHAPE_EQCOMP_CONTEXT* context  
)  
```  
  
### Parameters  
  
*context* &nbsp;&nbsp;\_In\_  
Type: [SHAPE_EQCOMP_CONTEXT*](../structs/shape_eqcomp_context.md)  
  
Pointer to a `SHAPE_EQCOMP_CONTEXT` object.  
  
### Return value 

Type: float
  
The peak magnitude.  

## Remarks 

Each hardware block maintains two four-bit numbers that represent the magnitude of the output of the hardware block. The magnitude is calculated by determining the peak output during the audio frame and by counting the leading zeros of the absolute value of the peak. One four-bit number is maintained with the persistent peak magnitude, and the other is reset by the hardware for every audio frame. 

For more information, see [Overflow, magnitude, and saturation](shape-overview.md#ID4ELAAC) in [Overview of SHAPE](../features\console\audio\overviews/shape-overview.md). 

## Requirements  
  
**Header:** shapeeqcompcontext.h
  
**Supported platforms:** Xbox One family consoles and Xbox Series consoles  
  
## See also  
[GetShapeEqCompMixBufferPeakMagnitude](./getshapeeqcompmixbufferpeakmagnitude.md)  
[ShapeEqCompContext](../reference\audio\shapeeqcompcontext/shapeeqcompcontext_members.md)  
  



