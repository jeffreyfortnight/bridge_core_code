---
author: sdgmiller
title: "ID3DX12PipelineParserCallbacks::XboxSetTessellationParameters (Xbox One family)"
description: "Sets tessellation parameters on Xbox."
kindex: XboxSetTessellationParameters
ms.author: mattbron
ms.topic: reference
edited: 07/11/2019
ms.date: '08/01/2022'
permissioned-type: secret
---

# ID3DX12PipelineParserCallbacks::XboxSetTessellationParameters (Xbox One family)  

Sets tessellation parameters on Xbox.  

## Syntax  
  
```cpp
void XboxSetTessellationParameters(  
         const D3D12XBOX_TESSELLATION_PARAMETERS_DESC& desc  
)  
```  
  
### Parameters  
  
*desc* &nbsp;&nbsp;  
Type: [D3D12XBOX_TESSELLATION_PARAMETERS_DESC](../../../structs/d3d12xbox_tessellation_parameters_desc.md)&  

Describes the tessellation parameters to set.  

### Return value

Type: void
  
## Requirements  
  
**Header:** d3d12_x.h
  
**Library:** Use d3d12_x.h (inline function)
  
**Supported platforms:** Xbox One family  
  
## See also

[ID3DX12PipelineParserCallbacks](./id3dx12pipelineparsercallbacks_xboxsettessellationparameters.md)

