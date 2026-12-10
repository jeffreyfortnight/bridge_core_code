---
author: sdgmiller
title: "D3D12_RENDER_PASS_ENDING_ACCESS_RESOLVE_PARAMETERS"
description: "Describes a resource to resolve to at the conclusion of a render pass."
kindex: D3D12_RENDER_PASS_ENDING_ACCESS_RESOLVE_PARAMETERS
ms.author: xgdev
ms.topic: reference
edited: 00/00/0000
ms.ghast.git.hash: '0797841e74f7d55cba99a08948b601604799ef07'
ms.ghast.git.reporelativepath: sdk-api-src/content/d3d12/ns-d3d12-d3d12_render_pass_ending_access_resolve_parameters.md
ms.ghast.git.repourl: https://github.com/MicrosoftDocs/sdk-api.git
ms.ghast.translator.version: 1
permissioned-type: secret
---

# D3D12_RENDER_PASS_ENDING_ACCESS_RESOLVE_PARAMETERS


Describes a resource to resolve to at the conclusion of a render pass.



## Syntax

```cpp
typedef struct D3D12_RENDER_PASS_ENDING_ACCESS_RESOLVE_PARAMETERS
{
    ID3D12Resource  pSrcResource;
    ID3D12Resource  pDstResource;
    UINT SubresourceCount;
    const D3D12_RENDER_PASS_ENDING_ACCESS_RESOLVE_SUBRESOURCE_PARAMETERS  pSubresourceParameters;
    DXGI_FORMAT Format;
    D3D12_RESOLVE_MODE ResolveMode;
    BOOL PreserveResolveSource;
} D3D12_RENDER_PASS_ENDING_ACCESS_RESOLVE_PARAMETERS
```

### Members
*pSrcResource*  
Type: ID3D12Resource *

A pointer to an [ID3D12Resource](../../d3d12_xs/interfaces/ID3D12Resource/id3d12resource_xs.md). The source resource.


*pDstResource*  
Type: ID3D12Resource *

A pointer to an [ID3D12Resource](../../d3d12_xs/interfaces/ID3D12Resource/id3d12resource_xs.md). The destination resource.


*SubresourceCount*  
Type: UINT

A <b>UINT</b>. The number of subresources.


*pSubresourceParameters*  
Type: const D3D12_RENDER_PASS_ENDING_ACCESS_RESOLVE_SUBRESOURCE_PARAMETERS *

A pointer to a constant array of [D3D12_RENDER_PASS_ENDING_ACCESS_RESOLVE_SUBRESOURCE_PARAMETERS](./d3d12_render_pass_ending_access_resolve_subresource_parameters_public.md). These subresources can be a subset of the render target's array slices, but you can't target subresources that aren't part of the render target view (RTV) or the depth/stencil view (DSV).

> **Note:**  
> This pointer is directly referenced by the command list, and the memory for this array must remain alive and intact until [EndRenderPass](../interfaces/id3d12graphicscommandlist4/methods/id3d12graphicscommandlist4_endrenderpass_public.md) is called.


*Format*  
Type: DXGI_FORMAT

A [DXGI_FORMAT](https://learn.microsoft.com/windows/desktop/api/dxgiformat/ne-dxgiformat-dxgi_format). The data format of the resources.


*ResolveMode*  
Type: D3D12_RESOLVE_MODE

A [D3D12_RESOLVE_MODE](../enums/d3d12_resolve_mode_public.md). The resolve operation.


*PreserveResolveSource*  
Type: BOOL

A <b>BOOL</b>. <b>TRUE</b> to preserve the resolve source, otherwise <b>FALSE</b>.


## Requirements

**Header:** d3d12_xs.h or d3d12_x.h  
**Library:** d3d12_xs.lib or d3d12_x.lib  
**Supported Platforms**: Xbox Series consoles and Xbox One family

## See Also

[Rendering](https://learn.microsoft.com/windows/desktop/direct3d12/rendering)

