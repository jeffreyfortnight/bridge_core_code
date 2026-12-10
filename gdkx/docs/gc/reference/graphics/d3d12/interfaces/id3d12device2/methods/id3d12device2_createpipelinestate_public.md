---
author: sdgmiller
title: "CreatePipelineState"
description: "Creates a pipeline state object from a pipeline state stream description."
kindex: ID3D12Device2::CreatePipelineState
ms.author: xgdev
ms.topic: reference
edited: 00/00/0000
ms.ghast.git.hash: 9ae255c36e6dbcbd143439a2d6306c06030e2fa3
ms.ghast.git.reporelativepath: sdk-api-src/content/d3d12/nf-d3d12-id3d12device2-createpipelinestate.md
ms.ghast.git.repourl: https://github.com/MicrosoftDocs/sdk-api.git
ms.ghast.translator.version: 1
permissioned-type: secret
---

# ID3D12Device2::CreatePipelineState



Creates a pipeline state object from a pipeline state stream description.



## Syntax

```cpp
HRESULT CreatePipelineState(
    const D3D12_PIPELINE_STATE_STREAM_DESC  pDesc,
    const IID & riid,
    void  ppPipelineState
)
```

### Parameters
*pDesc*  
Type: const D3D12_PIPELINE_STATE_STREAM_DESC *

The address of a [D3D12_PIPELINE_STATE_STREAM_DESC](../../../structs/d3d12_pipeline_state_stream_desc_public.md) structure that describes the pipeline state.



*riid*  
Type: const IID &

The globally unique identifier (<b>GUID</b>) for the pipeline state interface ([ID3D12PipelineState](../gc\reference\graphics\d3d12_xs\interfaces\ID3D12PipelineState/id3d12pipelinestate_xs.md)).

The <b>REFIID</b>, or <b>GUID</b>, of the interface to the pipeline state can be obtained by using the __uuidof() macro. For example, __uuidof(ID3D12PipelineState) will get the <b>GUID</b> of the interface to a pipeline state.



*ppPipelineState [out]*  
Type: void **

[SAL](https://learn.microsoft.com/cpp/code-quality/annotating-function-parameters-and-return-values): <code>_COM_Outptr_</code>

A pointer to a memory block that receives a pointer to the [ID3D12PipelineState](../gc\reference\graphics\d3d12_xs\interfaces\ID3D12PipelineState/id3d12pipelinestate_xs.md) interface for the pipeline state object.

The pipeline state object is an immutable state object. It contains no methods.

### Return value
Type: HRESULT

This method returns **E_OUTOFMEMORY** if there is insufficient memory to create the pipeline state object. See [Direct3D 12 Return Codes](https://learn.microsoft.com/windows/win32/direct3d12/d3d12-graphics-reference-returnvalues) for other possible return values.

## Remarks

This function takes the pipeline description as a [D3D12_PIPELINE_STATE_STREAM_DESC](../../../structs/d3d12_pipeline_state_stream_desc_public.md) and combines the functionality of the [ID3D12Device::CreateGraphicsPipelineState](../../id3d12device/methods/id3d12device_creategraphicspipelinestate_public.md) and [ID3D12Device::CreateComputePipelineState](../../id3d12device/methods/id3d12device_createcomputepipelinestate_public.md) functions, which take their pipeline description as the less-flexible [D3D12_GRAPHICS_PIPELINE_STATE_DESC](../gc\reference\graphics\d3d12_x\structs/d3d12_graphics_pipeline_state_desc.md) and [D3D12_COMPUTE_PIPELINE_STATE_DESC](../../../structs/d3d12_compute_pipeline_state_desc_public.md) structs, respectively.

## Requirements

**Header:** d3d12_xs.h or d3d12_x.h  
**Library:** d3d12_xs.lib or d3d12_x.lib  
**Supported Platforms**: Xbox Series consoles and Xbox One family

## See Also

See [D3D12_PIPELINE_STATE_STREAM_DESC](../../../structs/d3d12_pipeline_state_stream_desc_public.md) for a description of the layout and behavior of a streaming pipeline desc.

[ID3D12Device2](../gc\reference\graphics\d3d12_x\interfaces\id3d12device/id3d12device.md)


