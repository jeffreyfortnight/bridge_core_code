---
author: sdgmiller
title: "D3D12_RENDER_PASS_RENDER_TARGET_DESC"
description: "Describes bindings (fixed for the duration of the render pass) to one or more render target views (RTVs), as well as their beginning and ending access characteristics."
kindex: D3D12_RENDER_PASS_RENDER_TARGET_DESC
ms.author: xgdev
ms.topic: reference
edited: 00/00/0000
ms.ghast.git.hash: '0797841e74f7d55cba99a08948b601604799ef07'
ms.ghast.git.reporelativepath: sdk-api-src/content/d3d12/ns-d3d12-d3d12_render_pass_render_target_desc.md
ms.ghast.git.repourl: https://github.com/MicrosoftDocs/sdk-api.git
ms.ghast.translator.version: 1
permissioned-type: secret
---

# D3D12_RENDER_PASS_RENDER_TARGET_DESC


Describes bindings (fixed for the duration of the render pass) to one or more render target views (RTVs), as well as their beginning and ending access characteristics.



## Syntax

```cpp
typedef struct D3D12_RENDER_PASS_RENDER_TARGET_DESC
{
    D3D12_CPU_DESCRIPTOR_HANDLE cpuDescriptor;
    D3D12_RENDER_PASS_BEGINNING_ACCESS BeginningAccess;
    D3D12_RENDER_PASS_ENDING_ACCESS EndingAccess;
} D3D12_RENDER_PASS_RENDER_TARGET_DESC
```

### Members
*cpuDescriptor*  
Type: D3D12_CPU_DESCRIPTOR_HANDLE

A [D3D12_CPU_DESCRIPTOR_HANDLE](./d3d12_cpu_descriptor_handle_public.md). The CPU descriptor handle corresponding to the render target view(s) (RTVs).


*BeginningAccess*  
Type: D3D12_RENDER_PASS_BEGINNING_ACCESS

A [D3D12_RENDER_PASS_BEGINNING_ACCESS](./d3d12_render_pass_beginning_access_public.md). The access to the RTV(s) requested at the transition into a render pass.


*EndingAccess*  
Type: D3D12_RENDER_PASS_ENDING_ACCESS

A [D3D12_RENDER_PASS_ENDING_ACCESS](./d3d12_render_pass_ending_access_public.md). The access to the RTV(s) requested at the transition out of a render pass.


## Requirements

**Header:** d3d12_xs.h or d3d12_x.h  
**Library:** d3d12_xs.lib or d3d12_x.lib  
**Supported Platforms**: Xbox Series consoles and Xbox One family

## See Also

[Rendering](https://learn.microsoft.com/windows/desktop/direct3d12/rendering)

