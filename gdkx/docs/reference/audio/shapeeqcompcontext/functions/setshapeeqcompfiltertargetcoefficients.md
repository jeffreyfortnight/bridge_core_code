---
author: M-Stahl
title: "SetShapeEqCompFilterTargetCoefficients"
description: "Sets the target coefficients of an equalizer filter."
kindex: SetShapeEqCompFilterTargetCoefficients
ms.topic: reference
edited: 06/27/2019
ms.date: '08/01/2022'
permissioned-type: private
---

# SetShapeEqCompFilterTargetCoefficients  

Sets the target coefficients of an equalizer filter.  

## Syntax  
  
```cpp
HRESULT SetShapeEqCompFilterTargetCoefficients(  
         SHAPE_EQCOMP_CONTEXT* context,  
         SHAPE_EQCOMP_FILTER_INDEX filterIndex,  
         float a1,  
         float a2,  
         float b0,  
         float b1,  
         float b2  
)  
```  
  
### Parameters  
  
*context* &nbsp;&nbsp;\_Inout\_  
Type: [SHAPE_EQCOMP_CONTEXT*](../structs/shape_eqcomp_context.md)  
  
Pointer to a SHAPE_EQCOMP_CONTEXT structure.  

*filterIndex* &nbsp;&nbsp;  
Type: [SHAPE_EQCOMP_FILTER_INDEX](../enums/shape_eqcomp_filter_index.md)  
  
A member of the SHAPE_EQCOMP_FILTER_INDEX enumeration.  

*a1* &nbsp;&nbsp;  
Type: float  
  
Target coefficient a1 for the specified equalizer filter.  

*a2* &nbsp;&nbsp;  
Type: float  
  
Target coefficient a2 for the specified equalizer filter. 

*b0* &nbsp;&nbsp;  
Type: float  
  
Target coefficient b0 for the specified equalizer filter.  

*b1* &nbsp;&nbsp;  
Type: float  
  
Target coefficient b1 for the specified equalizer filter.  

*b2* &nbsp;&nbsp;  
Type: float  
  
Target coefficient b2 for the specified equalizer filter.  
  
### Return value
Type: HRESULT
  
HRESULT success or error code.  

## Remarks

The coefficients of each biquad filter (b0, b1, b2, a1, and a2) are stored as 24-bit integers. This allows for a coefficient range of up to ±7.998, which is suitable for providing coefficients for the types of filters allowed: a frequency range of 20 Hz to 18 kHz, and a gain range of -18 dB to 18 dB.

For more information, see [Equalization and compression](shape-overview.md#ID4ECF) in [Overview of SHAPE](../features\console\audio\overviews/shape-overview.md). 
 
## Requirements  
  
**Header:** shapeeqcompcontext.h
  
**Supported platforms:** Xbox One family consoles and Xbox Series consoles  
  
## See also  
[ShapeEqCompContext](../reference\audio\shapeeqcompcontext/shapeeqcompcontext_members.md)  
  



