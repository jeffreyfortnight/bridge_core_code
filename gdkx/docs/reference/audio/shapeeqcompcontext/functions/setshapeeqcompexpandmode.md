---
author: M-Stahl
title: "SetShapeEqCompExpandMode"
description: "Sets the compression/expansion mode."
kindex: SetShapeEqCompExpandMode
ms.topic: reference
edited: 06/27/2019
ms.date: '08/01/2022'
permissioned-type: private
---

# SetShapeEqCompExpandMode  

Sets the compression/expansion mode. 

## Syntax  
  
```cpp
HRESULT SetShapeEqCompExpandMode(  
         SHAPE_EQCOMP_CONTEXT* context,  
         SHAPE_EQCOMP_EXPAND_MODE mode  
)  
```  
  
### Parameters  
  
*context* &nbsp;&nbsp;\_Inout\_  
Type: [SHAPE_EQCOMP_CONTEXT*](../structs/shape_eqcomp_context.md)  
  
Pointer to a `SHAPE_EQCOMP_CONTEXT` object. 
  
*mode* &nbsp;&nbsp;  
Type: [SHAPE_EQCOMP_EXPAND_MODE](../enums/shape_eqcomp_expand_mode.md)  
  
A member of the `SHAPE_EQCOMP_EXPAND_MODE` enumeration. 
  
### Return value 

Type: HRESULT
  
HRESULT success or error code.   

## Remarks 

Typically, the EQ/Compressor-Expander block limits the dynamic range of the signal. The compressor acts only on signals that exceed a specific threshold; signals under the threshold pass through unaltered. 

When the mode is set to `SHAPE_EQCOMP_EXPAND_MODE_EXPANDER`, the behavior is reversed: The expander acts on signals below a specific threshold; signals above the threshold pass through unaltered. 

For more information, see [Equalization and compression](shape-overview.md#ID4ECF) in [Overview of SHAPE](../features\console\audio\overviews/shape-overview.md). 
     
## Requirements  
  
**Header:** shapeeqcompcontext.h
  
**Supported platforms:** Xbox One family consoles and Xbox Series consoles  
  
## See also  
[GetShapeEqCompExpandMode](./getshapeeqcompexpandmode.md)  
[SetShapeEqCompThreshold](./setshapeeqcompthreshold.md)  
[ShapeEqCompContext](../reference\audio\shapeeqcompcontext/shapeeqcompcontext_members.md)  
  



