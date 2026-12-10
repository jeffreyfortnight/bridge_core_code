---
author: sdgmiller
title: "D3D12_DRAW_INDEXED_ARGUMENTS"
description: "Describes parameters for drawing indexed instances."
kindex: D3D12_DRAW_INDEXED_ARGUMENTS
ms.author: xgdev
ms.topic: reference
edited: 00/00/0000
ms.ghast.git.hash: '0797841e74f7d55cba99a08948b601604799ef07'
ms.ghast.git.reporelativepath: sdk-api-src/content/d3d12/ns-d3d12-d3d12_draw_indexed_arguments.md
ms.ghast.git.repourl: https://github.com/MicrosoftDocs/sdk-api.git
ms.ghast.translator.version: 1
permissioned-type: secret
---

# D3D12_DRAW_INDEXED_ARGUMENTS


Describes parameters for drawing indexed instances.



## Syntax

```cpp
typedef struct D3D12_DRAW_INDEXED_ARGUMENTS
{
    UINT IndexCountPerInstance;
    UINT InstanceCount;
    UINT StartIndexLocation;
    INT BaseVertexLocation;
    UINT StartInstanceLocation;
} D3D12_DRAW_INDEXED_ARGUMENTS
```

### Members
*IndexCountPerInstance*  
Type: UINT

The number of indices read from the index buffer for each instance.


*InstanceCount*  
Type: UINT

The number of instances to draw.


*StartIndexLocation*  
Type: UINT

The location of the first index read by the GPU from the index buffer.


*BaseVertexLocation*  
Type: INT

A value added to each index before reading a vertex from the vertex buffer.


*StartInstanceLocation*  
Type: UINT

A value added to each index before reading per-instance data from a vertex buffer.


## Remarks

The members of this structure serve the same purpose as the parameters of
[DrawIndexedInstanced](../interfaces/id3d12graphicscommandlist/methods/id3d12graphicscommandlist_drawindexedinstanced_public.md).

## Requirements

**Header:** d3d12_xs.h or d3d12_x.h  
**Library:** d3d12_xs.lib or d3d12_x.lib  
**Supported Platforms**: Xbox Series consoles and Xbox One family

## See Also

[Core Structures](https://learn.microsoft.com/windows/desktop/direct3d12/direct3d-12-structures)
