---
author: sdgmiller
title: "D3D12_RENDER_PASS_ENDING_ACCESS_RESOLVE_SUBRESOURCE_PARAMETERS"
description: "Describes the subresources involved in resolving at the conclusion of a render pass."
kindex: D3D12_RENDER_PASS_ENDING_ACCESS_RESOLVE_SUBRESOURCE_PARAMETERS
ms.author: xgdev
ms.topic: reference
edited: 00/00/0000
ms.ghast.git.hash: '0797841e74f7d55cba99a08948b601604799ef07'
ms.ghast.git.reporelativepath: sdk-api-src/content/d3d12/ns-d3d12-d3d12_render_pass_ending_access_resolve_subresource_parameters.md
ms.ghast.git.repourl: https://github.com/MicrosoftDocs/sdk-api.git
ms.ghast.translator.version: 1
permissioned-type: secret
---

# D3D12_RENDER_PASS_ENDING_ACCESS_RESOLVE_SUBRESOURCE_PARAMETERS


Describes the subresources involved in resolving at the conclusion of a render pass.



## Syntax

```cpp
typedef struct D3D12_RENDER_PASS_ENDING_ACCESS_RESOLVE_SUBRESOURCE_PARAMETERS
{
    UINT SrcSubresource;
    UINT DstSubresource;
    UINT DstX;
    UINT DstY;
    D3D12_RECT SrcRect;
} D3D12_RENDER_PASS_ENDING_ACCESS_RESOLVE_SUBRESOURCE_PARAMETERS
```

### Members
*SrcSubresource*  
Type: UINT

A <b>UINT</b>. The source subresource.


*DstSubresource*  
Type: UINT

A <b>UINT</b>. The destination subresource.


*DstX*  
Type: UINT

A <b>UINT</b>. The x coordinate within the destination subresource.


*DstY*  
Type: UINT

A <b>UINT</b>. The y coordinate within the destination subresource.


*SrcRect*  
Type: D3D12_RECT

A [D3D12_RECT](https://learn.microsoft.com/windows/desktop/direct3d12/d3d12-rect). The rectangle within the source subresource.


## Requirements

**Header:** d3d12_xs.h or d3d12_x.h  
**Library:** d3d12_xs.lib or d3d12_x.lib  
**Supported Platforms**: Xbox Series consoles and Xbox One family

## See Also

[Rendering](https://learn.microsoft.com/windows/desktop/direct3d12/rendering)