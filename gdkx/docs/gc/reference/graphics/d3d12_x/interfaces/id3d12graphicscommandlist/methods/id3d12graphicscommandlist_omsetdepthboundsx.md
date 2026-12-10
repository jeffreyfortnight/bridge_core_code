---
author: sdgmiller
title: "OMSetDepthBoundsX (Xbox One family)"
description: "Sets the depth bounds."
kindex:
- ID3D12GraphicsCommandList::OMSetDepthBoundsX
- OMSetDepthBoundsX
ms.author: mattbron
ms.topic: reference
edited: 07/18/2019
quality: good
ms.date: '08/01/2022'
permissioned-type: secret
---

# ID3D12GraphicsCommandList::OMSetDepthBoundsX (Xbox One family)  

Sets the depth bounds.  

## Syntax  
  
```cpp
void OMSetDepthBoundsX(  
         FLOAT Min,  
         FLOAT Max  
)  
```  
  
### Parameters  
  
*Min* &nbsp;&nbsp;\_In\_  
Type: FLOAT  
  
The minimum depth bounds. The default is 0.

*Max* &nbsp;&nbsp;\_In\_  
Type: FLOAT  
  
The maximum depth bounds. The default is 1.  
  
### Return value

Type: void
  
## Remarks  
  
This method sets the depth bounds. The defaults are 0 and 1. Pixels with a depth outside the depth range will be culled. With Direct3D 12.x, depth bound testing is always on.  
  
## Requirements  
  
**Header:** d3d12_x.h
  
**Library:** d3d12_x.lib
  
**Supported platforms:** Xbox One family  
  
## See also

[ID3D12GraphicsCommandList](./id3d12graphicscommandlist_dispatchx.md)  
[D3D12XBOX_DEPTH_STENCIL_OPTIONS_DESC](../../../structs/d3d12xbox_depth_stencil_options_desc.md)  
[D3D12XBOX_OCCLUSION_QUERY_CONTROL](../../../structs/d3d12xbox_occlusion_query_control.md)

