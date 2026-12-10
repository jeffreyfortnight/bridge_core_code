---
author: sdgmiller
title: "D3D12_RESOURCE_FLAGS (Xbox One family)"
description: "Identifies options for resources."
kindex: D3D12_RESOURCE_FLAGS
ms.author: mattbron
ms.topic: reference
edited: 07/25/2019
quality: good
ms.date: '08/01/2022'
permissioned-type: secret
---

# D3D12_RESOURCE_FLAGS (Xbox One family)  

Identifies options for resources.

## Syntax

```cpp
typedef enum D3D12_RESOURCE_FLAGS
{
    D3D12_RESOURCE_FLAG_NONE = 0,
    D3D12_RESOURCE_FLAG_ALLOW_RENDER_TARGET = 0x1,
    D3D12_RESOURCE_FLAG_ALLOW_DEPTH_STENCIL = 0x2,
    D3D12_RESOURCE_FLAG_ALLOW_UNORDERED_ACCESS = 0x4,
    D3D12_RESOURCE_FLAG_DENY_SHADER_RESOURCE = 0x8,
    D3D12_RESOURCE_FLAG_ALLOW_CROSS_ADAPTER = 0x10,
    D3D12_RESOURCE_FLAG_ALLOW_SIMULTANEOUS_ACCESS = 0x20,
    D3D12XBOX_RESOURCE_FLAG_PREFER_INDEX_BUFFER = 0x10000,
    D3D12XBOX_RESOURCE_FLAG_ALLOW_INDIRECT_BUFFER = 0x20000,
    D3D12XBOX_RESOURCE_FLAG_PREFER_INDIRECT_BUFFER = D3D12XBOX_RESOURCE_FLAG_ALLOW_INDIRECT_BUFFER,
    D3D12XBOX_RESOURCE_FLAG_PREFER_PREDICATION_BUFFER = 0x40000,
    D3D12XBOX_RESOURCE_FLAG_PREFER_STREAM_OUTPUT = 0x80000,
    D3D12XBOX_RESOURCE_FLAG_DENY_COMPRESSION_DATA = 0x300000,
    D3D12XBOX_RESOURCE_FLAG_DENY_COLOR_COMPRESSION_DATA = 0x100000,
    D3D12XBOX_RESOURCE_FLAG_DENY_DEPTH_COMPRESSION_DATA = 0x100000,
    D3D12XBOX_RESOURCE_FLAG_DENY_STENCIL_COMPRESSION_DATA = 0x200000,
    D3D12XBOX_RESOURCE_FLAG_ALLOW_DCC = 0x400000,
    D3D12XBOX_RESOURCE_FLAG_FORCE_TEXTURE_COMPATIBILITY       = 0x00800000,
    D3D12XBOX_RESOURCE_FLAG_FORCE_DCC_TEXTURE_COMPATIBILITY   = 0x00000100,
    D3D12XBOX_RESOURCE_FLAG_FORCE_HTILE_TEXTURE_COMPATIBILITY = 0x00000100,
    D3D12XBOX_RESOURCE_FLAG_FORCE_FMASK_TEXTURE_COMPATIBILITY = 0x00000200,
    D3D12XBOX_RESOURCE_FLAG_DENY_DEPTH_COMPRESSION_EXPCLEAR = 0x1000000,
    D3D12XBOX_RESOURCE_FLAG_DENY_DEPTH_COMPRESSION_PLANES = 0x2000000,
    D3D12XBOX_RESOURCE_FLAG_DENY_STENCIL_COMPRESSION_SMEM = 0x4000000,
    D3D12XBOX_RESOURCE_FLAG_ALLOW_AUTOMATIC_GAMEDVR_TONE_MAP = 0x40000000,
    D3D12XBOX_RESOURCE_FLAG_DENY_DEPTH_STENCIL_HTILE = 0x80000000,
    D3D12XBOX_RESOURCE_FLAG_DENY_DEPTH_EXPCLEAR = D3D12XBOX_RESOURCE_FLAG_DENY_DEPTH_COMPRESSION_EXPCLEAR,
} D3D12_RESOURCE_FLAGS
```

## Constants

| Constant | Description |
| --- | --- |
| D3D12_RESOURCE_FLAG_NONE | No options are specified.|
| D3D12_RESOURCE_FLAG_ALLOW_RENDER_TARGET | Allows a render target view to be created for the resource, and enables the resource to transition into the state of **D3D12_RESOURCE_STATE_RENDER_TARGET**. To reduce the effective bandwidth during common rendering, some adapter architectures allocate extra memory for textures with this flag.<br/><br/> This characteristic might not be beneficial for textures that are never rendered, nor is it available for textures compressed with BC formats. <br/><br/> Applications should not set this flag if rendering will never occur. The following restrictions and interactions apply: <ul><li>Either the texture format must support the render target's capabilities at the current feature level, or, when the format is typeless, a format within the same typeless group must support the render target's capabilities at the current feature level.</li><li>This constant cannot be set in conjunction with textures that have **D3D12_TEXTURE_LAYOUT_ROW_MAJOR** when *D3D12_FEATURE_DATA_D3D12_OPTIONS::CrossAdapterRowMajorTextureSupported* is FALSE nor in conjunction with textures that have **D3D12_TEXTURE_LAYOUT_64KB_STANDARD_SWIZZLE** when *D3D12_FEATURE_DATA_D3D12_OPTIONS::StandardSwizzle64KBSupported* is **false**.</li><li>This constant cannot be used with the 4KB alignment, **D3D12_RESOURCE_FLAG_ALLOW_DEPTH_STENCIL**, nor with heaps that have **D3D12_HEAP_FLAG_DENY_RT_DS_TEXTURES**.</li></ul> |
| D3D12_RESOURCE_FLAG_ALLOW_DEPTH_STENCIL | Allows a depth stencil view to be created for the resource, and enables the resource to transition into the state of **D3D12_RESOURCE_STATE_DEPTH_WRITE** or **D3D12_RESOURCE_STATE_DEPTH_READ**. Most adapter architectures allocate extra memory for textures with this flag, to reduce the effective bandwidth and maximize optimizations for early depth-test. <br/><br/> Applications should not set this flag if depth operations will never occur. The following restrictions and interactions apply: <ul><li>Either the texture format must support depth stencil capabilities at the current feature level, or, when the format is typeless, a format within the same typeless group must support depth stencil capabilities at the current feature level.</li><li>This constant cannot be used with **D3D12_RESOURCE_DIMENSION_BUFFER**, 4KB alignment, **D3D12_RESOURCE_FLAG_ALLOW_RENDER_TARGET**, **D3D12_RESOURCE_FLAG_ALLOW_UNORDERED_ACCESS**, **D3D12_RESOURCE_FLAG_ALLOW_SIMULTANEOUS_ACCESS**, **D3D12_TEXTURE_LAYOUT_64KB_STANDARD_SWIZZLE** or **D3D12_TEXTURE_LAYOUT_ROW_MAJOR**, nor with heaps that have **D3D12_HEAP_FLAG_DENY_RT_DS_TEXTURES** or D3D12_HEAP_FLAG_ALLOW_DISPLAY.</li><li> Use of this constant precludes the use of WriteToSubresource and ReadFromSubresource.</li><li>Use of this constant precludes the use of GPU copying of a subregion. CopyTextureRegion must copy a whole subresource to or from resources with this flag.</li></ul> |
| D3D12_RESOURCE_FLAG_ALLOW_UNORDERED_ACCESS | Allows an unordered access view to be created for the resource, and enables the resource to transition into the state of **D3D12_RESOURCE_STATE_UNORDERED_ACCESS**. To provide this functionality, some adapter architectures must resort to less-efficient texture layouts. If a texture is rarely used for unordered access, consider having two textures and copying between them; one texture would have this flag, and the other wouldn't. <br/><br/> Applications should not set this flag if unordered access operations will never occur. The following restrictions and interactions apply: <ul><li>Either the texture format must support unordered access capabilities at the current feature level, or, when the format is typeless, a format within the same typeless group must support unordered access capabilities at the current feature level.</li><li>This constant cannot be set in conjunction with textures that have **D3D12_TEXTURE_LAYOUT_ROW_MAJOR** when *D3D12_FEATURE_DATA_D3D12_OPTIONS::CrossAdapterRowMajorTextureSupported* is **false**, in conjunction with textures that have **D3D12_TEXTURE_LAYOUT_64KB_STANDARD_SWIZZLE** when *D3D12_FEATURE_DATA_D3D12_OPTIONS::StandardSwizzle64KBSupported* is **false**, nor when the feature level is less than 11.0.</li><li>This constant cannot be used with MSAA textures.</li></ul> |
| D3D12_RESOURCE_FLAG_DENY_SHADER_RESOURCE | Disallows creation of a shader resource view for the resource, and disables transitioning of the resource into the state of **D3D12_RESOURCE_STATE_NON_PIXEL_SHADER_RESOURCE** or **D3D12_RESOURCE_STATE_PIXEL_SHADER_RESOURCE**.<br/><br/> When shader resource views are precluded, some adapter architectures experience increased bandwidth for depth stencil textures. If a texture is rarely used for a shader resource, consider having two textures and copying between them; one texture would have this flag set, and the other wouldn't.<br/><br/> Applications should set this flag when depth stencil textures will never be used from shader resource views.<br/><br/> This constant must be used with **D3D12_RESOURCE_FLAG_ALLOW_DEPTH_STENCIL**. |
| D3D12_RESOURCE_FLAG_ALLOW_CROSS_ADAPTER | Allows the resource to be used for cross-adapter data and for the features enabled by **ALLOW_SIMULTANEOUS_ACCESS**. Cross-adapter resources commonly preclude the use of techniques that reduce effective texture-bandwidth during usage, and some adapter architectures might require different caching behavior. <br/><br/> Applications should not set this flag if the resource data will never be used with another adapter. The following restrictions and interactions apply: <ul><li>This constant must be used with heaps that have **D3D12_HEAP_FLAG_SHARED_CROSS_ADAPTER**.</li><li>This constant cannot be used with heaps that have **D3D12_HEAP_FLAG_ALLOW_DISPLAY**.</li></ul> |
| D3D12_RESOURCE_FLAG_ALLOW_SIMULTANEOUS_ACCESS | Allows a resource to be simultaneously accessed by multiple different queues, devices, or processes. For example, this feature allows a resource to be used with ResourceBarrier transitions performed in several command lists executing at the same time. <br/><br/>Simultaneous access allows multiple readers and one writer, as long as the writer doesn't concurrently modify the texels that other readers are accessing. Some adapter architectures cannot leverage techniques for reducing effective texture bandwidth during usage. However, applications should not set this flag if multiple readers are not required during frequent, non-overlapping writes to textures.<br/><br/> Use of this flag might compromise the ability of resource fences to perform waits, and prevents the use of any compression with a resource. <br/><br/>The following restrictions and interactions apply: <ul><li>This constant cannot be used with **D3D12_RESOURCE_DIMENSION_BUFFER**, but buffers always have the properties represented by this flag.</li><li>This constant cannot be used with MSAA textures.</li></ul> |
| D3D12XBOX_RESOURCE_FLAG_PREFER_INDEX_BUFFER | Marks the resource as having a preference to be an index buffer. |
| D3D12XBOX_RESOURCE_FLAG_ALLOW_INDIRECT_BUFFER | Allows the resource to be an indirect buffer. This flag is required for creating indirect buffers. |
| D3D12XBOX_RESOURCE_FLAG_PREFER_INDIRECT_BUFFER | Marks the resource as having a preference to be an indirect buffer. |
| D3D12XBOX_RESOURCE_FLAG_PREFER_PREDICATION_BUFFER | Marks the resource as having a preference to be a predication buffer. |
| D3D12XBOX_RESOURCE_FLAG_PREFER_STREAM_OUTPUT | Marks the resource as having a preference to be used for stream output (SO). |
| D3D12XBOX_RESOURCE_FLAG_DENY_COMPRESSION_DATA | Denies the resource the ability to use compression metadata of all types. This flag prevents the creation of CMask and FMask metadata surfaces for render target resources. This flag does not prevent the creation of the HTile metadata surface for depth stencil resources. |
| D3D12XBOX_RESOURCE_FLAG_DENY_COLOR_COMPRESSION_DATA | Denies the resource the ability to use color compression data. This flag prevents the creation of CMask and FMask metadata surfaces for render target resources. |
| D3D12XBOX_RESOURCE_FLAG_DENY_DEPTH_COMPRESSION_DATA | Denies the resource the ability to use depth compression metadata. This flag does not prevent the creation of the HTile metadata surface for depth stencil resources. If either **D3D12XBOX_RESOURCE_FLAG_DENY_DEPTH_COMPRESSION_DATA** or **D3D12XBOX_RESOURCE_FLAG_DENY_STENCIL_COMPRESSION_DATA** resource creation flags are specified, compute clears are disabled. If both are specified, fast clears are disabled. |
| D3D12XBOX_RESOURCE_FLAG_DENY_STENCIL_COMPRESSION_DATA | Denies the resource the ability to use stencil compression metadata. This flag does not prevent the creation of the HTile metadata surface for depth stencil resources. If either **D3D12XBOX_RESOURCE_FLAG_DENY_DEPTH_COMPRESSION_DATA** or **D3D12XBOX_RESOURCE_FLAG_DENY_STENCIL_COMPRESSION_DATA** resource creation flags are specified, compute clears are disabled. If both are specified, fast clears are disabled. |
| D3D12XBOX_RESOURCE_FLAG_ALLOW_DCC | Enables Delta Color Compression (DCC) on supported color-render target resources. In Xbox Series X&#124;S, this can be applied to swap resources as well. Applicable to Xbox Series X&#124;S and Xbox One X, but not supported on Xbox One or Xbox One S. |
| D3D12XBOX_RESOURCE_FLAG_FORCE_TEXTURE_COMPATIBILITY | Enables texture sampling of compatible compressed resources, including supported color-render target resources and depth target resources. Applicable to Xbox Series X&#124;S and Xbox One X, but not supported on Xbox One or Xbox One S. |
| D3D12XBOX_RESOURCE_FLAG_FORCE_DCC_TEXTURE_COMPATIBILITY | TBD |
| D3D12XBOX_RESOURCE_FLAG_FORCE_HTILE_TEXTURE_COMPATIBILITY | TBD |
| D3D12XBOX_RESOURCE_FLAG_FORCE_FMASK_TEXTURE_COMPATIBILITY | TBD |
| D3D12XBOX_RESOURCE_FLAG_DENY_DEPTH_COMPRESSION_EXPCLEAR | **Depth buffers which will be aliased by other resources should use this flag!** Denies the HTile the ability to use "expanded and clear" value for the zMask. This flag allows the "15 Z planes" zMask value to be used in the HTile, potentially giving a slight bandwidth savings in some cases at the expense of longer decompression times for cases where many tiles are not written to but already expanded. This flag can help depth stencil resource aliasing scenarios where prior memory contents might contain the bit pattern for "expanded and clear" and [ClearDepthStencilView](../../d3d12/interfaces/id3d12graphicscommandlist/methods/id3d12graphicscommandlist_cleardepthstencilview_public.md) would skip clearing the tiles that have that value. To address this problem, call [DiscardResource](../../d3d12/interfaces/id3d12graphicscommandlist/methods/id3d12graphicscommandlist_discardresource_public.md) to reinitialize the metadata or specify this flag. |
| D3D12XBOX_RESOURCE_FLAG_DENY_DEPTH_COMPRESSION_PLANES | Denies the HTile the ability to store z plane information in the zMask. Tiles will be expanded on DB (non-clear) writes. Decompression must still be used to write out tiles not touched since the clear when they are not in an expclear state. |
| D3D12XBOX_RESOURCE_FLAG_DENY_STENCIL_COMPRESSION_SMEM | Denies the HTile the ability to store stencil information in sMem. Tiles will be expanded on DB (non-clear) writes. |
| D3D12XBOX_RESOURCE_FLAG_ALLOW_AUTOMATIC_GAMEDVR_TONE_MAP | Enables automatic SDR tone mapping of an HDR game's HDR swap buffer. The SDR image is used for recording SDR Game DVR clips or streaming to SDR displays. This incurs additional GPU and memory cost, since the graphics driver automatically allocates buffers for an extra swap chain and injects a compute shader right before the present call. This flag is not applicable to Xbox Series X&#124;S consoles. In Xbox Series X&#124;S, automatic SDR tone mapper is done in the display hardware, which incurs no GPU and memory cost. For Xbox Series X&#124;S, the hardware tone mapper is enabled by simply not setting this flag. HDR is not supported on Xbox One, therefore this flag is only applicable to Xbox One S and Xbox One X. |
| D3D12XBOX_RESOURCE_FLAG_DENY_DEPTH_STENCIL_HTILE | Prevents the creation of an HTile metadata surface with a depth stencil resource. This flag effectively implies all the D3D12XBOX_RESOURCE_FLAG_DENY_DEPTH and D3D12XBOX_RESOURCE_FLAG_DENY_STENCIL flags, since the relevant data resides in HTile. |
| D3D12XBOX_RESOURCE_FLAG_DENY_DEPTH_EXPCLEAR | Alias for D3D12XBOX_RESOURCE_FLAG_DENY_DEPTH_COMPRESSION_EXPCLEAR. |

## Remarks

The [D3D12_RESOURCE_DESC](https://learn.microsoft.com/windows/desktop/api/d3d12/ns-d3d12-d3d12_resource_desc) structure uses this enumeration.

**D3D12XBOX_RESOURCE_FLAG_ALLOW_INDIRECT_BUFFER** and **D3D12XBOX_RESOURCE_FLAG_PREFER_INDIRECT_BUFFER** both require that the resource memory be allocated as a GPU executable. To allocate resource memory as a GPU executable, use with [XMemVirtualAlloc](https://learn.microsoft.com/gaming/gdk/_content/gc/reference/system/xmem/functions/xmemvirtualalloc) and **PAGE_GPU_EXECUTE** or use with [XMemAlloc](https://learn.microsoft.com/gaming/gdk/_content/gc/reference/system/xmem/functions/xmemalloc) and **XALLOC_MEMTYPE_GRAPHICS_COMMAND_BUFFER_WRITECOMBINE** or **XALLOC_MEMTYPE_GRAPHICS_COMMAND_BUFFER_CACHEABLE**.

The Microsoft Game Development Kit (GDK) for Xbox One defines the extension members in this enumeration, starting with **D3D12XBOX_RESOURCE_FLAG_PREFER_INDEX_BUFFER**. For the non-Xbox&ndash;specific version of this enumeration, see [D3D12_RESOURCE_FLAGS](https://learn.microsoft.com/windows/desktop/api/d3d12/ne-d3d12-d3d12_resource_flags).

## Requirements

**Header:** d3d12_x.h

**Supported platforms:** Xbox One family

## See also

[d3d12_x](../gc\reference\graphics\d3d12_x/d3d12_x_members.md)

