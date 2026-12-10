---
author: sdgmiller
title: "MakeResident"
description: "Makes objects resident for the device."
kindex: ID3D12Device::MakeResident
ms.author: xgdev
ms.topic: reference
edited: 00/00/0000
ms.ghast.git.hash: '0797841e74f7d55cba99a08948b601604799ef07'
ms.ghast.git.reporelativepath: sdk-api-src/content/d3d12/nf-d3d12-id3d12device-makeresident.md
ms.ghast.git.repourl: https://github.com/MicrosoftDocs/sdk-api.git
ms.ghast.translator.version: 1
permissioned-type: secret
---

# ID3D12Device::MakeResident


Makes objects resident for the device.


## Syntax

```cpp
HRESULT MakeResident(
    UINT NumObjects,
    ID3D12Pageable const  ppObjects
)
```

### Parameters
*NumObjects*  
Type: UINT

The number of objects  in the <i>ppObjects</i> array to make resident for the device.


*ppObjects [in]*  
Type: ID3D12Pageable *const *

A pointer to a memory block that contains an array of [ID3D12Pageable](../../id3d12pageable/id3d12pageable_public.md) interface pointers for the objects.


Even though most D3D12 objects inherit from [ID3D12Pageable](../../id3d12pageable/id3d12pageable_public.md), residency changes are only supported on the following objects:
Descriptor Heaps, Heaps, Committed Resources, and Query Heaps


### Return value
Type: HRESULT

This method returns one of the [Direct3D 12 Return Codes](https://learn.microsoft.com/windows/desktop/direct3d12/d3d12-graphics-reference-returnvalues).


## Remarks

<b>MakeResident</b> loads the data associated with a resource from disk, and re-allocates the memory from the resource's appropriate memory pool. This method should be called on the object which owns the physical memory.


Use this method, and [Evict](./id3d12device_evict_public.md), to manage GPU video memory, noting that this was done automatically in D3D11, but now has to be done by the app in D3D12.

<b>MakeResident</b> and [Evict](./id3d12device_evict_public.md) can help applications manage the residency budget on many adapters. <b>MakeResident</b> explicitly pages-in data and, then, precludes page-out so the GPU can access the data. <b>Evict</b> enables page-out.

Some GPU architectures do not benefit from residency manipulation, due to the lack of sufficient GPU virtual address space. Use [D3D12_FEATURE_DATA_GPU_VIRTUAL_ADDRESS_SUPPORT](../../../structs/d3d12_feature_data_gpu_virtual_address_support_public.md) and [IDXGIAdapter3::QueryVideoMemoryInfo](https://learn.microsoft.com/windows/desktop/api/dxgi1_4/nf-dxgi1_4-idxgiadapter3-queryvideomemoryinfo) to recognize when the maximum GPU VA space per-process is too small or roughly the same size as the residency budget. For such architectures, the residency budget will always be constrained by the amount of GPU virtual address space. [Evict](./id3d12device_evict_public.md) will not free-up any residency budget on such systems.


Applications must handle <b>MakeResident</b> failures, even if there appears to be enough residency budget available. Physical memory fragmentation and adapter architecture quirks can preclude the utilization of large contiguous ranges. Applications should free up more residency budget before trying again.


<b>MakeResident</b> is ref-counted, such that [Evict](./id3d12device_evict_public.md) must be called the same amount of times as <b>MakeResident</b> before <b>Evict</b> takes effect. Objects that support residency are made resident during creation, so a single <b>Evict</b> call will actually evict the object.

Applications must use fences to ensure the GPU doesn't use non-resident objects. <b>MakeResident</b> must return before the GPU executes a command list that references the object. [Evict](./id3d12device_evict_public.md) must be called after the GPU finishes executing a command list that references the object.

Evicted objects still consume the same GPU virtual address and same amount of GPU virtual address space. Therefore, resource descriptors and other GPU virtual address references are not invalidated after [Evict](./id3d12device_evict_public.md).

## Requirements

**Header:** d3d12_xs.h or d3d12_x.h  
**Library:** d3d12_xs.lib or d3d12_x.lib  
**Supported Platforms**: Xbox Series consoles and Xbox One family

## See Also

[ID3D12Device](../gc\reference\graphics\d3d12_x\interfaces\id3d12device/id3d12device.md)


