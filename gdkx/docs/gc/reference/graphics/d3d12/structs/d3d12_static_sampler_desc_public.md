---
author: sdgmiller
title: "D3D12_STATIC_SAMPLER_DESC"
description: "Describes a static sampler."
kindex: D3D12_STATIC_SAMPLER_DESC
ms.author: xgdev
ms.topic: reference
edited: 00/00/0000
ms.ghast.git.hash: 3f565be3559f8ffffefc46d291fa6b0eae45459e
ms.ghast.git.reporelativepath: sdk-api-src/content/d3d12/ns-d3d12-d3d12_static_sampler_desc.md
ms.ghast.git.repourl: https://github.com/MicrosoftDocs/sdk-api.git
ms.ghast.translator.version: 1
permissioned-type: secret
---

# D3D12_STATIC_SAMPLER_DESC


Describes a static sampler.



## Syntax

```cpp
typedef struct D3D12_STATIC_SAMPLER_DESC
{
    D3D12_FILTER Filter;
    D3D12_TEXTURE_ADDRESS_MODE AddressU;
    D3D12_TEXTURE_ADDRESS_MODE AddressV;
    D3D12_TEXTURE_ADDRESS_MODE AddressW;
    FLOAT MipLODBias;
    UINT MaxAnisotropy;
    D3D12_COMPARISON_FUNC ComparisonFunc;
    D3D12_STATIC_BORDER_COLOR BorderColor;
    FLOAT MinLOD;
    FLOAT MaxLOD;
    UINT ShaderRegister;
    UINT RegisterSpace;
    D3D12_SHADER_VISIBILITY ShaderVisibility;
} D3D12_STATIC_SAMPLER_DESC
```

### Members
*Filter*  
Type: D3D12_FILTER

The filtering method to use when sampling a texture, as a [D3D12_FILTER](../enums/d3d12_filter_public.md) enumeration constant.


*AddressU*  
Type: D3D12_TEXTURE_ADDRESS_MODE

Specifies the [D3D12_TEXTURE_ADDRESS_MODE](../../d3d12_x/enums/d3d12_texture_address_mode.md) mode to use for resolving a <i>u</i> texture coordinate that is outside the 0 to 1 range.


*AddressV*  
Type: D3D12_TEXTURE_ADDRESS_MODE

Specifies the [D3D12_TEXTURE_ADDRESS_MODE](../../d3d12_x/enums/d3d12_texture_address_mode.md) mode to use for resolving a <i>v</i> texture coordinate that is outside the 0 to 1 range.


*AddressW*  
Type: D3D12_TEXTURE_ADDRESS_MODE

Specifies the [D3D12_TEXTURE_ADDRESS_MODE](../../d3d12_x/enums/d3d12_texture_address_mode.md) mode to use for resolving a <i>w</i> texture coordinate that is outside the 0 to 1 range.


*MipLODBias*  
Type: FLOAT

Offset from the calculated mipmap level. For example, if Direct3D calculates that a texture should be sampled at mipmap level 3 and MipLODBias is 2, then the texture will be sampled at mipmap level 5.


*MaxAnisotropy*  
Type: UINT

Clamping value used if D3D12_FILTER_ANISOTROPIC or D3D12_FILTER_COMPARISON_ANISOTROPIC is specified as the filter. Valid values are between 1 and 16.


*ComparisonFunc*  
Type: D3D12_COMPARISON_FUNC

A function that compares sampled data against existing sampled data.
The function options are listed in [D3D12_COMPARISON_FUNC](../enums/d3d12_comparison_func_public.md).


*BorderColor*  
Type: D3D12_STATIC_BORDER_COLOR

One member of [D3D12_STATIC_BORDER_COLOR](../enums/d3d12_static_border_color_public.md), the border color to use if D3D12_TEXTURE_ADDRESS_MODE_BORDER is specified for AddressU, AddressV, or AddressW.
Range must be between 0.0 and 1.0 inclusive.


*MinLOD*  
Type: FLOAT

Lower end of the mipmap range to clamp access to, where 0 is the largest and most detailed mipmap level and any level higher than that is less detailed.


*MaxLOD*  
Type: FLOAT

Upper end of the mipmap range to clamp access to, where 0 is the largest and most detailed mipmap level and any level higher than that is less detailed. This value must be greater than or equal to MinLOD. To have no upper limit on LOD set this to a large value such as D3D12_FLOAT32_MAX.


*ShaderRegister*  
Type: UINT

The <i>ShaderRegister</i> and <i>RegisterSpace</i> parameters correspond to the binding syntax of HLSL.  For example, in HLSL:



``` syntax
Texture2D&lt;float4&gt; a : register(t2, space3);
```

This corresponds to a  <i>ShaderRegister</i> of 2 (indicating the type is SRV), and <i>RegisterSpace</i> is 3.


The  <i>ShaderRegister</i> and <i>RegisterSpace</i> pair is needed to establish correspondence between shader resources and runtime heap descriptors, using the root signature data structure.


*RegisterSpace*  
Type: UINT

See the description for <i>ShaderRegister</i>.
Register space is optional; the default register space is 0.


*ShaderVisibility*  
Type: D3D12_SHADER_VISIBILITY

Specifies the visibility of the sampler to the pipeline shaders, one member of [D3D12_SHADER_VISIBILITY](../enums/d3d12_shader_visibility_public.md).


## Remarks

Use this structure with the [D3D12_ROOT_SIGNATURE_DESC](./d3d12_root_signature_desc_public.md) structure.

## Requirements

**Header:** d3d12_xs.h or d3d12_x.h  
**Library:** d3d12_xs.lib or d3d12_x.lib  
**Supported Platforms**: Xbox Series consoles and Xbox One family

## See Also

[CD3DX12_STATIC_SAMPLER_DESC](https://learn.microsoft.com/windows/desktop/direct3d12/cd3dx12-static-sampler-desc)



[Core Structures](https://learn.microsoft.com/windows/desktop/direct3d12/direct3d-12-structures)

