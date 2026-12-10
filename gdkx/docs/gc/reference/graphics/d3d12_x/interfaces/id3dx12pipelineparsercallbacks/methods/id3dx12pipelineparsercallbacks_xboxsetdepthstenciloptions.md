---
author: sdgmiller
title: "ID3DX12PipelineParserCallbacks::XboxSetDepthStencilOptions (Xbox One family)"
description: "Sets depth stencil options on Xbox."
kindex: XboxSetDepthStencilOptions
ms.author: mattbron
ms.topic: reference
edited: 07/11/2019
ms.date: '08/01/2022'
permissioned-type: secret
---

# ID3DX12PipelineParserCallbacks::XboxSetDepthStencilOptions (Xbox One family)  

Sets depth stencil options on Xbox.  

## Syntax  
  
```cpp
void XboxSetDepthStencilOptions(  
         const D3D12XBOX_DEPTH_STENCIL_OPTIONS_DESC& desc  
)  
```  
  
### Parameters  
  
*desc* &nbsp;&nbsp;  
Type: [D3D12XBOX_DEPTH_STENCIL_OPTIONS_DESC](../../../structs/d3d12xbox_derived_graphics_state_desc.md)&  
  
Describes the depth stencil options to set.  
  
### Return value

Type: void
  
## Requirements  
  
**Header:** d3d12_x.h
  
**Library:** Use d3d12_x.h (inline function)
  
**Supported platforms:** Xbox One family  
  
## See also

[ID3DX12PipelineParserCallbacks](./id3dx12pipelineparsercallbacks_xboxsettessellationparameters.md)

