---
author: sdgmiller
title: "D3D12_DISCARD_REGION"
description: "Describes details for the discard-resource operation."
kindex: D3D12_DISCARD_REGION
ms.author: xgdev
ms.topic: reference
edited: 00/00/0000
ms.ghast.git.hash: '0797841e74f7d55cba99a08948b601604799ef07'
ms.ghast.git.reporelativepath: sdk-api-src/content/d3d12/ns-d3d12-d3d12_discard_region.md
ms.ghast.git.repourl: https://github.com/MicrosoftDocs/sdk-api.git
ms.ghast.translator.version: 1
permissioned-type: secret
---

# D3D12_DISCARD_REGION


Describes details for the discard-resource operation.



## Syntax

```cpp
typedef struct D3D12_DISCARD_REGION
{
    UINT NumRects;
    const D3D12_RECT  pRects;
    UINT FirstSubresource;
    UINT NumSubresources;
} D3D12_DISCARD_REGION
```

### Members
*NumRects*  
Type: UINT

The number of rectangles in the array that the <b>pRects</b> member specifies.


*pRects*  
Type: const D3D12_RECT *

An array of <b>D3D12_RECT</b> structures for the rectangles in the resource to discard.
If <b>NULL</b>, [DiscardResource](../interfaces/id3d12graphicscommandlist/methods/id3d12graphicscommandlist_discardresource_public.md) discards the entire resource.


*FirstSubresource*  
Type: UINT

Index of the first subresource in the resource to discard.


*NumSubresources*  
Type: UINT

The number of subresources in the resource to discard.


## Remarks

This structure is used by the [ID3D12GraphicsCommandList::DiscardResource](../interfaces/id3d12graphicscommandlist/methods/id3d12graphicscommandlist_discardresource_public.md) method.


If rectangles are supplied in this structure, the resource must have 2D subresources with all specified subresources the same dimension.

## Requirements

**Header:** d3d12_xs.h or d3d12_x.h  
**Library:** d3d12_xs.lib or d3d12_x.lib  
**Supported Platforms**: Xbox Series consoles and Xbox One family

## See Also

[Core Structures](https://learn.microsoft.com/windows/desktop/direct3d12/direct3d-12-structures)
