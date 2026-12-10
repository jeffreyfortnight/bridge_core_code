---
author: M-Stahl
title: "SetShapeEqCompRelease"
description: "Sets the compression release multiplier."
kindex: SetShapeEqCompRelease
ms.topic: reference
edited: 06/27/2019
ms.date: '08/01/2022'
permissioned-type: private
---

# SetShapeEqCompRelease  

Sets the compression release multiplier.  

## Syntax  
  
```cpp
HRESULT SetShapeEqCompRelease(  
         SHAPE_EQCOMP_CONTEXT* context,  
         float release  
)  
```  
  
### Parameters  
  
*context* &nbsp;&nbsp;\_Inout\_  
Type: [SHAPE_EQCOMP_CONTEXT*](../structs/shape_eqcomp_context.md)  
  
Pointer to a `SHAPE_EQCOMP_CONTEXT` object.  

*release* &nbsp;&nbsp;  
Type: float  
  
The release multiplier.  
  
### Return value
Type: HRESULT
  
HRESULT success or error code.   

## Remarks

Attack and release are specified in milliseconds, and correspond to how quickly the compressor should vary the output gain in response to the signal exceeding or falling below the threshold. These adjustments can be linear or log based. 

The desired output level is not achieved until the input has exceeded the threshold for the time specified by attack, and similarly returns to unity only after the input is under the threshold for the time specified by release.

For more information, see [Equalization and compression](shape-overview.md#ID4ECF) in [Overview of SHAPE](../features\console\audio\overviews/shape-overview.md). 
      
## Requirements  
  
**Header:** shapeeqcompcontext.h
  
**Supported platforms:** Xbox One family consoles and Xbox Series consoles  
  
## See also  
[ShapeEqCompContext](../reference\audio\shapeeqcompcontext/shapeeqcompcontext_members.md)  
  



