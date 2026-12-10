---
author: M-Stahl
title: "GetShapeSrcSamplePointer"
description: "Gets the current sample pointer."
kindex: GetShapeSrcSamplePointer
ms.topic: reference
edited: 06/27/2019
ms.date: '08/01/2022'
permissioned-type: private
---

# GetShapeSrcSamplePointer  

Gets the current sample pointer.   

## Syntax  
  
```cpp
UINT32 GetShapeSrcSamplePointer(  
         const SHAPE_SRC_CONTEXT* context  
)  
```  
  
### Parameters  
  
*context* &nbsp;&nbsp;\_In\_  
Type: [SHAPE_SRC_CONTEXT](../structs/shape_src_context.md)* 
  
Pointer to a [SHAPE_SRC_CONTEXT](../structs/shape_src_context.md) object. 
  
### Return value 

Type: UINT32
  
The sample pointer. 

## Remarks 

This function returns a pointer to the current PCM input sample. 

The pointer is stored in the *samplePointer* member of the [SHAPE_SRC_CONTEXT](../structs/shape_src_context.md) object. For more information about the SRC, see [Sample Rate Convertor (SRC) block](shape-overview.md#ID4EOE) in [Overview of SHAPE](../features\console\audio\overviews/shape-overview.md). 
  
## Requirements  
  
**Header:** shapesrccontext.h
  
**Supported platforms:** Xbox One family consoles and Xbox Series consoles  
  
## See also  
[ShapeSrcContext](../reference\audio\shapesrccontext/shapesrccontext_members.md)
  



