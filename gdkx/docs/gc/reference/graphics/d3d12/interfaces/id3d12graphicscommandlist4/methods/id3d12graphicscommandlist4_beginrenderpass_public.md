---
author: sdgmiller
title: "BeginRenderPass (Xbox Series consoles)"
description: "Marks the beginning of a render pass by binding a set of output resources for the duration of the render pass. These bindings are to one or more render target views (RTVs), and/or to a depth stencil view (DSV)."
kindex: ID3D12GraphicsCommandList4::BeginRenderPass
ms.author: xgdev
ms.topic: reference
edited: 00/00/0000
ms.ghast.git.hash: 853cad16578c3a1fcfd7118e9bc2afe836df1a36
ms.ghast.git.reporelativepath: sdk-api-src/content/d3d12/nf-d3d12-id3d12graphicscommandlist4-beginrenderpass.md
ms.ghast.git.repourl: https://github.com/MicrosoftDocs/sdk-api.git
ms.ghast.translator.version: 1
permissioned-type: secret
---

# ID3D12GraphicsCommandList4::BeginRenderPass (Xbox Series consoles)  


Marks the beginning of a render pass by binding a set of output resources for the duration of the render pass. These bindings are to one or more render target views (RTVs), and/or to a depth stencil view (DSV).


## Syntax

```cpp
void BeginRenderPass(
    UINT NumRenderTargets,
    const D3D12_RENDER_PASS_RENDER_TARGET_DESC  pRenderTargets,
    const D3D12_RENDER_PASS_DEPTH_STENCIL_DESC  pDepthStencil,
    D3D12_RENDER_PASS_FLAGS Flags
)
```

### Parameters
*NumRenderTargets*  
Type: UINT

A <b>UINT</b>. The number of render targets being bound.


*pRenderTargets*  
Type: const D3D12_RENDER_PASS_RENDER_TARGET_DESC *

A pointer to a constant [D3D12_RENDER_PASS_RENDER_TARGET_DESC](../../../structs/d3d12_render_pass_render_target_desc_public.md), which describes bindings (fixed for the duration of the render pass) to one or more render target views (RTVs), as well as their beginning and ending access characteristics.


*pDepthStencil*  
Type: const D3D12_RENDER_PASS_DEPTH_STENCIL_DESC *

A pointer to a constant [D3D12_RENDER_PASS_DEPTH_STENCIL_DESC](../../../structs/d3d12_render_pass_depth_stencil_desc_public.md), which describes a binding (fixed for the duration of the render pass) to a depth stencil view (DSV), as well as its beginning and ending access characteristics.


*Flags*  
Type: D3D12_RENDER_PASS_FLAGS

A [D3D12_RENDER_PASS_FLAGS](../../../enums/d3d12_render_pass_flags_public.md). The nature/requirements of the render pass; for example, whether it is a suspending or a resuming render pass, or whether it wants to write to unordered access view(s).


### Return value
Type: void

None.

## Requirements

**Header:** d3d12_xs.h  
**Library:** d3d12_xs.lib  
**Supported Platforms**: Xbox Series consoles

## See Also

[EndRenderPass](../gc\reference\graphics\d3d12_x\interfaces\id3d12graphicscommandlist/id3d12graphicscommandlist.md)

[ID3D12GraphicsCommandList4](../gc\reference\graphics\d3d12_xs\interfaces\ID3D12GraphicsCommandList4/id3d12graphicscommandlist4.md)

[Rendering](https://learn.microsoft.com/windows/win32/direct3d12/rendering)


