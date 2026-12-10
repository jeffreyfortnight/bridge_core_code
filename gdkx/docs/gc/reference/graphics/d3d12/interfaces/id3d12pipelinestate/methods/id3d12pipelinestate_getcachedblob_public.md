---
author: sdgmiller
title: "GetCachedBlob"
description: "Gets the cached blob representing the pipeline state."
kindex: ID3D12PipelineState::GetCachedBlob
ms.author: xgdev
ms.topic: reference
edited: 00/00/0000
ms.ghast.git.hash: '0797841e74f7d55cba99a08948b601604799ef07'
ms.ghast.git.reporelativepath: sdk-api-src/content/d3d12/nf-d3d12-id3d12pipelinestate-getcachedblob.md
ms.ghast.git.repourl: https://github.com/MicrosoftDocs/sdk-api.git
ms.ghast.translator.version: 1
permissioned-type: secret
---

# ID3D12PipelineState::GetCachedBlob


Gets the cached blob representing the pipeline state.


## Syntax

```cpp
HRESULT GetCachedBlob(
    ID3DBlob  ppBlob
)
```

### Parameters
*ppBlob [out]*  
Type: ID3DBlob **

After this method returns, points to the cached blob representing the pipeline state.


### Return value
Type: HRESULT

This method returns one of the [Direct3D 12 Return Codes](https://learn.microsoft.com/windows/desktop/direct3d12/d3d12-graphics-reference-returnvalues).


## Remarks

Refer to the remarks for [D3D12_CACHED_PIPELINE_STATE](../../../structs/d3d12_cached_pipeline_state_public.md).

## Requirements

**Header:** d3d12_xs.h or d3d12_x.h  
**Library:** d3d12_xs.lib or d3d12_x.lib  
**Supported Platforms**: Xbox Series consoles and Xbox One family

## See Also

[ID3D12PipelineState](../gc\reference\graphics\d3d12_xs\interfaces\ID3D12PipelineState/id3d12pipelinestate_xs.md)

