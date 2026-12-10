---
author: sdgmiller
title: "SetPipelineState"
description: "Sets all shaders and programs most of the fixed-function state of the graphics processing unit (GPU) pipeline."
kindex: ID3D12GraphicsCommandList::SetPipelineState
ms.author: xgdev
ms.topic: reference
edited: 00/00/0000
ms.ghast.git.hash: '0797841e74f7d55cba99a08948b601604799ef07'
ms.ghast.git.reporelativepath: sdk-api-src/content/d3d12/nf-d3d12-id3d12graphicscommandlist-setpipelinestate.md
ms.ghast.git.repourl: https://github.com/MicrosoftDocs/sdk-api.git
ms.ghast.translator.version: 1
permissioned-type: secret
---

# ID3D12GraphicsCommandList::SetPipelineState


Sets all shaders and programs most of the fixed-function state of the graphics processing unit (GPU) pipeline.


## Syntax

```cpp
void SetPipelineState(
    ID3D12PipelineState  pPipelineState
)
```

### Parameters
*pPipelineState [in]*  
Type: ID3D12PipelineState *

Pointer to the [ID3D12PipelineState](../gc\reference\graphics\d3d12_xs\interfaces\ID3D12PipelineState/id3d12pipelinestate_xs.md) containing the pipeline state data.


### Return value
Type: void

None.

## Requirements

**Header:** d3d12_xs.h or d3d12_x.h  
**Library:** d3d12_xs.lib or d3d12_x.lib  
**Supported Platforms**: Xbox Series consoles and Xbox One family

## See Also

[ID3D12GraphicsCommandList](../gc\reference\graphics\d3d12_xs\interfaces\ID3D12GraphicsCommandList/id3d12graphicscommandlist_xs.md)

