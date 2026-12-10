---
author: sdgmiller
title: "D3D12_MIP_REGION"
description: "Describes the dimensions of a mip region."
kindex: D3D12_MIP_REGION
ms.author: xgdev
ms.topic: reference
edited: 00/00/0000
ms.ghast.git.hash: 586165cc8a117fdce141de4c8a3b4bb8be9d7cae
ms.ghast.git.reporelativepath: sdk-api-src/content/d3d12/ns-d3d12-d3d12_mip_region.md
ms.ghast.git.repourl: https://github.com/MicrosoftDocs/sdk-api.git
ms.ghast.translator.version: 1
permissioned-type: secret
---

# D3D12_MIP_REGION


Describes the dimensions of a mip region.



## Syntax

```cpp
typedef struct D3D12_MIP_REGION
{
    UINT Width;
    UINT Height;
    UINT Depth;
} D3D12_MIP_REGION
```

### Members
*Width*  
Type: UINT

The width of the mip region.


*Height*  
Type: UINT

The height of the mip region.


*Depth*  
Type: UINT

The depth of the mip region.


## Remarks

## Requirements

**Header:** d3d12_x.h  
**Library:** d3d12_x.lib  
**Supported Platforms**: Xbox One family

## See Also

* [Sampler feedback specification](https://microsoft.github.io/DirectX-Specs/d3d/SamplerFeedback.html)