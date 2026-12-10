---
author: sdgmiller
title: "D3D12_RENDER_PASS_ENDING_ACCESS"
description: "Describes the access to resource(s) that is requested by an application at the transition out of a render pass."
kindex: D3D12_RENDER_PASS_ENDING_ACCESS
ms.author: xgdev
ms.topic: reference
edited: 00/00/0000
ms.ghast.git.hash: '0797841e74f7d55cba99a08948b601604799ef07'
ms.ghast.git.reporelativepath: sdk-api-src/content/d3d12/ns-d3d12-d3d12_render_pass_ending_access.md
ms.ghast.git.repourl: https://github.com/MicrosoftDocs/sdk-api.git
ms.ghast.translator.version: 1
permissioned-type: secret
---

# D3D12_RENDER_PASS_ENDING_ACCESS


Describes the access to resource(s) that is requested by an application at the transition out of a render pass.



## Syntax

```cpp
typedef struct D3D12_RENDER_PASS_ENDING_ACCESS
{
    D3D12_RENDER_PASS_ENDING_ACCESS_TYPE Type;
    D3D12_RENDER_PASS_ENDING_ACCESS_RESOLVE_PARAMETERS Resolve;
} D3D12_RENDER_PASS_ENDING_ACCESS
```

### Members
*Type*  
Type: D3D12_RENDER_PASS_ENDING_ACCESS_TYPE

A [D3D12_RENDER_PASS_ENDING_ACCESS_TYPE](../enums/d3d12_render_pass_ending_access_type_public.md). The type of access being requested.


*Resolve*  
Type: D3D12_RENDER_PASS_ENDING_ACCESS_RESOLVE_PARAMETERS

A [D3D12_RENDER_PASS_ENDING_ACCESS_RESOLVE_PARAMETERS](./d3d12_render_pass_ending_access_resolve_parameters_public.md). Appropriate when  <b>Type</b> is [D3D12_RENDER_PASS_ENDING_ACCESS_TYPE_RESOLVE](../enums/d3d12_render_pass_ending_access_type_public.md). Description of the resource to resolve to.


## Requirements

**Header:** d3d12_xs.h or d3d12_x.h  
**Library:** d3d12_xs.lib or d3d12_x.lib  
**Supported Platforms**: Xbox Series consoles and Xbox One family

## See Also

[Rendering](https://learn.microsoft.com/windows/desktop/direct3d12/rendering)

