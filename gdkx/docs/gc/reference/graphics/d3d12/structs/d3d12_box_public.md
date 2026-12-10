---
author: sdgmiller
title: "D3D12_BOX"
description: "Describes a 3D box."
kindex: D3D12_BOX
ms.author: xgdev
ms.topic: reference
edited: 00/00/0000
ms.ghast.git.hash: aafa2df6082586129bd478821897e9c6bb19bf16
ms.ghast.git.reporelativepath: sdk-api-src/content/d3d12/ns-d3d12-d3d12_box.md
ms.ghast.git.repourl: https://github.com/MicrosoftDocs/sdk-api.git
ms.ghast.translator.version: 1
permissioned-type: secret
---

# D3D12_BOX


Describes a 3D box.



## Syntax

```cpp
typedef struct D3D12_BOX
{
    UINT left;
    UINT top;
    UINT front;
    UINT right;
    UINT bottom;
    UINT back;
} D3D12_BOX
```

### Members
*left*  
Type: UINT

The x position of the left hand side of the box.


*top*  
Type: UINT

The y position of the top of the box.


*front*  
Type: UINT

The z position of the front of the box.


*right*  
Type: UINT

The x position of the right hand side of the box, plus 1. This means that <code>right - left</code> equals the width of the box.


*bottom*  
Type: UINT

The y position of the bottom of the box, plus 1. This means that <code>bottom - top</code> equals the height of the box.


*back*  
Type: UINT

The z position of the back of the box, plus 1. This means that <code>back - front</code> equals the depth of the box.


## Remarks

This structure is used by the methods [WriteToSubresource](../interfaces/id3d12resource/methods/id3d12resource_writetosubresource_public.md), [ReadFromSubresource](../interfaces/id3d12resource/methods/id3d12resource_readfromsubresource_public.md) and [CopyTextureRegion](../interfaces/id3d12graphicscommandlist/methods/id3d12graphicscommandlist_copytextureregion_public.md).

## Requirements

**Header:** d3d12_xs.h or d3d12_x.h  
**Library:** d3d12_xs.lib or d3d12_x.lib  
**Supported Platforms**: Xbox Series consoles and Xbox One family

## See Also

[CD3DX12_BOX](https://learn.microsoft.com/windows/desktop/direct3d12/cd3dx12-box)



[Core Structures](https://learn.microsoft.com/windows/desktop/direct3d12/direct3d-12-structures)
