---
author: sdgmiller
title: "D3D12_RENDER_PASS_BEGINNING_ACCESS"
description: "Describes the access to resource(s) that is requested by an application at the transition into a render pass."
kindex: D3D12_RENDER_PASS_BEGINNING_ACCESS
ms.author: xgdev
ms.topic: reference
edited: 00/00/0000
ms.ghast.git.hash: 853cad16578c3a1fcfd7118e9bc2afe836df1a36
ms.ghast.git.reporelativepath: sdk-api-src/content/d3d12/ns-d3d12-d3d12_render_pass_beginning_access.md
ms.ghast.git.repourl: https://github.com/MicrosoftDocs/sdk-api.git
ms.ghast.translator.version: 1
permissioned-type: secret
---

# D3D12_RENDER_PASS_BEGINNING_ACCESS


Describes the access to resource(s) that is requested by an application at the transition into a render pass.



## Syntax

```cpp
typedef struct D3D12_RENDER_PASS_BEGINNING_ACCESS
{
    D3D12_RENDER_PASS_BEGINNING_ACCESS_TYPE Type;
    D3D12_RENDER_PASS_BEGINNING_ACCESS_CLEAR_PARAMETERS Clear;
} D3D12_RENDER_PASS_BEGINNING_ACCESS
```

### Members
*Type*  
Type: D3D12_RENDER_PASS_BEGINNING_ACCESS_TYPE

A [D3D12_RENDER_PASS_BEGINNING_ACCESS_TYPE](../enums/d3d12_render_pass_beginning_access_type_public.md). The type of access being requested.


*Clear*  
Type: D3D12_RENDER_PASS_BEGINNING_ACCESS_CLEAR_PARAMETERS

A [D3D12_RENDER_PASS_BEGINNING_ACCESS_CLEAR_PARAMETERS](./d3d12_render_pass_beginning_access_clear_parameters_public.md). Appropriate when  <b>Type</b> is [D3D12_RENDER_PASS_BEGINNING_ACCESS_TYPE_CLEAR](../enums/d3d12_render_pass_beginning_access_type_public.md). The clear value to which resource(s) should be cleared.


## Requirements

**Header:** d3d12_xs.h or d3d12_x.h  
**Library:** d3d12_xs.lib or d3d12_x.lib  
**Supported Platforms**: Xbox Series consoles and Xbox One family

## See Also

[Rendering](https://learn.microsoft.com/windows/win32/direct3d12/rendering)

