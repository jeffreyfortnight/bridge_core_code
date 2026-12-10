---
author: sdgmiller
title: "CD3DX12XBOX_PIPELINE_STATE_STREAM_PARSE_HELPER (Interface contents) (Xbox One family)"
description: "Builds an internal CD3DX12_PIPELINE_STATE_STREAM object from subobject details passed into the corresponding member functions. This struct implements the ID3DX12PipelineParserCallbacks interface."
kindex: CD3DX12XBOX_PIPELINE_STATE_STREAM_PARSE_HELPER
ms.author: mattbron
ms.topic: conceptual
edited: '08/06/2019'
ms.date: '08/01/2022'
permissioned-type: secret
---

# CD3DX12XBOX_PIPELINE_STATE_STREAM_PARSE_HELPER (Xbox One family)  

Creates an internal [CD3DX12_PIPELINE_STATE_STREAM](../../structs/cd3dx12xbox_pipeline_state_stream.md) object from the subobject details set by calling corresponding member functions. This structucure implements the [ID3DX12PipelineParserCallbacks](../id3dx12pipelineparsercallbacks/id3dx12pipelineparsercallbacks.md) interface.  

## Syntax  
  
```cpp  
class CD3DX12XBOX_PIPELINE_STATE_STREAM_PARSE_HELPER : public ID3DX12PipelineParserCallbacks  
```  
  
## Public methods  
  
  
## Methods  
  
| Method | Description |  
| --- | --- |  
| [XboxSetComputeShaderLimits](./methods/cd3dx12xbox_pipeline_state_stream_parse_helper_xboxsetcomputeshaderlimits.md) | Initializes the ComputeShaderLimitsX member of a PipelineStream object with the value of the desc parameter. |  
| [XboxSetDepthStencilOptions](./methods/cd3dx12xbox_pipeline_state_stream_parse_helper_xboxsetdepthstenciloptions.md) | Initializes the DepthStencilOptionsX member of a CD3DX12XBOX_PIPELINE_STATE_STREAM object with the value of the desc parameter. |  
| [XboxSetGraphicsShaderLimits](./methods/cd3dx12xbox_pipeline_state_stream_parse_helper_xboxsetgraphicsshaderlimits.md) | Initializes the GraphicsShaderLimitsX member of a CD3DX12XBOX_PIPELINE_STATE_STREAM object with the value of the desc parameter. |  
| [XboxSetPixelShaderOptions](./methods/cd3dx12xbox_pipeline_state_stream_parse_helper_xboxsetpixelshaderoptions.md) | Initializes the PixelShaderOptionsX member of PipelineStream using the value of the desc parameter. |  
| [XboxSetTessellationParameters](./methods/cd3dx12xbox_pipeline_state_stream_parse_helper_xboxsettessellationparameters.md) | Initializes the TessellationParametersX member of PipelineStream using the value of the desc parameter. |  


## Remarks  
  
In the Microsoft Game Development Kit (GDK) for Xbox One, the expanded **CD3DX12_PIPELINE_STATE_STREAM_PARSE_HELPER** interface supports the Xbox-specific functionality documented here. [D3DX12ParsePipelineStream](https://learn.microsoft.com/windows/desktop/direct3d12/d3dx12parsepipelinestream) uses **ID3DX12PipelineParserCallbacks** to specify the callbacks to be called for each subobject type.

For details about the common interface that supports both Xbox One and PC, see [CD3DX12_PIPELINE_STATE_STREAM_PARSE_HELPER](https://learn.microsoft.com/windows/desktop/direct3d12/cd3dx12-pipeline-state-stream-parse-helper).  
  
## Requirements  
  
**Header:** d3dx12_x.h
  
**Supported platforms:** Xbox One family  
  
## See also

[d3d12_x](../gc\reference\graphics\d3d12_x/d3d12_x_members.md)  
[ID3DX12PipelineParserCallbacks](../id3dx12pipelineparsercallbacks/id3dx12pipelineparsercallbacks.md)


