---
author: sdgmiller
title: "CreateGraphicsPipelineState"
description: "Creates a graphics pipeline state object."
kindex: ID3D12Device::CreateGraphicsPipelineState
ms.author: xgdev
ms.topic: reference
edited: 00/00/0000
ms.ghast.git.hash: '0797841e74f7d55cba99a08948b601604799ef07'
ms.ghast.git.reporelativepath: sdk-api-src/content/d3d12/nf-d3d12-id3d12device-creategraphicspipelinestate.md
ms.ghast.git.repourl: https://github.com/MicrosoftDocs/sdk-api.git
ms.ghast.translator.version: 1
permissioned-type: secret
---

# ID3D12Device::CreateGraphicsPipelineState


Creates a graphics pipeline state object.


## Syntax

```cpp
HRESULT CreateGraphicsPipelineState(
    const D3D12_GRAPHICS_PIPELINE_STATE_DESC  pDesc,
    const IID & riid,
    void  ppPipelineState
)
```

### Parameters
*pDesc [in]*  
Type: const D3D12_GRAPHICS_PIPELINE_STATE_DESC *

A pointer to a [D3D12_GRAPHICS_PIPELINE_STATE_DESC](../gc\reference\graphics\d3d12_x\structs/d3d12_graphics_pipeline_state_desc.md) structure that describes graphics pipeline state.


*riid*  
Type: const IID &

The globally unique identifier (<b>GUID</b>) for the pipeline state interface ([ID3D12PipelineState](../gc\reference\graphics\d3d12_xs\interfaces\ID3D12PipelineState/id3d12pipelinestate_xs.md)).
The <b>REFIID</b>, or <b>GUID</b>, of the interface to the pipeline state can be obtained by using the __uuidof() macro.
For example, __uuidof(ID3D12PipelineState) will get the <b>GUID</b> of the interface to a pipeline state.


*ppPipelineState [out]*  
Type: void **

A pointer to a memory block that receives a pointer to the [ID3D12PipelineState](../gc\reference\graphics\d3d12_xs\interfaces\ID3D12PipelineState/id3d12pipelinestate_xs.md) interface for the pipeline state object.
The pipeline state object is an immutable state object.  It contains no methods.


### Return value
Type: HRESULT

This method returns <b>E_OUTOFMEMORY</b> if there is insufficient memory to create the pipeline state object.
See [Direct3D 12 Return Codes](https://learn.microsoft.com/windows/desktop/direct3d12/d3d12-graphics-reference-returnvalues) for other possible return values.


## Requirements

**Header:** d3d12_xs.h or d3d12_x.h  
**Library:** d3d12_xs.lib or d3d12_x.lib  
**Supported Platforms**: Xbox Series consoles and Xbox One family

## See Also

[ID3D12Device](../gc\reference\graphics\d3d12_x\interfaces\id3d12device/id3d12device.md)

