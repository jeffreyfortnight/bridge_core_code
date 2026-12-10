---
author: M-Stahl
title: "SetShapeEqCompGainTarget"
description: "Sets the target for the output (makeup) gain of the compressor."
kindex: SetShapeEqCompGainTarget
ms.topic: reference
edited: 06/27/2019
ms.date: '08/01/2022'
permissioned-type: private
---

# SetShapeEqCompGainTarget  

Sets the target for the output (makeup) gain of the compressor.  

## Syntax  
  
```cpp
HRESULT SetShapeEqCompGainTarget(  
         SHAPE_EQCOMP_CONTEXT* context,  
         float gainTarget  
)  
```  
  
### Parameters 
  
*context* &nbsp;&nbsp;\_Inout\_ 
Type: [SHAPE_EQCOMP_CONTEXT*](../structs/shape_eqcomp_context.md) 
  
Pointer to a `SHAPE_EQCOMP_CONTEXT` object. 

*gainTarget* &nbsp;&nbsp; 
Type: float 
  
The gain target. 
  
### Return value 

Type: HRESULT
  
HRESULT success or error code.  

## Remarks 

The compressor limits the dynamic range of the signal by monitoring the level of input and creating a dynamic gain value. The compressor then uses the gain value as a multiplier of the signal, scaling it appropriately, according to the current level of the input signal. In other words, the compressor is an automatic volume control that is constantly monitoring the input signal and adjusting itself. 

For more information, see [Equalization and compression](shape-overview.md#ID4ECF) in [Overview of SHAPE](../features\console\audio\overviews/shape-overview.md). 
  
## Requirements  
  
**Header:** shapeeqcompcontext.h
  
**Supported platforms:** Xbox One family consoles and Xbox Series consoles  
  
## See also 
[GetShapeEqCompGainTarget](./getshapeeqcompgain.md)  
[ShapeEqCompContext](../reference\audio\shapeeqcompcontext/shapeeqcompcontext_members.md)  
  



