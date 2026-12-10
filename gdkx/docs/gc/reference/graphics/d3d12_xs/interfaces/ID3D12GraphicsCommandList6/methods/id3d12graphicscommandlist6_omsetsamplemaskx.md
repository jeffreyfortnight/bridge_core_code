---
author: sdgmiller
title: "OMSetSampleMaskX (Xbox Series consoles)"
description: "Sets the sample enable mask for each sample in a 2 x 2 pixel quad"
kindex: ID3D12GraphicsCommandList6::OMSetSampleMaskX
ms.author: xgdev
ms.topic: reference
edited: 00/00/0000
ms.date: '08/01/2022'
permissioned-type: secret
---

# ID3D12GraphicsCommandList6::OMSetSampleMaskX (Xbox Series consoles)  

Sets the sample enable mask for each sample in a 2 x 2 pixel quad. This value overrides the sample mask set by the graphics pipeline state object.

## Syntax  
  
```cpp
void OMSetSampleMaskX(  
    UINT64 QuadSampleMask  
)  
```  
  
### Parameters  
  
*QuadSampleMask*

Type: UINT64
  
Specifies a 16-bit sample enable mask for each pixel in a 2 x 2 pixel quad.  
      
## Remarks  
  
This Xbox extension API sets the sample mask for each pixel in a 2 x 2 pixel quad. 
Note that setting a new graphics pipeline state object with ID3D12GraphicsCommandList::SetPipelineState will reset the sample mask to the mask that was specified by the pipeline state object.
Therefore, OMSetSampleMaskX should always be called after calling SetPipelineState.

The graphics pipeline state object's sample mask is set to each of the 4 pixels in the pixel quad.
OMSetSampleMaskX can specify a unique mask for each of the 4 pixels in the pixel quad.

## Requirements  
  
**Header:** d3d12_xs.h  
  
**Library:** d3d12_xs.lib  
**Supported Platforms**: Xbox Series consoles  
  
## See also  
[ID3D12GraphicsCommandList6](./id3d12graphicscommandlist6_prefetchpipelinestatex.md)

  
  

