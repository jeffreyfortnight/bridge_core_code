---
author: sdgmiller
title: "Evict"
description: "Enables the page-out of data, which precludes GPU access of that data."
kindex: ID3D12Device::Evict
ms.author: xgdev
ms.topic: reference
edited: 00/00/0000
ms.ghast.git.hash: '0797841e74f7d55cba99a08948b601604799ef07'
ms.ghast.git.reporelativepath: sdk-api-src/content/d3d12/nf-d3d12-id3d12device-evict.md
ms.ghast.git.repourl: https://github.com/MicrosoftDocs/sdk-api.git
ms.ghast.translator.version: 1
permissioned-type: secret
---

# ID3D12Device::Evict


Enables the page-out of data, which precludes GPU access of that data.


## Syntax

```cpp
HRESULT Evict(
    UINT NumObjects,
    ID3D12Pageable const  ppObjects
)
```

### Parameters
*NumObjects*  
Type: UINT

The number of objects in the <i>ppObjects</i> array to evict from the device.


*ppObjects [in]*  
Type: ID3D12Pageable *const *

A pointer to a memory block that contains an array of [ID3D12Pageable](../../id3d12pageable/id3d12pageable_public.md) interface pointers for the objects.


Even though most D3D12 objects inherit from [ID3D12Pageable](../../id3d12pageable/id3d12pageable_public.md), residency changes are only supported on the following objects:
Descriptor Heaps, Heaps, Committed Resources, and Query Heaps


### Return value
Type: HRESULT

This method returns one of the [Direct3D 12 Return Codes](https://learn.microsoft.com/windows/desktop/direct3d12/d3d12-graphics-reference-returnvalues).


## Remarks

<b>Evict</b> persists the data associated with a resource to disk, and then removes the resource from the memory pool where it was located. This method should be called on the object which owns the physical memory: either a committed resource (which owns both virtual  and physical memory assignments) or a heap - noting that reserved resources do not have physical memory, and placed resources are borrowing memory from a heap.


Refer to the remarks for [MakeResident](./id3d12device_makeresident_public.md).

## Requirements

**Header:** d3d12_xs.h or d3d12_x.h  
**Library:** d3d12_xs.lib or d3d12_x.lib  
**Supported Platforms**: Xbox Series consoles and Xbox One family

## See Also

[ID3D12Device](../gc\reference\graphics\d3d12_x\interfaces\id3d12device/id3d12device.md)


