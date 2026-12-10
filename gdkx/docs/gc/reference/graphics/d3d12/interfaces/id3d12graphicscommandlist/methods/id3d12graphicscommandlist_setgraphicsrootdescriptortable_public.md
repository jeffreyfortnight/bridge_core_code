---
author: sdgmiller
title: "SetGraphicsRootDescriptorTable"
description: "Sets a descriptor table into the graphics root signature."
kindex: ID3D12GraphicsCommandList::SetGraphicsRootDescriptorTable
ms.author: xgdev
ms.topic: reference
edited: 00/00/0000
ms.ghast.git.hash: '0797841e74f7d55cba99a08948b601604799ef07'
ms.ghast.git.reporelativepath: sdk-api-src/content/d3d12/nf-d3d12-id3d12graphicscommandlist-setgraphicsrootdescriptortable.md
ms.ghast.git.repourl: https://github.com/MicrosoftDocs/sdk-api.git
ms.ghast.translator.version: 1
permissioned-type: secret
---

# ID3D12GraphicsCommandList::SetGraphicsRootDescriptorTable


Sets a descriptor table into the graphics root signature.


## Syntax

```cpp
void SetGraphicsRootDescriptorTable(
    UINT RootParameterIndex,
    D3D12_GPU_DESCRIPTOR_HANDLE BaseDescriptor
)
```

### Parameters
*RootParameterIndex [in]*  
Type: UINT

The slot number for binding.


*BaseDescriptor [in]*  
Type: D3D12_GPU_DESCRIPTOR_HANDLE

A GPU_descriptor_handle object for the base descriptor to set.


### Return value
Type: void

None.

## Requirements

**Header:** d3d12_xs.h or d3d12_x.h  
**Library:** d3d12_xs.lib or d3d12_x.lib  
**Supported Platforms**: Xbox Series consoles and Xbox One family

## See Also

[ID3D12GraphicsCommandList](../gc\reference\graphics\d3d12_xs\interfaces\ID3D12GraphicsCommandList/id3d12graphicscommandlist_xs.md)

