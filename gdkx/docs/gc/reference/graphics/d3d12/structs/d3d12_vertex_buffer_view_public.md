---
author: sdgmiller
title: "D3D12_VERTEX_BUFFER_VIEW"
description: "Describes a vertex buffer view."
kindex: D3D12_VERTEX_BUFFER_VIEW
ms.author: xgdev
ms.topic: reference
edited: 00/00/0000
ms.ghast.git.hash: '0797841e74f7d55cba99a08948b601604799ef07'
ms.ghast.git.reporelativepath: sdk-api-src/content/d3d12/ns-d3d12-d3d12_vertex_buffer_view.md
ms.ghast.git.repourl: https://github.com/MicrosoftDocs/sdk-api.git
ms.ghast.translator.version: 1
permissioned-type: secret
---

# D3D12_VERTEX_BUFFER_VIEW


Describes a vertex buffer view.



## Syntax

```cpp
typedef struct D3D12_VERTEX_BUFFER_VIEW
{
    D3D12_GPU_VIRTUAL_ADDRESS BufferLocation;
    UINT SizeInBytes;
    UINT StrideInBytes;
} D3D12_VERTEX_BUFFER_VIEW
```

### Members
*BufferLocation*  
Type: D3D12_GPU_VIRTUAL_ADDRESS

Specifies a D3D12_GPU_VIRTUAL_ADDRESS that identifies the address of the buffer.


*SizeInBytes*  
Type: UINT

Specifies the size in bytes of the buffer.


*StrideInBytes*  
Type: UINT

Specifies the size in bytes of each vertex entry.


## Remarks

Use this structure with the [IASetVertexBuffers](../interfaces/id3d12graphicscommandlist/methods/id3d12graphicscommandlist_iasetvertexbuffers_public.md) method.

## Requirements

**Header:** d3d12_xs.h or d3d12_x.h  
**Library:** d3d12_xs.lib or d3d12_x.lib  
**Supported Platforms**: Xbox Series consoles and Xbox One family

## See Also

[Core Structures](https://learn.microsoft.com/windows/desktop/direct3d12/direct3d-12-structures)
