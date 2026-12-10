---
author: M-Stahl
title: "GetShapeSrcSampleCount"
description: "Gets the sample count."
kindex: GetShapeSrcSampleCount
ms.topic: reference
edited: 06/27/2019
ms.date: '08/01/2022'
permissioned-type: private
---

# GetShapeSrcSampleCount  

Gets the sample count.  

## Syntax  
  
```cpp
UINT32 GetShapeSrcSampleCount(  
         const SHAPE_SRC_CONTEXT* context  
)  
```  
  
### Parameters  
  
*context* &nbsp;&nbsp;\_In\_  
Type: [SHAPE_SRC_CONTEXT](../structs/shape_src_context.md)* 
  
Pointer to a [SHAPE_SRC_CONTEXT](../structs/shape_src_context.md) object. 
  
### Return value 

Type: UINT32
  
The sample count. 

## Remarks

This function gets the count of audio samples processed since playback started. 

The count is stored in the *sampleCount* member of the [SHAPE_SRC_CONTEXT](../structs/shape_src_context.md) object. For more information about the SRC, see [Sample Rate Convertor (SRC) block](shape-overview.md#ID4EOE) in [Overview of SHAPE](../features\console\audio\overviews/shape-overview.md). 
  
## Requirements  
  
**Header:** shapesrccontext.h
  
**Supported platforms:** Xbox One family consoles and Xbox Series consoles  
  
## See also  
[ShapeSrcContext](../reference\audio\shapesrccontext/shapesrccontext_members.md)
  



