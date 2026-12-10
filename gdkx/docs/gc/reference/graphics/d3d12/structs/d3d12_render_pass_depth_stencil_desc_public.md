---
author: sdgmiller
title: "D3D12_RENDER_PASS_DEPTH_STENCIL_DESC"
description: "Describes a binding (fixed for the duration of the render pass) to a depth stencil view (DSV), as well as its beginning and ending access characteristics."
kindex: D3D12_RENDER_PASS_DEPTH_STENCIL_DESC
ms.author: xgdev
ms.topic: reference
edited: 00/00/0000
ms.ghast.git.hash: '0797841e74f7d55cba99a08948b601604799ef07'
ms.ghast.git.reporelativepath: sdk-api-src/content/d3d12/ns-d3d12-d3d12_render_pass_depth_stencil_desc.md
ms.ghast.git.repourl: https://github.com/MicrosoftDocs/sdk-api.git
ms.ghast.translator.version: 1
permissioned-type: secret
---

# D3D12_RENDER_PASS_DEPTH_STENCIL_DESC


Describes a binding (fixed for the duration of the render pass) to a depth stencil view (DSV), as well as its beginning and ending access characteristics.



## Syntax

```cpp
typedef struct D3D12_RENDER_PASS_DEPTH_STENCIL_DESC
{
    D3D12_CPU_DESCRIPTOR_HANDLE cpuDescriptor;
    D3D12_RENDER_PASS_BEGINNING_ACCESS DepthBeginningAccess;
    D3D12_RENDER_PASS_BEGINNING_ACCESS StencilBeginningAccess;
    D3D12_RENDER_PASS_ENDING_ACCESS DepthEndingAccess;
    D3D12_RENDER_PASS_ENDING_ACCESS StencilEndingAccess;
} D3D12_RENDER_PASS_DEPTH_STENCIL_DESC
```

### Members
*cpuDescriptor*  
Type: D3D12_CPU_DESCRIPTOR_HANDLE

A [D3D12_CPU_DESCRIPTOR_HANDLE](./d3d12_cpu_descriptor_handle_public.md). The CPU descriptor handle corresponding to the depth stencil view (DSV).


*DepthBeginningAccess*  
Type: D3D12_RENDER_PASS_BEGINNING_ACCESS

A [D3D12_RENDER_PASS_BEGINNING_ACCESS](./d3d12_render_pass_beginning_access_public.md). The access to the depth buffer requested at the transition into a render pass.


*StencilBeginningAccess*  
Type: D3D12_RENDER_PASS_BEGINNING_ACCESS

A [D3D12_RENDER_PASS_BEGINNING_ACCESS](./d3d12_render_pass_beginning_access_public.md). The access to the stencil buffer requested at the transition into a render pass.


*DepthEndingAccess*  
Type: D3D12_RENDER_PASS_ENDING_ACCESS

A [D3D12_RENDER_PASS_ENDING_ACCESS](./d3d12_render_pass_ending_access_public.md). The access to the depth buffer requested at the transition out of a render pass.


*StencilEndingAccess*  
Type: D3D12_RENDER_PASS_ENDING_ACCESS

A [D3D12_RENDER_PASS_ENDING_ACCESS](./d3d12_render_pass_ending_access_public.md). The access to the stencil buffer requested at the transition out of a render pass.


## Requirements

**Header:** d3d12_xs.h or d3d12_x.h  
**Library:** d3d12_xs.lib or d3d12_x.lib  
**Supported Platforms**: Xbox Series consoles and Xbox One family

## See Also

[Rendering](https://learn.microsoft.com/windows/desktop/direct3d12/rendering)

