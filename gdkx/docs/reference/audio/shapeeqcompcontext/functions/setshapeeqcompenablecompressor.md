---
author: M-Stahl
title: "SetShapeEqCompEnableCompressor"
description: "Sets the state of the compressor flag."
kindex: SetShapeEqCompEnableCompressor
ms.topic: reference
edited: 06/27/2019
ms.date: '08/01/2022'
permissioned-type: private
---

# SetShapeEqCompEnableCompressor  

Sets the state of the compressor flag.  

## Syntax  
  
```cpp
HRESULT SetShapeEqCompEnableCompressor(  
         SHAPE_EQCOMP_CONTEXT* context,  
         bool enable  
)  
```  
  
### Parameters  
  
*context* &nbsp;&nbsp;\_Inout\_  
Type: [SHAPE_EQCOMP_CONTEXT*](../structs/shape_eqcomp_context.md)  
  
Pointer to a SHAPE_EQCOMP_CONTEXT object.  

*enable* &nbsp;&nbsp;  
Type: bool  
  
True to enable the compressor portion of the equalizer/compressor-expander block.  
  
### Return value
Type: HRESULT
  
HRESULT success or error code.  

## Remarks

The compressor limits the dynamic range of the signal by monitoring the level of input and creating a dynamic gain value. The compressor then uses the gain value as a multiplier of the signal, scaling it according to the current level of the input signal. In other words, the compressor is an automatic volume control that constantly monitors the input signal and adjusts itself.

For more information, see [Equalization and compression](shape-overview.md#ID4ECF) in [Overview of SHAPE](../features\console\audio\overviews/shape-overview.md). 
  
## Requirements  
  
**Header:** shapeeqcompcontext.h
  
**Supported platforms:** Xbox One family consoles and Xbox Series consoles  
  
## See also  
[ShapeEqCompContext](../reference\audio\shapeeqcompcontext/shapeeqcompcontext_members.md)  
  



