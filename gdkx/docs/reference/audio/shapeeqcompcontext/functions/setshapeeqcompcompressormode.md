---
author: M-Stahl
title: "SetShapeEqCompCompressorMode"
description: "Sets the compression mode."
kindex: SetShapeEqCompCompressorMode
ms.topic: reference
edited: 06/27/2019
ms.date: '08/01/2022'
permissioned-type: private
---

# SetShapeEqCompCompressorMode  

Sets the compression mode.  

## Syntax  
  
```cpp
HRESULT SetShapeEqCompCompressorMode(  
         SHAPE_EQCOMP_CONTEXT* context,  
         SHAPE_EQCOMP_COMPRESSOR_MODE mode  
)  
```  
  
### Parameters  
  
*context* &nbsp;&nbsp;\_Inout\_  
Type: [SHAPE_EQCOMP_CONTEXT*](../structs/shape_eqcomp_context.md)  
  
Pointer to a SHAPE_EQCOMP_CONTEXT object.  

*mode* &nbsp;&nbsp;  
Type: [SHAPE_EQCOMP_COMPRESSOR_MODE](../enums/shape_eqcomp_compressor_mode.md)  
  
A member of the SHAPE_EQCOMP_COMPRESSOR_MODE enumeration.  
  
### Return value
Type: HRESULT
  
HRESULT success or error code.  

## Remarks

In normal mode, the input level is instantaneous, with compression calculated for each sample. In RMS mode, a running average, representing an approximation of the RMS value, of the previous 128 samples is used as the input level, rather than the absolute level of the current input sample. (The running average is an approximation of the RMS value.)

For more information, see [Equalization and compression](shape-overview.md#ID4ECF) in [Overview of SHAPE](../features\console\audio\overviews/shape-overview.md). 
   
## Requirements  
  
**Header:** shapeeqcompcontext.h
  
**Supported platforms:** Xbox One family consoles and Xbox Series consoles  
  
## See also  
[GetShapeEqCompCompressorMode](./getshapeeqcompcompressormode.md)  
[ShapeEqCompContext](../reference\audio\shapeeqcompcontext/shapeeqcompcontext_members.md)  
  



