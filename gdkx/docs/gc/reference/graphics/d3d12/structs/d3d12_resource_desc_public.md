---
author: sdgmiller
title: "D3D12_RESOURCE_DESC"
description: "Describes a resource, such as a texture. This structure is used extensively."
kindex: D3D12_RESOURCE_DESC
ms.author: xgdev
ms.topic: reference
edited: 00/00/0000
ms.ghast.git.hash: '0797841e74f7d55cba99a08948b601604799ef07'
ms.ghast.git.reporelativepath: sdk-api-src/content/d3d12/ns-d3d12-d3d12_resource_desc.md
ms.ghast.git.repourl: https://github.com/MicrosoftDocs/sdk-api.git
ms.ghast.translator.version: 1
permissioned-type: secret
---

# D3D12_RESOURCE_DESC


Describes a resource, such as a texture. This structure is used extensively.



## Syntax

```cpp
typedef struct D3D12_RESOURCE_DESC
{
    D3D12_RESOURCE_DIMENSION Dimension;
    UINT64 Alignment;
    UINT64 Width;
    UINT Height;
    UINT16 DepthOrArraySize;
    UINT16 MipLevels;
    DXGI_FORMAT Format;
    DXGI_SAMPLE_DESC SampleDesc;
    D3D12_TEXTURE_LAYOUT Layout;
    D3D12_RESOURCE_FLAGS Flags;
} D3D12_RESOURCE_DESC
```

### Members
*Dimension*  
Type: D3D12_RESOURCE_DIMENSION

One member of [D3D12_RESOURCE_DIMENSION](../../d3d12_x/enums/d3d12_resource_dimension.md), specifying the dimensions of the resource (for example, D3D12_RESOURCE_DIMENSION_TEXTURE1D), or whether it is a buffer ((D3D12_RESOURCE_DIMENSION_BUFFER).


*Alignment*  
Type: UINT64

Specifies the alignment.


*Width*  
Type: UINT64

Specifies the width of the resource.


*Height*  
Type: UINT

Specifies the height of the resource.


*DepthOrArraySize*  
Type: UINT16

Specifies the depth of the resource, if it is 3D, or the array size if it is an array of 1D or 2D resources.


*MipLevels*  
Type: UINT16

Specifies the number of MIP levels.


*Format*  
Type: DXGI_FORMAT

Specifies one member of  [DXGI_FORMAT](https://learn.microsoft.com/windows/desktop/api/dxgiformat/ne-dxgiformat-dxgi_format).


*SampleDesc*  
Type: DXGI_SAMPLE_DESC

Specifies a [DXGI_SAMPLE_DESC](https://learn.microsoft.com/windows/desktop/api/dxgicommon/ns-dxgicommon-dxgi_sample_desc) structure.


*Layout*  
Type: D3D12_TEXTURE_LAYOUT

Specifies one member of [D3D12_TEXTURE_LAYOUT](../../d3d12_x/enums/d3d12_texture_layout.md).


*Flags*  
Type: D3D12_RESOURCE_FLAGS

Bitwise-OR'd flags, as [D3D12_RESOURCE_FLAGS](../../d3d12_x/enums/d3d12_resource_flags.md) enumeration constants.


## Remarks

Use this structure with:<ul>
<li>
[ID3D12Resource::GetDesc](https://learn.microsoft.com/windows/desktop/direct3d12/id3d12resource-getdesc)
</li>
<li>
[ID3D12Device::GetResourceAllocationInfo](../interfaces/id3d12device/methods/id3d12device_getresourceallocationinfo_public.md)
</li>
<li>
[ID3D12Device::CreateCommittedResource](../interfaces/id3d12device/methods/id3d12device_createcommittedresource_public.md)
</li>
<li>
[ID3D12Device::CreatePlacedResource](../interfaces/id3d12device/methods/id3d12device_createplacedresource_public.md)
</li>
<li>
[ID3D12Device::CreateReservedResource](../interfaces/id3d12device/methods/id3d12device_createreservedresource_public.md)
</li>
<li>
[ID3D12Device::GetCopyableFootprints](../interfaces/id3d12device/methods/id3d12device_getcopyablefootprints_public.md)
</li>
<li>A number of the helper functions, refer to [Helper Structures and Functions for D3D12](https://learn.microsoft.com/windows/desktop/direct3d12/helper-structures-and-functions-for-d3d12).</li>
</ul>

Two common resources are buffers and textures, which both use this structure, but with quite different uses of the fields.

<h3><a id="Buffers"></a><a id="buffers"></a><a id="BUFFERS"></a>Buffers</h3>
Buffers are a contiguous memory region.
<i>Width</i> may be between 1 and either the <i>MaxGPUVirtualAddressBitsPerResource</i> field of [D3D12_FEATURE_DATA_GPU_VIRTUAL_ADDRESS_SUPPORT](./d3d12_feature_data_gpu_virtual_address_support_public.md) for reserved resources or the <i>MaxGPUVirtualAddressBitsPerProcess</i> field for committed resources. However, exhaustion of GPU virtual address space, memory residency budget (see [IDXGIAdapter3::QueryVideoMemoryInfo](https://learn.microsoft.com/windows/desktop/api/dxgi1_4/nf-dxgi1_4-idxgiadapter3-queryvideomemoryinfo)), and or system memory may easily occur first.

<i>Alignment</i> must be 64KB (D3D12_DEFAULT_RESOURCE_PLACEMENT_ALIGNMENT) or 0, which is effectively 64KB.

<i>Height</i>, <i>DepthOrArraySize</i>, and <i>MipLevels</i> must be 1.

<i>Format</i> must be DXGI_FORMAT_UNKNOWN.

<i>SampleDesc.Count</i> must be 1 and <i>Quality</i> must be 0.

<i>Layout</i> must be D3D12_TEXTURE_LAYOUT_ROW_MAJOR, as buffer memory layouts are understood by applications and row-major texture data is commonly marshaled through buffers.

<i>Flags</i> must still be accurately filled out by applications for buffers, with minor exceptions. However, applications can use the most amount of capability support without concern about the efficiency impact on buffers. The flags field is meant to control properties related to textures.

<h3><a id="Textures"></a><a id="textures"></a><a id="TEXTURES"></a>Textures</h3>
Textures are a multi-dimensional arrangement of texels in a contiguous region of memory, heavily optimized to maximize bandwidth for rendering and sampling. Texture sizes are hard to predict and vary from adapter to adapter. Applications must use [ID3D12Device::GetResourceAllocationInfo](../interfaces/id3d12device/methods/id3d12device_getresourceallocationinfo_public.md) to accurately understand their size.

TEXTURE1D, TEXTURE2D, and TEXTURE3D are not supported orthogonally on every format. See the use of D3D12_FORMAT_SUPPORT1_TEXTURE1D, D3D12_FORMAT_SUPPORT1_TEXTURE2D, and D3D12_FORMAT_SUPPORT1_TEXTURE3D in [D3D12_FORMAT_SUPPORT1](../enums/d3d12_format_support1_public.md).

<i>Width</i>, <i>Height</i>, and <i>DepthOrArraySize</i> must be between 1 and the maximum dimension supported for the particular feature level and texture dimension. However, exhaustion of GPU virtual address space, memory residency budget (see [IDXGIAdapter3::QueryVideoMemoryInfo](https://learn.microsoft.com/windows/desktop/api/dxgi1_4/nf-dxgi1_4-idxgiadapter3-queryvideomemoryinfo)), and or system memory may easily occur first. For compressed formats, these dimensions are logical. For example:

<ul>
<li>For TEXTURE1D: <ul>
<li><i>Width</i> must be less than or equal to D3D10_REQ_TEXTURE1D_U_DIMENSION on feature levels less than 11_0 and D3D11_REQ_TEXTURE1D_U_DIMENSION on feature level 11_0 or greater.</li>
<li><i>Height</i> must be 1.</li>
<li><i>DepthOrArraySize</i> is interpreted as array size and must be less than or equal to D3D10_REQ_TEXTURE1D_ARRAY_AXIS_DIMENSION on feature levels less than 11_0 and D3D11_REQ_TEXTURE1D_ARRAY_AXIS_DIMENSION on feature levels 11_0 or greater.</li>
</ul>
</li>
<li>For TEXTURE2D:
<ul>
<li><i>Width</i> and <i>Height</i> must be less than or equal to D3D10_REQ_TEXTURE2D_U_OR_V_DIMENSION on feature levels less than 11_0 and D3D11_REQ_TEXTURE2D_U_OR_V_DIMENSION or feature level 11_0 or greater.
</li>
<li><i>DepthOrArraySize</i> is interpreted as array size and must be less than or equal to D3D10_REQ_TEXTURE2D_ARRAY_AXIS_DIMENSION on feature levels less than 11_0 and D3D11_REQ_TEXTURE2D_ARRAY_AXIS_DIMENSION on feature levels 11_0 or greater.</li>
</ul>
</li>
<li>For TEXTURE3D:
<ul>
<li><i>Width</i> and <i>Height</i> and <i>DepthOrArraySize</i> must be less than or equal to D3D10_REQ_TEXTURE3D_U_V_OR_W_DIMENSION on feature levels less than 11_0 and D3D11_REQ_TEXTURE2D_U_V_OR_W_DIMENSION on feature level 11_0 or greater.
</li>
<li><i>DepthOrArraySize</i> is interpreted as depth.</li>
</ul>
</li>
</ul>
The following notes are for all texture sizes.

<h3><a id="_____Alignment"></a><a id="_____alignment"></a><a id="_____ALIGNMENT"></a>     Alignment</h3>
<i>Alignment</i> may be one of 0, 4KB, 64KB or 4MB.

If <i>Alignment</i> is set to 0, the runtime will use 4MB for MSAA textures and 64KB for everything else. The application may choose smaller alignments than these defaults for a couple of texture types when the texture is small.
Textures with UNKNOWN layout and MSAA may be created with 64KB alignment (if they pass the small size restriction detailed below).

Textures with UNKNOWN layout without MSAA and without  render-target nor depth-stencil flags may be created with 4KB Alignment (again, passing the small size restriction).

Applications can create smaller aligned resources when the estimated size of the most-detailed mip level is a total of the larger alignment restriction or less. The runtime will use an architecture-independent mechanism of size-estimation, that mimics the way standard swizzle and D3D12 tiled resources are sized. However, the tile sizes will be of the smaller alignment restriction for such calculations.
Using the non-render-target and non-depth-stencil texture as an example, the runtime will assume near-equilateral tile shapes of 4KB, and calculate the number of tiles needed for the most-detailed mip level. If the number of tiles is equal to or less than 16, then the application can create a 4KB aligned resource. So, a mipped tex2d array of any array size and any number of mip levels can be 4KB, as long as the width and height are small enough for the particular format and MSAA.

<h3><a id="MipLevels"></a><a id="miplevels"></a><a id="MIPLEVELS"></a>MipLevels</h3>
<i>MipLevels</i> may be 0, or 1 to the maximum mip levels supported by the <i>Width</i>, <i>Height</i> , and <i>DepthOrArraySize</i> dimensions. When 0 is used, the API will automatically calculate the maximum mip levels supported and use that. But, some resource and heap properties preclude mip levels, so the app must specify the value as 1.

Refer to the D3D12_FORMAT_SUPPORT1_MIP field of [D3D12_FORMAT_SUPPORT1](../enums/d3d12_format_support1_public.md) for per-format restrictions. MSAA resources, textures with D3D12_RESOURCE_FLAG_ALLOW_CROSS_ADAPTER, and heaps with D3D12_HEAP_FLAG_ALLOW_DISPLAY all preclude mip levels.


<h3><a id="Format"></a><a id="format"></a><a id="FORMAT"></a>Format</h3>
<i>Format</i> must be a valid format supported at the feature level of the device.

<h3><a id="SampleDesc"></a><a id="sampledesc"></a><a id="SAMPLEDESC"></a>SampleDesc</h3>
A <i>SampleDesc.Count</i> greater than 1 and/ or non-zero <i>Quality</i> are only supported for TEXTURE2D and when either D3D12_RESOURCE_FLAG_ALLOW_RENDER_TARGET or D3D12_RESOURCE_FLAG_ALLOW_DEPTH_STENCIL are set.

The following are unsupported:

<ul>
<li>D3D12_TEXTURE_LAYOUT_64KB_STANDARD_SWIZZLE, </li>
<li>D3D12_RESOURCE_FLAG_ALLOW_UNORDERED_ACCESS, </li>
<li>D3D12_RESOURCE_FLAG_ALLOW_SIMULTANEOUS_ACCESS,</li>
<li>D3D12_HEAP_FLAG_ALLOW_DISPLAY</li>
</ul>
See [D3D12_FEATURE_DATA_MULTISAMPLE_QUALITY_LEVELS](./d3d12_feature_data_multisample_quality_levels_public.md) for determining valid <i>Count</i> and <i>Quality</i> values.

## Requirements

**Header:** d3d12_xs.h or d3d12_x.h  
**Library:** d3d12_xs.lib or d3d12_x.lib  
**Supported Platforms**: Xbox Series consoles and Xbox One family

## See Also

[CD3DX12_RESOURCE_DESC](https://learn.microsoft.com/windows/desktop/direct3d12/cd3dx12-resource-desc)

[Core Structures](https://learn.microsoft.com/windows/desktop/direct3d12/direct3d-12-structures)

[D3D12_HEAP_FLAGS](../../d3d12_x/enums/d3d12_heap_flags.md)

