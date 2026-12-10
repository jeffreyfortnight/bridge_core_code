---
author: sdgmiller
title: "D3D12XBOX_SAMPLER_DESC (Xbox One family)"
description: "Describes a sampler state."
kindex: D3D12XBOX_SAMPLER_DESC
ms.author: mattbron
ms.topic: reference
edited: 07/17/2019
ms.date: '08/01/2022'
permissioned-type: secret
---

# D3D12XBOX_SAMPLER_DESC (Xbox One family)  

Describes a sampler state.  

## Syntax  
  
```cpp
typedef struct D3D12XBOX_SAMPLER_DESC {  
    D3D12XBOX_SAMPLER_FLAGS Flags;  
    D3D12XBOX_TEXTURE_XY_FILTER FilterMag;  
    D3D12XBOX_TEXTURE_XY_FILTER FilterMin;  
    D3D12XBOX_TEXTURE_MIP_FILTER FilterMip;  
    D3D12XBOX_TEXTURE_Z_FILTER FilterZ;  
    D3D12XBOX_TEXTURE_FILTER_MODE FilterMode;  
    D3D12_TEXTURE_ADDRESS_MODE AddressU;  
    D3D12_TEXTURE_ADDRESS_MODE AddressV;  
    D3D12_TEXTURE_ADDRESS_MODE AddressW;  
    FLOAT MinLOD;  
    FLOAT MaxLOD;  
    FLOAT MipLODBias;  
    FLOAT MipLODBiasSecondary;  
    UINT MaxAnisotropy;  
    FLOAT AnisotropyBias;  
    UINT AnisotropyThreshold;  
    D3D12_COMPARISON_FUNC ComparisonFunc;  
    FLOAT BorderColor[4];  
    UINT PerformanceMip;  
    UINT PerformanceZ;  
} D3D12XBOX_SAMPLER_DESC  
```
  
### Members  
  
*Flags*  
Type: [D3D12XBOX_SAMPLER_FLAGS](../enums/d3d12xbox_sampler_flags.md)  
  
A flag in the **D3D12XBOX_SAMPLER_FLAGS** enumeration.  
  
*FilterMag*  
Type: [D3D12XBOX_TEXTURE_XY_FILTER](../enums/d3d12xbox_texture_xy_filter.md)  
  
This value in the **D3D12XBOX_TEXTURE_XY_FILTER** enumeration specifies the XY filter to be used.  
  
*FilterMin*  
Type: [D3D12XBOX_TEXTURE_XY_FILTER](../enums/d3d12xbox_texture_xy_filter.md)  
  
This value in the **D3D12XBOX_TEXTURE_XY_FILTER** enumeration specifies the XY filter to be used.  
  
*FilterMip*  
Type: [D3D12XBOX_TEXTURE_MIP_FILTER](../enums/d3d12xbox_texture_mip_filter.md)  
  
This value in the **D3D12XBOX_TEXTURE_MIP_FILTER** enumeration specifies the MIP filter to be used.  
  
*FilterZ*  
Type: [D3D12XBOX_TEXTURE_Z_FILTER](../enums/d3d12xbox_texture_z_filter.md)  
  
This value in the **D3D12XBOX_TEXTURE_Z_FILTER** enumeration specifies the Z filter to be used.  
  
*FilterMode*  
Type: [D3D12XBOX_TEXTURE_FILTER_MODE](../enums/d3d12xbox_texture_filter_mode.md)  
  
This value in the **D3D12XBOX_TEXTURE_FILTER_MODE** enumeration specifies the filtering method to be used for sampling a texture.  
  
*AddressU*  
Type: [D3D12_TEXTURE_ADDRESS_MODE](../enums/d3d12_texture_address_mode.md)  
  
This value in the **D3D12_TEXTURE_ADDRESS_MODE** enumeration specifies the method to be used for resolving a u-texture coordinate that's outside the 0-1 range.  
  
*AddressV*  
Type: [D3D12_TEXTURE_ADDRESS_MODE](../enums/d3d12_texture_address_mode.md)  
  
This value in the **D3D12_TEXTURE_ADDRESS_MODE** enumeration specifies the method to be used for resolving a v-texture coordinate that's outside the 0-1 range.  
  
*AddressW*  
Type: [D3D12_TEXTURE_ADDRESS_MODE](../enums/d3d12_texture_address_mode.md)  
  
This value in the **D3D12_TEXTURE_ADDRESS_MODE** enumeration specifies the method to be used for resolving a w-texture coordinate that's outside the 0-1 range.  
  
*MinLOD*  
Type: FLOAT  
  
Lower end of the mipmap range to clamp access to. 0 is the largest and most detailed mipmap level, and any level higher than that is less detailed.  
  
*MaxLOD*  
Type: FLOAT  
  
Upper end of the mipmap range to clamp access to. 0 is the largest and most detailed mipmap level, and any level higher than that is less detailed. This value must be greater than or equal to MinLOD. To have no upper limit on LOD, set this member to a large value.  
  
*MipLODBias*  
Type: FLOAT  
  
Offset from the calculated mipmap level. For example, if the runtime calculation indicates that a texture is to be sampled at mipmap level 3 and that MipLODBias is 2, then the texture will be sampled at mipmap level 5.  
  
*MipLODBiasSecondary*  
Type: FLOAT  
  
The secondary offset from the calculated mipmap level.  
  
*MaxAnisotropy*  
Type: UINT  
  
Clamping value used if **D3D12_FILTER_ANISOTROPIC** or **D3D12_FILTER_COMPARISON_ANISOTROPIC** is specified in Filter. Valid values are between 1 and 16.  
  
*AnisotropyBias*  
Type: FLOAT  
  
To reduce the computed anisotropy, this u1.5 field is subtracted from the computed anisotropic ratio. The subtraction occurs in log space, so 1.0 would halve the anisotropic ratio and the number of samples taken. The larger the value, the more quality is sacrificed for performance. Anisobias can be scaled down by the resource PERF_MOD field, on a per-resource basis. The final_aniso_degree is 2^(aniso_degree_exp - AnisotropicBias). The maximum reduction with this bias is almost 4.  
  
*AnisotropyThreshold*  
Type: UINT  
  
Adjusts anisotropic filtering&ndash;related performance-versus-quality trade-offs in the texture sampling hardware. Increased values lead to higher performance and lower sampling quality.  
  
*ComparisonFunc*  
Type: [D3D12_COMPARISON_FUNC](https://msdn.microsoft.com/library/dn770349(v=vs.85).aspx)  
  
A D3D12_COMPARISON_FUNC-typed value that specifies a function that compares sampled data against existing sampled data.  
  
*BorderColor*  
Type: FLOAT[4]  
  
Border color to be used if **D3D12_TEXTURE_ADDRESS_MODE_BORDER** is specified for **AddressU**, **AddressV**, or **AddressW**. The range must 0.0-1.0, inclusive.  
  
*PerformanceMip*  
Type: UINT  
  
Adjusts mip filtering&ndash;related performance-versus-quality trade-offs in the texture sampling hardware. Increased values lead to higher performance and lower sampling quality.  
  
*PerformanceZ*  
Type: UINT  
  
Adjusts depth filtering&ndash;related performance-versus-quality trade-offs in the texture sampling hardware. Increased values lead to higher performance and lower sampling quality.  
  
## Requirements  
  
**Header:** d3d12_x.h
  
**Supported platforms:** Xbox One family  
  
## See also  
[d3d12_x](../gc\reference\graphics\d3d12_x/d3d12_x_members.md)
  
  

