---
author: sdgmiller
title: "LoadPipeline"
description: "Retrieves the requested PSO from the library. The pipeline stream description is matched against the library database and remembered in order to prevent duplication of PSO contents."
kindex: ID3D12PipelineLibrary1::LoadPipeline
ms.author: xgdev
ms.topic: reference
edited: 00/00/0000
ms.ghast.git.hash: 9ae255c36e6dbcbd143439a2d6306c06030e2fa3
ms.ghast.git.reporelativepath: sdk-api-src/content/d3d12/nf-d3d12-id3d12pipelinelibrary1-loadpipeline.md
ms.ghast.git.repourl: https://github.com/MicrosoftDocs/sdk-api.git
ms.ghast.translator.version: 1
permissioned-type: secret
---

# ID3D12PipelineLibrary1::LoadPipeline



Retrieves the requested PSO from the library. The pipeline stream description is matched against the library database and remembered in order to prevent duplication of PSO contents.



## Syntax

```cpp
HRESULT LoadPipeline(
    LPCWSTR pName,
    const D3D12_PIPELINE_STATE_STREAM_DESC  pDesc,
    const IID & riid,
    void  ppPipelineState
)
```

### Parameters
*pName [in]*  
Type: LPCWSTR

[SAL](https://learn.microsoft.com/cpp/code-quality/annotating-function-parameters-and-return-values): <code>_In_</code>

The unique name of the PSO.



*pDesc [in]*  
Type: const D3D12_PIPELINE_STATE_STREAM_DESC *

[SAL](https://learn.microsoft.com/cpp/code-quality/annotating-function-parameters-and-return-values): <code>_In_</code>

Describes the required PSO using a [D3D12_PIPELINE_STATE_STREAM_DESC](../../../structs/d3d12_pipeline_state_stream_desc_public.md) structure. This description is matched against the library database and stored in order to prevent duplication of PSO contents.



*riid*  
Type: const IID &

Specifies a REFIID for the ID3D12PipelineStateState object.

Applications should typically set this argument and the following argument, ppPipelineState, by using the macro IID_PPV_ARGS(&amp;PSO1), where PSO1 is the name of the object.



*ppPipelineState [out]*  
Type: void **

[SAL](https://learn.microsoft.com/cpp/code-quality/annotating-function-parameters-and-return-values): <code>_COM_Outptr_</code>

Specifies the pointer that will reference the PSO after the function successfully returns.



### Return value
Type: HRESULT

This method returns an HRESULT success or error code, which can include E_INVALIDARG if the name doesn't exist or the stream description doesn't match the data in the library, and E_OUTOFMEMORY if the function is unable to allocate the resulting PSO.





## Remarks



This function takes the pipeline description as a [D3D12_PIPELINE_STATE_STREAM_DESC](../../../structs/d3d12_pipeline_state_stream_desc_public.md) and is a replacement for the [ID3D12PipelineLibrary::LoadGraphicsPipeline](../../id3d12pipelinelibrary/methods/id3d12pipelinelibrary_loadgraphicspipeline_public.md) and [ID3D12PipelineLibrary::LoadComputePipeline](../../id3d12pipelinelibrary/methods/id3d12pipelinelibrary_loadcomputepipeline_public.md) functions, which take their pipeline description as the less-flexible [D3D12_GRAPHICS_PIPELINE_STATE_DESC](../gc\reference\graphics\d3d12_x\structs/d3d12_graphics_pipeline_state_desc.md) and [D3D12_COMPUTE_PIPELINE_STATE_DESC](../../../structs/d3d12_compute_pipeline_state_desc_public.md) structs, respectively.




## Requirements

**Header:** d3d12_xs.h or d3d12_x.h  
**Library:** d3d12_xs.lib or d3d12_x.lib  
**Supported Platforms**: Xbox Series consoles and Xbox One family

## See Also


See [D3D12_PIPELINE_STATE_STREAM_DESC](../../../structs/d3d12_pipeline_state_stream_desc_public.md) for a description of the layout and behavior of a streaming pipeline desc.


[ID3D12PipelineLibrary1](../gc\reference\graphics\d3d12\interfaces\id3d12pipelinelibrary1/id3d12pipelinelibrary1_public.md)



