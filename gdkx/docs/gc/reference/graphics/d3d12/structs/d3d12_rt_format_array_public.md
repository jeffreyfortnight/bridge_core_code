---
author: sdgmiller
title: "D3D12_RT_FORMAT_ARRAY"
description: "Wraps an array of render target formats."
kindex: D3D12_RT_FORMAT_ARRAY
ms.author: xgdev
ms.topic: reference
edited: 00/00/0000
ms.ghast.git.hash: 76216716ea0b4912c8905eaa4aa1b0c91c33d0a9
ms.ghast.git.reporelativepath: sdk-api-src/content/d3d12/ns-d3d12-d3d12_rt_format_array.md
ms.ghast.git.repourl: https://github.com/MicrosoftDocs/sdk-api.git
ms.ghast.translator.version: 1
permissioned-type: secret
---

# D3D12_RT_FORMAT_ARRAY


Wraps an array of render target formats.



## Syntax

```cpp
typedef struct D3D12_RT_FORMAT_ARRAY
{
    DXGI_FORMAT RTFormats;
    UINT NumRenderTargets;
} D3D12_RT_FORMAT_ARRAY
```

### Members
*RTFormats*  
Type: DXGI_FORMAT[8]

Specifies a fixed-size array of DXGI_FORMAT values that define the format of up to 8 render targets.


*NumRenderTargets*  
Type: UINT

Specifies the number of render target formats stored in the array.


## Remarks

This structure is primarily intended to be used when creating pipeline state stream descriptions that contain multiple contiguous render target format descriptions.

## Requirements

**Header:** d3d12_xs.h or d3d12_x.h  
**Library:** d3d12_xs.lib or d3d12_x.lib  
**Supported Platforms**: Xbox Series consoles and Xbox One family

## See Also

[Core Structures](https://learn.microsoft.com/windows/desktop/direct3d12/direct3d-12-structures)