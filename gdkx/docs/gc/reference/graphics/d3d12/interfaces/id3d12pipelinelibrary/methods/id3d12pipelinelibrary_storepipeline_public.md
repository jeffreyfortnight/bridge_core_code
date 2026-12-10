---
author: sdgmiller
title: "StorePipeline"
description: "Adds the input PSO to an internal database with the corresponding name."
kindex: ID3D12PipelineLibrary::StorePipeline
ms.author: xgdev
ms.topic: reference
edited: 00/00/0000
ms.ghast.git.hash: '0797841e74f7d55cba99a08948b601604799ef07'
ms.ghast.git.reporelativepath: sdk-api-src/content/d3d12/nf-d3d12-id3d12pipelinelibrary-storepipeline.md
ms.ghast.git.repourl: https://github.com/MicrosoftDocs/sdk-api.git
ms.ghast.translator.version: 1
permissioned-type: secret
---

# ID3D12PipelineLibrary::StorePipeline


Adds the input PSO to an internal database with the corresponding name.


## Syntax

```cpp
HRESULT StorePipeline(
    LPCWSTR pName,
    ID3D12PipelineState  pPipeline
)
```

### Parameters
*pName [in, optional]*  
Type: LPCWSTR

Specifies a unique name for the library. Overwriting is not supported.


*pPipeline [in]*  
Type: ID3D12PipelineState *

Specifies the [ID3D12PipelineState](../gc\reference\graphics\d3d12_xs\interfaces\ID3D12PipelineState/id3d12pipelinestate_xs.md) to add.


### Return value
Type: HRESULT

This method returns an HRESULT success or error code, including E_INVALIDARG if the name already exists, E_OUTOFMEMORY if unable to allocate storage in the library.


## Remarks

Refer to the remarks and examples for [CreatePipelineLibrary](../../id3d12device1/methods/id3d12device1_createpipelinelibrary_public.md).

## Requirements

**Header:** d3d12_xs.h or d3d12_x.h  
**Library:** d3d12_xs.lib or d3d12_x.lib  
**Supported Platforms**: Xbox Series consoles and Xbox One family

## See Also

[ID3D12PipelineLibrary](../gc\reference\graphics\d3d12\interfaces\id3d12pipelinelibrary/id3d12pipelinelibrary_public.md)

