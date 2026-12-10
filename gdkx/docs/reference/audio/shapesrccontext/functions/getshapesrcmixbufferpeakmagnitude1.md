---
author: M-Stahl
title: "GetShapeSrcMixBufferPeakMagnitude1"
description: "Gets the peak magnitude of the output mix buffer for the right or second channel."
kindex: GetShapeSrcMixBufferPeakMagnitude1
ms.topic: reference
edited: 06/27/2019
ms.date: '08/01/2022'
permissioned-type: private
---

# GetShapeSrcMixBufferPeakMagnitude1  

Gets the peak magnitude of the output mix buffer for the right or second channel. 

## Syntax  
  
```cpp
float GetShapeSrcMixBufferPeakMagnitude1(  
         const SHAPE_SRC_CONTEXT* context  
)  
```  
  
### Parameters  
  
*context* &nbsp;&nbsp;\_In\_  
Type: [SHAPE_SRC_CONTEXT](../structs/shape_src_context.md)* 
  
Pointer to a [SHAPE_SRC_CONTEXT](../structs/shape_src_context.md) object. 
  
### Return value

Type: float
  
The peak magnitude.   
    
## Remarks 

In addition to monitoring the peak magnitude of each individual hardware block, the peak magnitude of the mix buffers is also maintained. When the output of a hardware block is added to a mix buffer, the peak magnitude is calculated in the same manner: by counting the leading zeros. Each hardware block state maintains an additional pair of four-bit peak-magnitude values. These values represent the peak magnitude of the mix buffer after the output of the hardware block has been accumulated into the mix buffer. One four-bit number represents the ongoing, persistent peak magnitude; the other is updated for every audio frame. The peak-magnitude values are saved in the context of the Scalable Hardware Audio Processing Engine (SHAPE) blocks, even though what's being represented is the mix buffer state. 

For more information, see [Overflow, magnitude, and saturation](shape-overview.md#ID4ELAAC) in [Overview of SHAPE](../features\console\audio\overviews/shape-overview.md). 
  
## Requirements  
  
**Header:** shapesrccontext.h
  
**Supported platforms:** Xbox One family consoles and Xbox Series consoles  
  
## See also  
[ShapeSrcContext](../reference\audio\shapesrccontext/shapesrccontext_members.md)  
  



