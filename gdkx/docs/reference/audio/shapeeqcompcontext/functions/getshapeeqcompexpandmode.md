---
author: M-Stahl
title: "GetShapeEqCompExpandMode"
description: "Gets the compression/expansion mode."
kindex: GetShapeEqCompExpandMode
ms.topic: reference
edited: 06/27/2019
ms.date: '08/01/2022'
permissioned-type: private
---

# GetShapeEqCompExpandMode  

Gets the compression/expansion mode. 

## Syntax  
  
```cpp
SHAPE_EQCOMP_EXPAND_MODE GetShapeEqCompExpandMode(  
         const SHAPE_EQCOMP_CONTEXT* context  
)  
```  
  
### Parameters  
  
*context* &nbsp;&nbsp;\_In\_  
Type: [SHAPE_EQCOMP_CONTEXT*](../structs/shape_eqcomp_context.md)  
  
Pointer to a `SHAPE_EQCOMP_CONTEXT` object. 
  
### Return value

Type: [SHAPE_EQCOMP_EXPAND_MODE](../enums/shape_eqcomp_expand_mode.md) 
  
A member of the `SHAPE_EQCOMP_EXPAND_MODE` enumeration. 

## Remarks 

Typically, the EQ/Compressor-Expander block limits the dynamic range of the signal. The compressor acts only on signals that exceed a specific threshold; signals under the threshold pass through unaltered. 

If the return value of this function is `SHAPE_EQCOMP_EXPAND_MODE_EXPANDER`, the behavior is reversed: The expander acts on signals below a specific threshold; signals above the threshold pass through unaltered. 

For more information, see [Equalization and compression](shape-overview.md#ID4ECF) in [Overview of SHAPE](../features\console\audio\overviews/shape-overview.md). 
  
## Requirements  
  
**Header:** shapeeqcompcontext.h
  
**Supported platforms:** Xbox One family consoles and Xbox Series consoles  
  
## See also  
[SetShapeEqCompExpandMode](./setshapeeqcompexpandmode.md)  
[GetShapeEqCompThreshold](./getshapeeqcompthreshold.md)  
[ShapeEqCompContext](../reference\audio\shapeeqcompcontext/shapeeqcompcontext_members.md)  
  



