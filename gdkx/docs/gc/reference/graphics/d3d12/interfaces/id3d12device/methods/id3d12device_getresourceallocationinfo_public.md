---
author: sdgmiller
title: "GetResourceAllocationInfo"
description: "Gets the size and alignment of memory required for a collection of resources on this adapter."
kindex: ID3D12Device::GetResourceAllocationInfo
ms.author: xgdev
ms.topic: reference
edited: 00/00/0000
ms.ghast.git.hash: 101edc8bd4b41a740dadaf045b88a1ee45bb56b6
ms.ghast.git.reporelativepath: sdk-api-src/content/d3d12/nf-d3d12-id3d12device-getresourceallocationinfo.md
ms.ghast.git.repourl: https://github.com/MicrosoftDocs/sdk-api.git
ms.ghast.translator.version: 1
permissioned-type: secret
---

# ID3D12Device::GetResourceAllocationInfo


Gets the size and alignment of memory required for a collection of resources on this adapter.


## Syntax

```cpp
D3D12_RESOURCE_ALLOCATION_INFO GetResourceAllocationInfo(
    UINT visibleMask,
    UINT numResourceDescs,
    const D3D12_RESOURCE_DESC* pResourceDescs
)
```

### Parameters
*visibleMask [in]*  
Type: UINT

For single-GPU operation, set this to zero. If there are multiple GPU nodes, then set bits to identify the nodes (the device's physical adapters). Each bit in the mask corresponds to a single node. Also see [Multi-adapter systems](https://learn.microsoft.com/windows/win32/direct3d12/multi-engine).


*numResourceDescs [in]*  
Type: **[UINT](https://learn.microsoft.com/windows/win32/WinProg/windows-data-types)**

The number of resource descriptors in the *pResourceDescs* array.


*pResourceDescs [in]*  
Type: **const [D3D12_RESOURCE_DESC](../../../structs/d3d12_resource_desc_public.md)\***

An array of **D3D12_RESOURCE_DESC** structures that described the resources to get info about.


### Return value
Type: D3D12_RESOURCE_ALLOCATION_INFO

A [D3D12_RESOURCE_ALLOCATION_INFO](../../../structs/d3d12_resource_allocation_info_public.md) structure that provides info about video memory allocated for the specified array of resources.

If an error occurs, then **D3D12_RESOURCE_ALLOCATION_INFO::SizeInBytes** equals **UINT64_MAX**.


## Remarks

When you're using [CreatePlacedResource](./id3d12device_createplacedresource_public.md), your application must use **GetResourceAllocationInfo** in order to understand the size and alignment characteristics of texture resources. The results of this method vary depending on the particular adapter, and must be treated as unique to this adapter and driver version.

Your application can't use the output of **GetResourceAllocationInfo** to understand packed mip properties of textures. To understand packed mip properties of textures, your application must use [GetResourceTiling](../gc\reference\graphics\d3d12_x\interfaces\id3d12device/id3d12device.md).

Texture resource sizes significantly differ from the information returned by **GetResourceTiling**, because some adapter architectures allocate extra memory for textures to reduce the effective bandwidth during common rendering scenarios. This even includes textures that have constraints on their texture layouts, or have standardized texture layouts. That extra memory can't be sparsely mapped nor remapped by an application using [CreateReservedResource](./id3d12device_createreservedresource_public.md) and [UpdateTileMappings](../../id3d12commandqueue/methods/id3d12commandqueue_updatetilemappings_public.md), so it isn't reported by **GetResourceTiling**.

Your application can forgo using **GetResourceAllocationInfo** for buffer resources ([D3D12_RESOURCE_DIMENSION_BUFFER](../gc\reference\graphics\d3d12_x\enums/d3d12_resource_dimension.md)). Buffers have the same size on all adapters, which is merely the smallest multiple of 64KB that's greater or equal to [D3D12_RESOURCE_DESC::Width](../../../structs/d3d12_resource_desc_public.md).

When multiple resource descriptions are passed in, the C++ algorithm for calculating a structure size and alignment are used. For example, a three-element array with two tiny 64KB-aligned resources and a tiny 4MB-aligned resource, reports differing sizes based on the order of the array. If the 4MB aligned resource is in the middle, then the resulting **Size** is 12MB. Otherwise, the resulting **Size** is 8MB. The **Alignment** returned would always be 4MB, because it's the superset of all alignments in the resource array.

## Requirements

**Header:** d3d12_xs.h or d3d12_x.h  
**Library:** d3d12_xs.lib or d3d12_x.lib  
**Supported Platforms**: Xbox Series consoles and Xbox One family

## See Also

[ID3D12Device](../gc\reference\graphics\d3d12_x\interfaces\id3d12device/id3d12device.md)


