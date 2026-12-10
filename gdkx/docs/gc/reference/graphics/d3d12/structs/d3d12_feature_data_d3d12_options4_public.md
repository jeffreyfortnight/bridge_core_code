---
author: sdgmiller
title: "D3D12_FEATURE_DATA_D3D12_OPTIONS4"
description: "Indicates the level of support for 64KB-aligned MSAA textures, cross-API sharing, and native 16-bit shader operations."
kindex: D3D12_FEATURE_DATA_D3D12_OPTIONS4
ms.author: xgdev
ms.topic: reference
edited: 00/00/0000
ms.ghast.git.hash: 8f2547f96c61b4c1950a8bcfe2bc98739dc6f3b3
ms.ghast.git.reporelativepath: sdk-api-src/content/d3d12/ns-d3d12-d3d12_feature_data_d3d12_options4.md
ms.ghast.git.repourl: https://github.com/MicrosoftDocs/sdk-api.git
ms.ghast.translator.version: 1
permissioned-type: secret
---

# D3D12_FEATURE_DATA_D3D12_OPTIONS4


Indicates the level of support for 64KB-aligned MSAA textures, cross-API sharing, and native 16-bit shader operations.



## Syntax

```cpp
typedef struct D3D12_FEATURE_DATA_D3D12_OPTIONS4
{
    BOOL MSAA64KBAlignedTextureSupported;
    D3D12_SHARED_RESOURCE_COMPATIBILITY_TIER SharedResourceCompatibilityTier;
    BOOL Native16BitShaderOpsSupported;
} D3D12_FEATURE_DATA_D3D12_OPTIONS4
```

### Members
*MSAA64KBAlignedTextureSupported*  
Type: BOOL

Indicates whether 64KB-aligned MSAA textures are supported.


*SharedResourceCompatibilityTier*  
Type: D3D12_SHARED_RESOURCE_COMPATIBILITY_TIER

Indicates the tier of cross-API sharing support.


*Native16BitShaderOpsSupported*  
Type: BOOL

Indicates native 16-bit shader operations are supported. These operations require shader model 6_2. For more information, see the [16-Bit Scalar Types](https://github.com/microsoft/DirectXShaderCompiler/wiki/16-Bit-Scalar-Types) HLSL reference.


## Remarks

## Requirements

**Header:** d3d12_xs.h or d3d12_x.h  
**Library:** d3d12_xs.lib or d3d12_x.lib  
**Supported Platforms**: Xbox Series consoles and Xbox One family

## See Also