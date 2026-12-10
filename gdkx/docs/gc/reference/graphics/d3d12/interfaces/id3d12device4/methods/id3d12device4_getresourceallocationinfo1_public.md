---
author: sdgmiller
title: "GetResourceAllocationInfo1 (Xbox Series consoles)"
description: "Gets rich info about the size and alignment of memory required for a collection of resources on this adapter. (ID3D12Device4::GetResourceAllocationInfo1)"
kindex: ID3D12Device4::GetResourceAllocationInfo1
ms.author: xgdev
ms.topic: reference
edited: 00/00/0000
ms.ghast.git.hash: 12ea658d1d81468de8b2c521ed1e667942767c51
ms.ghast.git.reporelativepath: sdk-api-src/content/d3d12/nf-d3d12-id3d12device4-getresourceallocationinfo1.md
ms.ghast.git.repourl: https://github.com/MicrosoftDocs/sdk-api.git
ms.ghast.translator.version: 1
permissioned-type: secret
---

# ID3D12Device4::GetResourceAllocationInfo1 (Xbox Series consoles)  


Gets rich info about the size and alignment of memory required for a collection of resources on this adapter. Also see [ID3D12Device::GetResourceAllocationInfo](../../id3d12device/methods/id3d12device_getresourceallocationinfo_public.md).

In addition to the [D3D12_RESOURCE_ALLOCATION_INFO](../../../structs/d3d12_resource_allocation_info_public.md) returned from the method, this version also returns an array of [D3D12_RESOURCE_ALLOCATION_INFO1](../../../structs/d3d12_resource_allocation_info1_public.md) structures, which provide additional details for each resource description passed as input. See the *pResourceAllocationInfo1* parameter.


## Syntax

```cpp
D3D12_RESOURCE_ALLOCATION_INFO GetResourceAllocationInfo1(
    UINT visibleMask,
    UINT numResourceDescs,
    const D3D12_RESOURCE_DESC  pResourceDescs,
    D3D12_RESOURCE_ALLOCATION_INFO1  pResourceAllocationInfo1
)
```

### Parameters
*visibleMask [in]*  
Type: UINT

For single-GPU operation, set this to zero. If there are multiple GPU nodes, then set bits to identify the nodes (the device's physical adapters). Each bit in the mask corresponds to a single node. Also see [Multi-adapter systems](https://learn.microsoft.com/windows/win32/direct3d12/multi-engine).


*numResourceDescs [in]*  
Type: UINT

The number of resource descriptors in the *pResourceDescs* array. This is also the size (the number of elements in) *pResourceAllocationInfo1*.


*pResourceDescs [in]*  
Type: const D3D12_RESOURCE_DESC *

An array of **D3D12_RESOURCE_DESC** structures that described the resources to get info about.


*pResourceAllocationInfo1 [out]*  
Type: D3D12_RESOURCE_ALLOCATION_INFO1 *

An array of [D3D12_RESOURCE_ALLOCATION_INFO1](../../../structs/d3d12_resource_allocation_info1_public.md) structures, containing additional details for each resource description passed as input. This makes it simpler for your application to allocate a heap for multiple resources, and without manually computing offsets for where each resource should be placed.


### Return value
Type: D3D12_RESOURCE_ALLOCATION_INFO

A [D3D12_RESOURCE_ALLOCATION_INFO](../../../structs/d3d12_resource_allocation_info_public.md) structure that provides info about video memory allocated for the specified array of resources.


## Remarks

When you're using [CreatePlacedResource](../../id3d12device/methods/id3d12device_createplacedresource_public.md), your application must use **GetResourceAllocationInfo** in order to understand the size and alignment characteristics of texture resources. The results of this method vary depending on the particular adapter, and must be treated as unique to this adapter and driver version.

Your application can't use the output of **GetResourceAllocationInfo** to understand packed mip properties of textures. To understand packed mip properties of textures, your application must use [GetResourceTiling](../../id3d12device/methods/id3d12device_getresourcetiling_public.md).

Texture resource sizes significantly differ from the information returned by **GetResourceTiling**, because some adapter architectures allocate extra memory for textures to reduce the effective bandwidth during common rendering scenarios. This even includes textures that have constraints on their texture layouts, or have standardized texture layouts. That extra memory can't be sparsely mapped nor remapped by an application using [CreateReservedResource](../../id3d12device/methods/id3d12device_createreservedresource_public.md) and [UpdateTileMappings](../../id3d12commandqueue/methods/id3d12commandqueue_updatetilemappings_public.md), so it isn't reported by **GetResourceTiling**.

Your application can forgo using **GetResourceAllocationInfo** for buffer resources ([D3D12_RESOURCE_DIMENSION_BUFFER](../gc\reference\graphics\d3d12_x\enums/d3d12_resource_dimension.md)). Buffers have the same size on all adapters, which is merely the smallest multiple of 64KB that's greater or equal to [D3D12_RESOURCE_DESC::Width](../../../structs/d3d12_resource_desc_public.md).

When multiple resource descriptions are passed in, the C++ algorithm for calculating a structure size and alignment are used. For example, a three-element array with two tiny 64KB-aligned resources and a tiny 4MB-aligned resource, reports differing sizes based on the order of the array. If the 4MB aligned resource is in the middle, then the resulting **Size** is 12MB. Otherwise, the resulting **Size** is 8MB. The **Alignment** returned would always be 4MB, because it's the superset of all alignments in the resource array.

## Requirements

**Header:** d3d12_xs.h  
**Library:** d3d12_xs.lib  
**Supported Platforms**: Xbox Series consoles

## See Also

[ID3D12Device4](../gc\reference\graphics\d3d12\interfaces\id3d12device4/id3d12device4_public.md)

