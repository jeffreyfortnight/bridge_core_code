---
author: sdgmiller
title: "IASetVertexBuffers"
description: "Sets a CPU descriptor handle for the vertex buffers."
kindex: ID3D12GraphicsCommandList::IASetVertexBuffers
ms.author: xgdev
ms.topic: reference
edited: 00/00/0000
ms.ghast.git.hash: '0797841e74f7d55cba99a08948b601604799ef07'
ms.ghast.git.reporelativepath: sdk-api-src/content/d3d12/nf-d3d12-id3d12graphicscommandlist-iasetvertexbuffers.md
ms.ghast.git.repourl: https://github.com/MicrosoftDocs/sdk-api.git
ms.ghast.translator.version: 1
permissioned-type: secret
---

# ID3D12GraphicsCommandList::IASetVertexBuffers


Sets a CPU descriptor handle for the vertex buffers.


## Syntax

```cpp
void IASetVertexBuffers(
    UINT StartSlot,
    UINT NumViews,
    const D3D12_VERTEX_BUFFER_VIEW  pViews
)
```

### Parameters
*StartSlot [in]*  
Type: UINT

Index into the device's zero-based array to begin setting vertex buffers.


*NumViews [in]*  
Type: UINT

The number of views in the <i>pViews</i> array.


*pViews [in, optional]*  
Type: const D3D12_VERTEX_BUFFER_VIEW *

Specifies the vertex buffer views in an array of [D3D12_VERTEX_BUFFER_VIEW](../../../structs/d3d12_vertex_buffer_view_public.md) structures.


### Return value
Type: void

None.

## Requirements

**Header:** d3d12_xs.h or d3d12_x.h  
**Library:** d3d12_xs.lib or d3d12_x.lib  
**Supported Platforms**: Xbox Series consoles and Xbox One family

## See Also

[IASetIndexBuffer](../gc\reference\graphics\d3d12_x\interfaces\id3d12graphicscommandlist/id3d12graphicscommandlist.md)



[ID3D12GraphicsCommandList](../gc\reference\graphics\d3d12_xs\interfaces\ID3D12GraphicsCommandList/id3d12graphicscommandlist_xs.md)


