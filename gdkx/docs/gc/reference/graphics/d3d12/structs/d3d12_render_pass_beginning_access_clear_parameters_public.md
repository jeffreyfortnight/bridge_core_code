---
author: sdgmiller
title: "D3D12_RENDER_PASS_BEGINNING_ACCESS_CLEAR_PARAMETERS"
description: "Describes the clear value to which resource(s) should be cleared at the beginning of a render pass."
kindex: D3D12_RENDER_PASS_BEGINNING_ACCESS_CLEAR_PARAMETERS
ms.author: xgdev
ms.topic: reference
edited: 00/00/0000
ms.ghast.git.hash: '0797841e74f7d55cba99a08948b601604799ef07'
ms.ghast.git.reporelativepath: sdk-api-src/content/d3d12/ns-d3d12-d3d12_render_pass_beginning_access_clear_parameters.md
ms.ghast.git.repourl: https://github.com/MicrosoftDocs/sdk-api.git
ms.ghast.translator.version: 1
permissioned-type: secret
---

# D3D12_RENDER_PASS_BEGINNING_ACCESS_CLEAR_PARAMETERS


Describes the clear value to which resource(s) should be cleared at the beginning of a render pass.



## Syntax

```cpp
typedef struct D3D12_RENDER_PASS_BEGINNING_ACCESS_CLEAR_PARAMETERS
{
    D3D12_CLEAR_VALUE ClearValue;
} D3D12_RENDER_PASS_BEGINNING_ACCESS_CLEAR_PARAMETERS
```

### Members
*ClearValue*  
Type: D3D12_CLEAR_VALUE

A  [D3D12_CLEAR_VALUE](./d3d12_clear_value_public.md). The clear value to which the resource(s) should be cleared.


## Requirements

**Header:** d3d12_xs.h or d3d12_x.h  
**Library:** d3d12_xs.lib or d3d12_x.lib  
**Supported Platforms**: Xbox Series consoles and Xbox One family

## See Also

[Rendering](https://learn.microsoft.com/windows/desktop/direct3d12/rendering)

