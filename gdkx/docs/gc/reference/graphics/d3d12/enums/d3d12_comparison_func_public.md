---
author: sdgmiller
title: "D3D12_COMPARISON_FUNC"
description: "Specifies comparison options."
kindex: D3D12_COMPARISON_FUNC
ms.author: xgdev
ms.topic: reference
edited: 00/00/0000
ms.ghast.git.hash: d3f9c3c32d73331b5f1479977942140bf8f5dafc
ms.ghast.git.reporelativepath: sdk-api-src/content/d3d12/ne-d3d12-d3d12_comparison_func.md
ms.ghast.git.repourl: https://github.com/MicrosoftDocs/sdk-api.git
ms.ghast.translator.version: 1
permissioned-type: secret
---

# D3D12_COMPARISON_FUNC


Specifies comparison options.



## Syntax

```cpp
typedef enum D3D12_COMPARISON_FUNC
{
    D3D12_COMPARISON_FUNC_NEVER = 1,
    D3D12_COMPARISON_FUNC_LESS = 2,
    D3D12_COMPARISON_FUNC_EQUAL = 3,
    D3D12_COMPARISON_FUNC_LESS_EQUAL = 4,
    D3D12_COMPARISON_FUNC_GREATER = 5,
    D3D12_COMPARISON_FUNC_NOT_EQUAL = 6,
    D3D12_COMPARISON_FUNC_GREATER_EQUAL = 7,
    D3D12_COMPARISON_FUNC_ALWAYS = 8
} D3D12_COMPARISON_FUNC
```

## Constants

| Constant | Description |
| --- | --- |
| D3D12_COMPARISON_FUNC_NEVER | Never pass the comparison.  |
| D3D12_COMPARISON_FUNC_LESS | If the source data is less than the destination data, the comparison passes.  |
| D3D12_COMPARISON_FUNC_EQUAL | If the source data is equal to the destination data, the comparison passes.  |
| D3D12_COMPARISON_FUNC_LESS_EQUAL | If the source data is less than or equal to the destination data, the comparison passes.  |
| D3D12_COMPARISON_FUNC_GREATER | If the source data is greater than the destination data, the comparison passes.  |
| D3D12_COMPARISON_FUNC_NOT_EQUAL | If the source data is not equal to the destination data, the comparison passes.  |
| D3D12_COMPARISON_FUNC_GREATER_EQUAL | If the source data is greater than or equal to the destination data, the comparison passes.  |
| D3D12_COMPARISON_FUNC_ALWAYS | Always pass the comparison.  |

## Remarks

A comparison option determines how the runtime compares source (new) data against destination (existing) data before storing the new data. The comparison option is declared in a description before an object is created. The API allows you to set a comparison option for 

* a depth-stencil buffer ([D3D12_DEPTH_STENCIL_DESC](../structs/d3d12_depth_stencil_desc_public.md))
* depth-stencil operations ([D3D12_DEPTH_STENCILOP_DESC](../structs/d3d12_depth_stencilop_desc_public.md))
* sampler state ([D3D12_SAMPLER_DESC](../structs/d3d12_sampler_desc_public.md))

## Requirements

**Header:** d3d12_xs.h or d3d12_x.h  
**Library:** d3d12_xs.lib or d3d12_x.lib  
**Supported Platforms**: Xbox Series consoles and Xbox One family

## See Also

[CD3DX12_DEPTH_STENCIL_DESC](https://learn.microsoft.com/windows/desktop/direct3d12/cd3dx12-depth-stencil-desc)



[Core Enumerations](https://learn.microsoft.com/windows/desktop/direct3d12/direct3d-12-enumerations)
