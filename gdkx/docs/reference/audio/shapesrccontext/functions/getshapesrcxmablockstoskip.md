---
author: M-Stahl
title: "GetShapeSrcXmaBlocksToSkip"
description: "Gets the number of XMA blocks to skip when starting."
kindex: GetShapeSrcXmaBlocksToSkip
ms.topic: reference
edited: 06/27/2019
ms.date: '08/01/2022'
permissioned-type: private
---

# GetShapeSrcXmaBlocksToSkip  

Gets the number of XMA blocks to skip when starting.  

## Syntax  
  
```cpp
UINT32 GetShapeSrcXmaBlocksToSkip(  
         const SHAPE_SRC_CONTEXT* context  
)  
```  
  
### Parameters  
  
*context* &nbsp;&nbsp;\_In\_  
Type: [SHAPE_SRC_CONTEXT](../structs/shape_src_context.md)* 
  
Pointer to a [SHAPE_SRC_CONTEXT](../structs/shape_src_context.md) object. 
  
### Return value 

Type: UINT32
  
Number of blocks to skip. 

## Remarks

The maximum number of XMA blocks to skip is 3. (Each block contains a maximum of 128 samples, so up to 384 samples can be skipped.) To set the skip number, use [SetShapeSrcXmaBlocksToSkip](./setshapesrcxmablockstoskip.md). 

For more information about the SRC, see [Sample Rate Convertor (SRC) block](shape-overview.md#ID4EOE) in [Overview of SHAPE](../features\console\audio\overviews/shape-overview.md). 
  
## Requirements  
  
**Header:** shapesrccontext.h
  
**Supported platforms:** Xbox One family consoles and Xbox Series consoles  
  
## See also  
[ShapeSrcContext](../reference\audio\shapesrccontext/shapesrccontext_members.md)
  



