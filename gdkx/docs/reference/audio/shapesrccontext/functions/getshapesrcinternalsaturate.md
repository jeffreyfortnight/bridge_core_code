---
author: M-Stahl
title: "GetShapeSrcInternalSaturate"
description: "Gets the internal saturation flag."
kindex: GetShapeSrcInternalSaturate
ms.topic: reference
edited: 06/27/2019
ms.date: '08/01/2022'
permissioned-type: private
---

# GetShapeSrcInternalSaturate  

Gets the internal saturation flag. 

## Syntax  
  
```cpp
bool GetShapeSrcInternalSaturate(  
         const SHAPE_SRC_CONTEXT* context  
)  
```  
  
### Parameters  
  
*context* &nbsp;&nbsp;\_In\_  
Type: [SHAPE_SRC_CONTEXT*](../structs/shape_src_context.md) 
  
Pointer to a [SHAPE_SRC_CONTEXT](../structs/shape_src_context.md) structure. 
  
### Return value 

Type: bool
  
The internal saturation flag. True if saturated. 
  
## Remarks 

Each Scalable Hardware Audio Processing Engine (SHAPE) block maintains state associated with signal overhead and gain. The internal saturation flag indicates whether saturation occurred during processing. 

For more information, see [Overflow, magnitude, and saturation](shape-overview.md#ID4ELAAC) in [Overview of SHAPE](../features\console\audio\overviews/shape-overview.md). 

## Requirements  
  
**Header:** shapesrccontext.h
  
**Supported platforms:** Xbox One family consoles and Xbox Series consoles  
  
## See also  
[ShapeSrcContext](../reference\audio\shapesrccontext/shapesrccontext_members.md)  
  



