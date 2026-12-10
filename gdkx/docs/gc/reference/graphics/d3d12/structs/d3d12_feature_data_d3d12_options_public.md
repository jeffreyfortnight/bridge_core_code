---
author: sdgmiller
title: "D3D12_FEATURE_DATA_D3D12_OPTIONS"
description: "Describes Direct3D 12 feature options in the current graphics driver."
kindex: D3D12_FEATURE_DATA_D3D12_OPTIONS
ms.author: xgdev
ms.topic: reference
edited: 00/00/0000
ms.ghast.git.hash: '0797841e74f7d55cba99a08948b601604799ef07'
ms.ghast.git.reporelativepath: sdk-api-src/content/d3d12/ns-d3d12-d3d12_feature_data_d3d12_options.md
ms.ghast.git.repourl: https://github.com/MicrosoftDocs/sdk-api.git
ms.ghast.translator.version: 1
permissioned-type: secret
---

# D3D12_FEATURE_DATA_D3D12_OPTIONS


Describes Direct3D 12 feature options in the current graphics driver.



## Syntax

```cpp
typedef struct D3D12_FEATURE_DATA_D3D12_OPTIONS
{
    BOOL DoublePrecisionFloatShaderOps;
    BOOL OutputMergerLogicOp;
    D3D12_SHADER_MIN_PRECISION_SUPPORT MinPrecisionSupport;
    D3D12_TILED_RESOURCES_TIER TiledResourcesTier;
    D3D12_RESOURCE_BINDING_TIER ResourceBindingTier;
    BOOL PSSpecifiedStencilRefSupported;
    BOOL TypedUAVLoadAdditionalFormats;
    BOOL ROVsSupported;
    D3D12_CONSERVATIVE_RASTERIZATION_TIER ConservativeRasterizationTier;
    UINT MaxGPUVirtualAddressBitsPerResource;
    BOOL StandardSwizzle64KBSupported;
    D3D12_CROSS_NODE_SHARING_TIER CrossNodeSharingTier;
    BOOL CrossAdapterRowMajorTextureSupported;
    BOOL VPAndRTArrayIndexFromAnyShaderFeedingRasterizerSupportedWithoutGSEmulation;
    D3D12_RESOURCE_HEAP_TIER ResourceHeapTier;
} D3D12_FEATURE_DATA_D3D12_OPTIONS
```

### Members
*DoublePrecisionFloatShaderOps*  
Type: BOOL

Specifies whether <b>double</b> types are allowed for shader operations.
If <b>TRUE</b>, double types are allowed; otherwise <b>FALSE</b>.
The supported operations are equivalent to Direct3D 11's <b>ExtendedDoublesShaderInstructions</b> member of the [D3D11_FEATURE_DATA_D3D11_OPTIONS](https://learn.microsoft.com/windows/desktop/api/d3d11/ns-d3d11-d3d11_feature_data_d3d11_options) structure.


To use any HLSL shader that is compiled with a <b>double</b> type,
the runtime must set <b>DoublePrecisionFloatShaderOps</b> to <b>TRUE</b>.


*OutputMergerLogicOp*  
Type: BOOL

Specifies whether logic operations are available in blend state. The runtime sets this member to <b>TRUE</b> if logic operations are available in blend state and <b>FALSE</b> otherwise. This member is <b>FALSE</b> for feature level 9.1, 9.2, and 9.3.  This member is optional for feature level 10, 10.1, and 11.  This member is <b>TRUE</b> for feature level 11.1 and 12.


*MinPrecisionSupport*  
Type: D3D12_SHADER_MIN_PRECISION_SUPPORT

A combination of [D3D12_SHADER_MIN_PRECISION_SUPPORT](../enums/d3d12_shader_min_precision_support_public.md)-typed values that are combined by using a bitwise OR operation. The resulting value specifies minimum precision levels that the driver supports for shader stages. A value of zero indicates that the driver supports only full 32-bit precision for all shader stages.


*TiledResourcesTier*  
Type: D3D12_TILED_RESOURCES_TIER

Specifies whether the hardware and driver support tiled resources. The runtime sets this member to a [D3D12_TILED_RESOURCES_TIER](../enums/d3d12_tiled_resources_tier_public.md)-typed value that indicates if the hardware and driver support tiled resources and at what tier level.


*ResourceBindingTier*  
Type: D3D12_RESOURCE_BINDING_TIER

Specifies the level at which the hardware and driver support resource binding. The runtime sets this member to a [D3D12_RESOURCE_BINDING_TIER](../enums/d3d12_resource_binding_tier_public.md)-typed value that indicates the tier level.


*PSSpecifiedStencilRefSupported*  
Type: BOOL

Specifies whether pixel shader stencil ref is supported. If <b>TRUE</b>, it's supported; otherwise <b>FALSE</b>.


*TypedUAVLoadAdditionalFormats*  
Type: BOOL

Specifies whether the loading of additional formats for typed unordered-access views (UAVs) is supported.
If <b>TRUE</b>, it's supported; otherwise <b>FALSE</b>.


*ROVsSupported*  
Type: BOOL

Specifies whether [Rasterizer Order Views](https://learn.microsoft.com/windows/desktop/direct3d12/directx-12-glossary) (ROVs) are supported. If <b>TRUE</b>, they're supported; otherwise <b>FALSE</b>.


*ConservativeRasterizationTier*  
Type: D3D12_CONSERVATIVE_RASTERIZATION_TIER

Specifies the level at which the hardware and driver support conservative rasterization. The runtime sets this member to a [D3D12_CONSERVATIVE_RASTERIZATION_TIER](../enums/d3d12_conservative_rasterization_tier_public.md)-typed value that indicates the tier level.


*MaxGPUVirtualAddressBitsPerResource*  
Type: UINT

Don't use this field; instead, use the [D3D12_FEATURE_DATA_GPU_VIRTUAL_ADDRESS_SUPPORT](./d3d12_feature_data_gpu_virtual_address_support_public.md) query
(a structure with a <b>MaxGPUVirtualAddressBitsPerResource</b> member), which is more accurate.


*StandardSwizzle64KBSupported*  
Type: BOOL

TRUE if the hardware supports textures with the 64KB standard swizzle pattern.
Support for this pattern enables zero-copy texture optimizations while providing near-equilateral locality for each dimension within the texture.
For texture swizzle options and restrictions, see [D3D12_TEXTURE_LAYOUT](../../d3d12_x/enums/d3d12_texture_layout.md).


*CrossNodeSharingTier*  
Type: D3D12_CROSS_NODE_SHARING_TIER

A [D3D12_CROSS_NODE_SHARING_TIER](../enums/d3d12_cross_node_sharing_tier_public.md) enumeration constant that specifies the level of sharing across nodes of an adapter that has multiple nodes,
such as Tier 1 Emulated, Tier 1, or Tier 2.


*CrossAdapterRowMajorTextureSupported*  
Type: BOOL

FALSE means the device only supports copy operations to and from cross-adapter row-major textures.
TRUE means the device supports shader resource views, unordered access views, and render target views of cross-adapter row-major textures.
"Cross-adapter" means between multiple adapters (even from different IHVs).


*VPAndRTArrayIndexFromAnyShaderFeedingRasterizerSupportedWithoutGSEmulation*  
Type: BOOL

Whether the viewport (VP) and Render Target (RT) array index from any shader feeding the rasterizer are supported without geometry shader emulation.
Compare the <b>VPAndRTArrayIndexFromAnyShaderFeedingRasterizer</b> member of the [D3D11_FEATURE_DATA_D3D11_OPTIONS3](https://learn.microsoft.com/windows/desktop/api/d3d11/ns-d3d11-d3d11_feature_data_d3d11_options3) structure.
In [ID3D12ShaderReflection::GetRequiresFlags](https://learn.microsoft.com/windows/desktop/api/d3d12shader/nf-d3d12shader-id3d12shaderreflection-getrequiresflags), see the #define D3D_SHADER_REQUIRES_VIEWPORT_AND_RT_ARRAY_INDEX_FROM_ANY_SHADER_FEEDING_RASTERIZER.


*ResourceHeapTier*  
Type: D3D12_RESOURCE_HEAP_TIER

Specifies the level at which the hardware and driver require heap attribution related to resource type.
The runtime sets this member to a [D3D12_RESOURCE_HEAP_TIER](../enums/d3d12_resource_heap_tier_public.md) enumeration constant.


## Remarks

See [D3D12_FEATURE](../enums/d3d12_feature_public.md).

## Requirements

**Header:** d3d12_xs.h or d3d12_x.h  
**Library:** d3d12_xs.lib or d3d12_x.lib  
**Supported Platforms**: Xbox Series consoles and Xbox One family

## See Also

[Conservative Rasterization](https://learn.microsoft.com/windows/desktop/direct3d12/conservative-rasterization)



[Core Structures](https://learn.microsoft.com/windows/desktop/direct3d12/direct3d-12-structures)



[D3D12_FEATURE](../enums/d3d12_feature_public.md)



[Rasterizer Ordered Views](https://learn.microsoft.com/windows/desktop/direct3d12/rasterizer-order-views)

