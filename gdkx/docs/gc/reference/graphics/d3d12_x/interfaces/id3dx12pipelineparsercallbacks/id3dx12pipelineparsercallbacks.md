---
author: sdgmiller
title: "ID3DX12PipelineParserCallbacks (Interface contents) (Xbox One family)"
description: "An interface that represents a collection of parser and error callbacks used by the D3DX12parsePipelineStream helper function."
kindex: ID3DX12PipelineParserCallbacks
ms.author: mattbron
ms.topic: conceptual
edited: 07/11/2019
ms.date: '08/01/2022'
permissioned-type: secret
---

# ID3DX12PipelineParserCallbacks (Xbox One family)  

An interface that represents a collection of parser and error callbacks used by the [D3DX12parsePipelineStream](https://msdn.microsoft.com/library/mt808054(v=vs.85).aspx) helper function.  

## Syntax  
  
```cpp  
class ID3DX12PipelineParserCallbacks  
```  
  
  
## Methods  
  
| Method | Description |  
| --- | --- |  
| [ID3DX12PipelineParserCallbacks::XboxSetComputeShaderLimits](./methods/id3dx12pipelineparsercallbacks_xboxsetcomputeshaderlimits.md) | Sets the compute shader limits on Xbox. |  
| [ID3DX12PipelineParserCallbacks::XboxSetDepthStencilOptions](./methods/id3dx12pipelineparsercallbacks_xboxsetdepthstenciloptions.md) | Sets depth stencil options on Xbox. |  
| [ID3DX12PipelineParserCallbacks::XboxSetGraphicsShaderLimits](./methods/id3dx12pipelineparsercallbacks_xboxsetgraphicsshaderlimits.md) | Sets graphics shader limits on Xbox. |  
| [ID3DX12PipelineParserCallbacks::XboxSetPixelShaderOptions](./methods/id3dx12pipelineparsercallbacks_xboxsetpixelshaderoptions.md) | Sets pixel shader options on Xbox. |  
| [ID3DX12PipelineParserCallbacks::XboxSetTessellationParameters](./methods/id3dx12pipelineparsercallbacks_xboxsettessellationparameters.md) | Sets tessellation parameters on Xbox. |  
  
  
## Remarks  
  
On Xbox One, the expanded **ID3DX12PipelineParserCallbacks** interface supports Xbox-specific functionality documented here. For details about the common interface that supports both Xbox One and PC, see [ID3DX12PipelineParserCallbacks](https://msdn.microsoft.com/library/mt800754(v=vs.85).aspx).  
  
## Requirements  
  
**Header:** d3dx12_x.h
  
**Supported platforms:** Xbox One family  
  
## See also  
[D3D12_X](../gc\reference\graphics\d3d12_x/d3d12_x_members.md)


