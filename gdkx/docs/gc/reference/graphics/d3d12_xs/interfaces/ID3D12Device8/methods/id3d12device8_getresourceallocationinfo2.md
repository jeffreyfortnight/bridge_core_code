---
author: sdgmiller
title: "GetResourceAllocationInfo2 (Xbox Series consoles)"
description: "Gets the size and alignment of memory required for a collection of resources on this adapter."
kindex: ID3D12Device8::GetResourceAllocationInfo2
ms.author: xgdev
ms.topic: reference
edited: 00/00/0000
ms.date: '08/01/2022'
permissioned-type: secret
---

# ID3D12Device8::GetResourceAllocationInfo2 (Xbox Series consoles)  

Gets the size and alignment of memory required for a collection of resources on this adapter. This API takes as input D3D12_RESOURCE_DESC1 structures, making it suitable for computing the size of feedback map resources.

## Syntax  
  
```cpp
D3D12_RESOURCE_ALLOCATION_INFO GetResourceAllocationInfo2(  
         UINT visibleMask,  
         UINT numResourceDescs,  
         const D3D12_RESOURCE_DESC1* pResourceDescs,  
         D3D12_RESOURCE_ALLOCATION_INFO1* pResourceAllocationInfo1  
)  
```  
  
### Parameters  
  
*visibleMask* &nbsp;&nbsp;  
Type: UINT  
  
For Xbox, set this to zero.

*numResourceDescs* &nbsp;&nbsp;  
Type: UINT  
  
The number of resource descriptors in the pResourceDescs array.

*pResourceDescs* &nbsp;&nbsp;\_In\_reads\_(numResourceDescs)  
Type: [D3D12_RESOURCE_DESC1*](../../../structs/d3d12_resource_desc1.md)  
  
An array of D3D12_RESOURCE_DESC1 structures that described the resources to get info about.
  
*pResourceAllocationInfo1* &nbsp;&nbsp;\_Out\_writes\_opt\_(numResourceDescs)  
Type: D3D12_RESOURCE_ALLOCATION_INFO1*  
  
An array of D3D12_RESOURCE_ALLOCATION_INFO1 structures that will be written with the resource allocation info for each individual resource referenced by the input pResourceDescs array.
  
  
### Return value  
Type: D3D12_RESOURCE_ALLOCATION_INFO
  
A D3D12_RESOURCE_ALLOCATION_INFO structure that provides info about video memory allocated for the specified array of resources.

## Remarks  
  
When you're using CreatePlacedResource, your application must use GetResourceAllocationInfo in order to understand the size and alignment characteristics of texture resources. The results of this method vary depending on the particular adapter, and must be treated as unique to this adapter and driver version.

Your application can't use the output of GetResourceAllocationInfo to understand packed mip properties of textures. To understand packed mip properties of textures, your application must use GetResourceTiling.

Texture resource sizes significantly differ from the information returned by GetResourceTiling, because some adapter architectures allocate extra memory for textures to reduce the effective bandwidth during common rendering scenarios. This even includes textures that have constraints on their texture layouts, or have standardized texture layouts. That extra memory can't be sparsely mapped nor remapped by an application using CreateReservedResource and UpdateTileMappings, so it isn't reported by GetResourceTiling.

Your application can forgo using GetResourceAllocationInfo for buffer resources (D3D12_RESOURCE_DIMENSION_BUFFER). Buffers have the same size on all adapters, which is merely the smallest multiple of 64KB that's greater or equal to D3D12_RESOURCE_DESC::Width.

When multiple resource descriptions are passed in, the C++ algorithm for calculating a structure size and alignment are used. For example, a three-element array with two tiny 64KB-aligned resources and a tiny 4MB-aligned resource, reports differing sizes based on the order of the array. If the 4MB aligned resource is in the middle, then the resulting Size is 12MB. Otherwise, the resulting Size is 8MB. The Alignment returned would always be 4MB, because it's the superset of all alignments in the resource array.
  
## Requirements  
  
**Header:** d3d12_xs.h  
  
**Library:** d3d12_xs.lib  
**Supported Platforms**: Xbox Series consoles  
  
## See also  
[Sampler Feedback Direct3D 12 API overview](https://learn.microsoft.com/gaming/gdk/_content/gc/graphics/newfeatures/sfs/sf-api-design)

[ID3D12Device8](./id3d12device8_serializestateobjectx.md)

  
  

