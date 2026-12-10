---
author: M-Stahl
title: "SetShapeEqCompSidechainMode"
description: "Sets the sidechain mode."
kindex: SetShapeEqCompSidechainMode
ms.topic: reference
edited: 06/27/2019
ms.date: '08/01/2022'
permissioned-type: private
---

# SetShapeEqCompSidechainMode  

Sets the sidechain mode. 

## Syntax  
  
```cpp
HRESULT SetShapeEqCompSidechainMode(  
         SHAPE_EQCOMP_CONTEXT* context,  
         SHAPE_EQCOMP_SIDECHAIN_MODE mode  
)  
```  
  
### Parameters  
  
*context* &nbsp;&nbsp;\_Inout\_  
Type: [SHAPE_EQCOMP_CONTEXT*](../structs/shape_eqcomp_context.md)  
  
Pointer to a `SHAPE_EQCOMP_CONTEXT` object.  

*mode* &nbsp;&nbsp;  
Type: [SHAPE_EQCOMP_SIDECHAIN_MODE](../enums/shape_eqcomp_sidechain_mode.md)  
  
A member of the `SHAPE_EQCOMP_SIDECHAIN_MODE` enumeration.  
  
### Return value 

Type: HRESULT
  
HRESULT success or error code.  

## Remarks 

The EQ/Compressor-Expander block takes input from one or two mix buffers: 

- One input is the audio signal to be processed. 
- The second input, called *sidechain*, is the optional control signal used to determine the audio compression.


The Compressor-Expander can be operated in one of three sidechain modes:

- In Normal mode, a single audio input from a mix buffer is fed through the equalizer, where it's subsequently processed by the compressor and output to a mix buffer. 
- In Internal mode, the input signal is fed directly into the audio input of the compressor, and it's split and sent to the equalizer. From the equalizer, it's sent to the sidechain input of the compressor. 
- In External mode, two separate input signals are used from two separate mix buffers. The input signal is fed through the equalizer and into the audio input of the compression block. The sidechain input signal is fed directly into the sidechain input of the compressor. 


For more information, see [Equalization and compression](shape-overview.md#ID4ECF) in [Overview of SHAPE](../features\console\audio\overviews/shape-overview.md). 
  
## Requirements  
  
**Header:** shapeeqcompcontext.h
  
**Supported platforms:** Xbox One family consoles and Xbox Series consoles  
  
## See also  
[GetShapeEqCompSidechainMode](./getshapeeqcompsidechainmode.md)  
[ShapeEqCompContext](../reference\audio\shapeeqcompcontext/shapeeqcompcontext_members.md)  
  



