---
author: sdgmiller
title: "D3D12_VIEWPORT"
description: "Describes the dimensions of a viewport."
kindex: D3D12_VIEWPORT
ms.author: xgdev
ms.topic: reference
edited: 00/00/0000
ms.ghast.git.hash: '0797841e74f7d55cba99a08948b601604799ef07'
ms.ghast.git.reporelativepath: sdk-api-src/content/d3d12/ns-d3d12-d3d12_viewport.md
ms.ghast.git.repourl: https://github.com/MicrosoftDocs/sdk-api.git
ms.ghast.translator.version: 1
permissioned-type: secret
---

# D3D12_VIEWPORT


Describes the dimensions of a viewport.



## Syntax

```cpp
typedef struct D3D12_VIEWPORT
{
    FLOAT TopLeftX;
    FLOAT TopLeftY;
    FLOAT Width;
    FLOAT Height;
    FLOAT MinDepth;
    FLOAT MaxDepth;
} D3D12_VIEWPORT
```

### Members
*TopLeftX*  
Type: FLOAT

X position of the left hand side of the viewport.


*TopLeftY*  
Type: FLOAT

Y position of the top of the viewport.


*Width*  
Type: FLOAT

Width of the viewport.


*Height*  
Type: FLOAT

Height of the viewport.


*MinDepth*  
Type: FLOAT

Minimum depth of the viewport. Ranges between 0 and 1.


*MaxDepth*  
Type: FLOAT

Maximum depth of the viewport. Ranges between 0 and 1.


## Remarks

Pass an array of these structures to the <i>pViewports</i> parameter  in a call to  [ID3D12GraphicsCommandList::RSSetViewports](../interfaces/id3d12graphicscommandlist/methods/id3d12graphicscommandlist_rssetviewports_public.md) to set viewports for the display.

## Requirements

**Header:** d3d12_xs.h or d3d12_x.h  
**Library:** d3d12_xs.lib or d3d12_x.lib  
**Supported Platforms**: Xbox Series consoles and Xbox One family

## See Also

[Core Structures](https://learn.microsoft.com/windows/desktop/direct3d12/direct3d-12-structures)
