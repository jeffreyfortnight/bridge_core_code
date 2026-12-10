---
author: sdgmiller
title: "D3D12_SAMPLER_DESC"
description: "Describes a sampler state. (D3D12_SAMPLER_DESC)"
kindex: D3D12_SAMPLER_DESC
ms.author: xgdev
ms.topic: reference
edited: 00/00/0000
ms.ghast.git.hash: 12ea658d1d81468de8b2c521ed1e667942767c51
ms.ghast.git.reporelativepath: sdk-api-src/content/d3d12/ns-d3d12-d3d12_sampler_desc.md
ms.ghast.git.repourl: https://github.com/MicrosoftDocs/sdk-api.git
ms.ghast.translator.version: 1
permissioned-type: secret
---

# D3D12_SAMPLER_DESC


Describes a sampler state.



## Syntax

```cpp
typedef struct D3D12_SAMPLER_DESC
{
    D3D12_FILTER Filter;
    D3D12_TEXTURE_ADDRESS_MODE AddressU;
    D3D12_TEXTURE_ADDRESS_MODE AddressV;
    D3D12_TEXTURE_ADDRESS_MODE AddressW;
    FLOAT MipLODBias;
    UINT MaxAnisotropy;
    D3D12_COMPARISON_FUNC ComparisonFunc;
    FLOAT BorderColor;
    FLOAT MinLOD;
    FLOAT MaxLOD;
} D3D12_SAMPLER_DESC
```

### Members
*Filter*  
Type: D3D12_FILTER

A [D3D12_FILTER](../enums/d3d12_filter_public.md)-typed value that specifies the filtering method to use when sampling a texture.


*AddressU*  
Type: D3D12_TEXTURE_ADDRESS_MODE

A [D3D12_TEXTURE_ADDRESS_MODE](../../d3d12_x/enums/d3d12_texture_address_mode.md)-typed value that specifies the method to use for resolving a u texture coordinate that is outside the 0 to 1 range.


*AddressV*  
Type: D3D12_TEXTURE_ADDRESS_MODE

A [D3D12_TEXTURE_ADDRESS_MODE](../../d3d12_x/enums/d3d12_texture_address_mode.md)-typed value that specifies the method to use for resolving a v texture coordinate that is outside the 0 to 1 range.


*AddressW*  
Type: D3D12_TEXTURE_ADDRESS_MODE

A [D3D12_TEXTURE_ADDRESS_MODE](../../d3d12_x/enums/d3d12_texture_address_mode.md)-typed value that specifies the method to use for resolving a w texture coordinate that is outside the 0 to 1 range.


*MipLODBias*  
Type: FLOAT

Offset from the calculated mipmap level. For example, if the runtime calculates that a texture should be sampled at mipmap level 3 and <b>MipLODBias</b> is 2, the texture will be sampled at mipmap level 5.


*MaxAnisotropy*  
Type: UINT

Clamping value used if <b>D3D12_FILTER_ANISOTROPIC</b> or <b>D3D12_FILTER_COMPARISON_ANISOTROPIC</b> is specified in <b>Filter</b>. Valid values are between 1 and 16.


*ComparisonFunc*  
Type: D3D12_COMPARISON_FUNC

A [D3D12_COMPARISON_FUNC](../enums/d3d12_comparison_func_public.md)-typed value that specifies a function that compares sampled data against existing sampled data.


*BorderColor*  
Type: FLOAT[4]

RGBA border color to use if [D3D12_TEXTURE_ADDRESS_MODE_BORDER](../../d3d12_x/enums/d3d12_texture_address_mode.md) is specified for <b>AddressU</b>, <b>AddressV</b>, or <b>AddressW</b>. Range must be between 0.0 and 1.0 inclusive.


*MinLOD*  
Type: FLOAT

Lower end of the mipmap range to clamp access to, where 0 is the largest and most detailed mipmap level and any level higher than that is less detailed.


*MaxLOD*  
Type: FLOAT

Upper end of the mipmap range to clamp access to, where 0 is the largest and most detailed mipmap level and any level higher than that is less detailed. This value must be greater than or equal to <b>MinLOD</b>. To have no upper limit on LOD, set this member to a large value.


## Remarks

This structure is used by [CreateSampler](../interfaces/id3d12device/methods/id3d12device_createsampler_public.md).

## Requirements

**Header:** d3d12_xs.h or d3d12_x.h  
**Library:** d3d12_xs.lib or d3d12_x.lib  
**Supported Platforms**: Xbox Series consoles and Xbox One family

## See Also

[Core Structures](https://learn.microsoft.com/windows/desktop/direct3d12/direct3d-12-structures)
