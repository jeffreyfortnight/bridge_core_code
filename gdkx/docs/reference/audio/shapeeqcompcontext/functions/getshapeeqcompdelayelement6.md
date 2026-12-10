---
author: M-Stahl
title: "GetShapeEqCompDelayElement6"
description: "Gets input delay 6."
kindex: GetShapeEqCompDelayElement6
ms.topic: reference
edited: 06/27/2019
ms.date: '08/01/2022'
permissioned-type: private
---

# GetShapeEqCompDelayElement6  

Gets input delay 6. 

## Syntax  
  
```cpp
float GetShapeEqCompDelayElement6(  
         const SHAPE_EQCOMP_CONTEXT* context  
)  
```  
  
### Parameters 
  
*context* &nbsp;&nbsp;\_In\_  
Type: [SHAPE_EQCOMP_CONTEXT*](../structs/shape_eqcomp_context.md)  
  
Pointer to a [SHAPE_EQCOMP_CONTEXT](../structs/shape_eqcomp_context.md) object.  
  
### Return value 

Type: float
  
Input delay 6.  

## Remarks 

Because the SHAPE clock is independent of the CPU clock, latency can be a factor. Hardware-to-software and software-to-hardware transitions incur a 2.66-ms latency. When you synchronize critical code and use multiple transitions for certain sounds, consider implementing a CPU clock-based delay to synchronize the sound rendering. 

For related information, see [Equalization and compression](shape-overview.md#ID4ECF) in [Overview of SHAPE](../features\console\audio\overviews/shape-overview.md). 
  
## Requirements 
  
**Header:** shapeeqcompcontext.h
  
**Supported platforms:** Xbox One family consoles and Xbox Series consoles  
  
## See also  
[ShapeEqCompContext](../reference\audio\shapeeqcompcontext/shapeeqcompcontext_members.md)  
  



