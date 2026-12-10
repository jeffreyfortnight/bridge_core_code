---
author: M-Stahl
title: "GetShapeEqCompThreshold"
description: "Gets the compression threshold."
kindex: GetShapeEqCompThreshold
ms.topic: reference
edited: 06/27/2019
ms.date: '08/01/2022'
permissioned-type: private
---

# GetShapeEqCompThreshold  

Gets the compression threshold.  

## Syntax  
  
```cpp
float GetShapeEqCompThreshold(  
         const SHAPE_EQCOMP_CONTEXT* context  
)  
```  
  
### Parameters  
  
*context* &nbsp;&nbsp;\_In\_  
Type: [SHAPE_EQCOMP_CONTEXT*](../structs/shape_eqcomp_context.md)  
  
Pointer to a `SHAPE_EQCOMP_CONTEXT` object. 
  
### Return value

Type: float
  
The compression threshold value.  

## Remarks 

The compressor acts only on signals that exceed a specific threshold; signals under the threshold pass through unaltered. 

The compressor alters the sound data according to a parameter that specifies the ratio of incoming level to outgoing level. The ratio represents the extent of attenuation to be performed on the incoming signal if it exceeds the threshold. (If the compressor/expander mode is set to `SHAPE_EQCOMP_EXPAND_MODE_EXPANDER`, the behavior is reversed. The expander acts on signals below a specific threshold; signals above the threshold pass through unaltered.) 

For more information, see [Equalization and compression](shape-overview.md#ID4ECF) in [Overview of SHAPE](../features\console\audio\overviews/shape-overview.md). 

## Requirements  
  
**Header:** shapeeqcompcontext.h
  
**Supported platforms:** Xbox One family consoles and Xbox Series consoles  
  
## See also  
[SetShapeEqCompThreshold](./setshapeeqcompthreshold.md)  
[ShapeEqCompContext](../reference\audio\shapeeqcompcontext/shapeeqcompcontext_members.md)  
  



