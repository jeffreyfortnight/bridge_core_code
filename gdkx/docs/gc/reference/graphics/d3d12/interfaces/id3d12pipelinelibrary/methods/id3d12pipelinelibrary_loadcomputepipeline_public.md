---
author: sdgmiller
title: "LoadComputePipeline"
description: "Retrieves the requested PSO from the library. The input desc is matched against the data in the current library database, and remembered in order to prevent duplication of PSO contents."
kindex: ID3D12PipelineLibrary::LoadComputePipeline
ms.author: xgdev
ms.topic: reference
edited: 00/00/0000
ms.ghast.git.hash: '0797841e74f7d55cba99a08948b601604799ef07'
ms.ghast.git.reporelativepath: sdk-api-src/content/d3d12/nf-d3d12-id3d12pipelinelibrary-loadcomputepipeline.md
ms.ghast.git.repourl: https://github.com/MicrosoftDocs/sdk-api.git
ms.ghast.translator.version: 1
permissioned-type: secret
---

# ID3D12PipelineLibrary::LoadComputePipeline


Retrieves the requested PSO from the library. The input desc is matched against the data in the current library database, and remembered in order to prevent duplication of PSO contents.


## Syntax

```cpp
HRESULT LoadComputePipeline(
    LPCWSTR pName,
    const D3D12_COMPUTE_PIPELINE_STATE_DESC  pDesc,
    const IID & riid,
    void  ppPipelineState
)
```

### Parameters
*pName [in]*  
Type: LPCWSTR

The unique name of the PSO.


*pDesc [in]*  
Type: const D3D12_COMPUTE_PIPELINE_STATE_DESC *

Specifies a description of the required PSO in a [D3D12_COMPUTE_PIPELINE_STATE_DESC](../../../structs/d3d12_compute_pipeline_state_desc_public.md) structure. This input description is matched against the data in the current library database, and stored in order to prevent duplication of PSO contents.


*riid*  
Type: const IID &

Specifies a REFIID for the [ID3D12PipelineState](../gc\reference\graphics\d3d12_xs\interfaces\ID3D12PipelineState/id3d12pipelinestate_xs.md) object. Typically set this, and the following parameter, with the macro <code>IID_PPV_ARGS(&amp;PSO1)</code>, where <i>PSO1</i> is the name of the object.


*ppPipelineState [out]*  
Type: void **

Specifies a pointer that will reference the returned PSO.


### Return value
Type: HRESULT

This method returns an HRESULT success or error code, which can include E_INVALIDARG if the name doesn't exist, or if the input description doesn't match the data in the library, and E_OUTOFMEMORY if unable to allocate the return PSO.


## Remarks

Refer to the remarks and examples for [CreatePipelineLibrary](../../id3d12device1/methods/id3d12device1_createpipelinelibrary_public.md).

## Requirements

**Header:** d3d12_xs.h or d3d12_x.h  
**Library:** d3d12_xs.lib or d3d12_x.lib  
**Supported Platforms**: Xbox Series consoles and Xbox One family

## See Also

[ID3D12PipelineLibrary](../gc\reference\graphics\d3d12\interfaces\id3d12pipelinelibrary/id3d12pipelinelibrary_public.md)

