---
author: M-Stahl
title: "GetShapeEqCompInputDelay1"
description: "Gets the input delay for the right channel."
kindex: GetShapeEqCompInputDelay1
ms.topic: reference
edited: 06/27/2019
ms.date: '08/01/2022'
permissioned-type: private
---

# GetShapeEqCompInputDelay1  

Gets the input delay for the right channel.  

## Syntax  
  
```cpp
float GetShapeEqCompInputDelay1(  
         const SHAPE_EQCOMP_CONTEXT* context  
)  
```  
  
### Parameters  
  
*context* &nbsp;&nbsp;\_In\_  
Type: [SHAPE_EQCOMP_CONTEXT*](../structs/shape_eqcomp_context.md)  
  
Pointer to a `SHAPE_EQCOMP_CONTEXT` object. 
  
### Return value 

Type: float
  
Input delay for right channel. 

## Remarks 

Because the SHAPE clock is independent of the CPU clock, latency can be a factor. Hardware-to-software and software-to-hardware transitions incur a 2.66-ms latency. When you synchronize critical code and use multiple transitions for certain sounds, consider implementing a CPU clock-based delay to synchronize the sound rendering. 

For related information, see [Equalization and compression](shape-overview.md#ID4ECF) in [Overview of SHAPE](../features\console\audio\overviews/shape-overview.md). 
    
## Requirements  
  
**Header:** shapeeqcompcontext.h
  
**Supported platforms:** Xbox One family consoles and Xbox Series consoles  
  
## See also  
[ShapeEqCompContext](../reference\audio\shapeeqcompcontext/shapeeqcompcontext_members.md)  
  



