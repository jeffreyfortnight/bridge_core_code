---
author: sdgmiller
title: "D3D12_DRAW_ARGUMENTS"
description: "Describes parameters for drawing instances."
kindex: D3D12_DRAW_ARGUMENTS
ms.author: xgdev
ms.topic: reference
edited: 00/00/0000
ms.ghast.git.hash: '0797841e74f7d55cba99a08948b601604799ef07'
ms.ghast.git.reporelativepath: sdk-api-src/content/d3d12/ns-d3d12-d3d12_draw_arguments.md
ms.ghast.git.repourl: https://github.com/MicrosoftDocs/sdk-api.git
ms.ghast.translator.version: 1
permissioned-type: secret
---

# D3D12_DRAW_ARGUMENTS


Describes parameters for drawing instances.



## Syntax

```cpp
typedef struct D3D12_DRAW_ARGUMENTS
{
    UINT VertexCountPerInstance;
    UINT InstanceCount;
    UINT StartVertexLocation;
    UINT StartInstanceLocation;
} D3D12_DRAW_ARGUMENTS
```

### Members
*VertexCountPerInstance*  
Type: UINT

Specifies the number of vertices to draw, per instance.


*InstanceCount*  
Type: UINT

Specifies the number of instances.


*StartVertexLocation*  
Type: UINT

Specifies an index to the first vertex to start drawing from.


*StartInstanceLocation*  
Type: UINT

Specifies an index to the first instance to start drawing from.


## Remarks

The members of this structure serve the same purpose as the parameters of  [DrawInstanced](../interfaces/id3d12graphicscommandlist/methods/id3d12graphicscommandlist_drawinstanced_public.md).

## Requirements

**Header:** d3d12_xs.h or d3d12_x.h  
**Library:** d3d12_xs.lib or d3d12_x.lib  
**Supported Platforms**: Xbox Series consoles and Xbox One family

## See Also

[Core Structures](https://learn.microsoft.com/windows/desktop/direct3d12/direct3d-12-structures)
