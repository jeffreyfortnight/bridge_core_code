---
author: sdgmiller
title: "SetGraphicsRootUnorderedAccessView"
description: "Sets a CPU descriptor handle for the unordered-access-view resource in the graphics root signature."
kindex: ID3D12GraphicsCommandList::SetGraphicsRootUnorderedAccessView
ms.author: xgdev
ms.topic: reference
edited: 00/00/0000
ms.ghast.git.hash: '0797841e74f7d55cba99a08948b601604799ef07'
ms.ghast.git.reporelativepath: sdk-api-src/content/d3d12/nf-d3d12-id3d12graphicscommandlist-setgraphicsrootunorderedaccessview.md
ms.ghast.git.repourl: https://github.com/MicrosoftDocs/sdk-api.git
ms.ghast.translator.version: 1
permissioned-type: secret
---

# ID3D12GraphicsCommandList::SetGraphicsRootUnorderedAccessView


Sets a CPU descriptor handle for the unordered-access-view resource in the graphics root signature.


## Syntax

```cpp
void SetGraphicsRootUnorderedAccessView(
    UINT RootParameterIndex,
    D3D12_GPU_VIRTUAL_ADDRESS BufferLocation
)
```

### Parameters
*RootParameterIndex [in]*  
Type: UINT

The slot number for binding.


*BufferLocation [in]*  
Type: D3D12_GPU_VIRTUAL_ADDRESS

The GPU virtual address of the buffer.
D3D12_GPU_VIRTUAL_ADDRESS is a typedef'd alias of UINT64.


### Return value
Type: void

None.

## Requirements

**Header:** d3d12_xs.h or d3d12_x.h  
**Library:** d3d12_xs.lib or d3d12_x.lib  
**Supported Platforms**: Xbox Series consoles and Xbox One family

## See Also

[ID3D12GraphicsCommandList](../gc\reference\graphics\d3d12_xs\interfaces\ID3D12GraphicsCommandList/id3d12graphicscommandlist_xs.md)

