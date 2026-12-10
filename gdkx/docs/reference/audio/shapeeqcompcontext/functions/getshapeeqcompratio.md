---
author: M-Stahl
title: "GetShapeEqCompRatio"
description: "Gets the compression ratio."
kindex: GetShapeEqCompRatio
ms.topic: reference
edited: 06/27/2019
ms.date: '08/01/2022'
permissioned-type: private
---

# GetShapeEqCompRatio  

Gets the compression ratio.  

## Syntax  
  
```cpp
float GetShapeEqCompRatio(  
         const SHAPE_EQCOMP_CONTEXT* context  
)  
```  
  
### Parameters  
  
*context* &nbsp;&nbsp;\_In\_  
Type: [SHAPE_EQCOMP_CONTEXT*](../structs/shape_eqcomp_context.md)  
  
Pointer to a SHAPE_EQCOMP_CONTEXT object.
  
  
### Return value
Type: float
  
The compression ratio.  

## Remarks

The compressor alters the sound data according to the ratio of incoming level to outgoing level. The ratio determines how much attenuation should be done on the incoming signal when it exceeds the threshold. For example, at a ratio of 2:1, every 2 dB of level over the threshold results in 1 dB output from the compressor over the threshold level. With a ratio of 1:1, the compressor is essentially off. 

For more information, see [Equalization and compression](shape-overview.md#ID4ECF) in [Overview of SHAPE](../features\console\audio\overviews/shape-overview.md). 

## Requirements  
  
**Header:** shapeeqcompcontext.h
  
**Supported platforms:** Xbox One family consoles and Xbox Series consoles  
  
## See also  
[ShapeEqCompContext](../reference\audio\shapeeqcompcontext/shapeeqcompcontext_members.md)
  



