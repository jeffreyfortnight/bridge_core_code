---
author: M-Stahl
title: "SetShapeSrcXmaBlocksToSkip"
description: "Sets the number of XMA blocks to skip when starting."
kindex: SetShapeSrcXmaBlocksToSkip
ms.topic: reference
edited: 06/27/2019
ms.date: '08/01/2022'
permissioned-type: private
---

# SetShapeSrcXmaBlocksToSkip  

Sets the number of XMA blocks to skip when starting.  

## Syntax  
  
```cpp
HRESULT SetShapeSrcXmaBlocksToSkip(  
         SHAPE_SRC_CONTEXT* context,  
         UINT32 xmaBlocksToSkip  
)  
```  
  
### Parameters  
  
*context* &nbsp;&nbsp;\_Inout\_  
Type: [SHAPE_SRC_CONTEXT](../structs/shape_src_context.md)* 
  
Pointer to a [SHAPE_SRC_CONTEXT](../structs/shape_src_context.md) object. 

*xmaBlocksToSkip* &nbsp;&nbsp;  
Type: UINT32  
  
Number of blocks to skip.  
  
### Return value 

Type: HRESULT
  
HRESULT success or error code.  
  
## Remarks 

The maximum number of XMA blocks to skip is 3. (Each block contains a maximum of 128 samples, so up to 384 samples can be skipped.) To get the current skip number, use [GetShapeSrcXmaBlocksToSkip](./getshapesrcxmablockstoskip.md). 

For more information about the SRC, see [Sample Rate Convertor (SRC) block](shape-overview.md#ID4EOE) in [Overview of SHAPE](../features\console\audio\overviews/shape-overview.md). 
  
## Requirements  
  
**Header:** shapesrccontext.h
  
**Supported platforms:** Xbox One family consoles and Xbox Series consoles  
  
## See also  
[ShapeSrcContext](../reference\audio\shapesrccontext/shapesrccontext_members.md)
  



