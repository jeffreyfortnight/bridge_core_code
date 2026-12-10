---
author: sdgmiller
title: "EnqueueMakeResident"
description: "Asynchronously makes objects resident for the device."
kindex: ID3D12Device3::EnqueueMakeResident
ms.author: xgdev
ms.topic: reference
edited: 00/00/0000
ms.ghast.git.hash: '0797841e74f7d55cba99a08948b601604799ef07'
ms.ghast.git.reporelativepath: sdk-api-src/content/d3d12/nf-d3d12-id3d12device3-enqueuemakeresident.md
ms.ghast.git.repourl: https://github.com/MicrosoftDocs/sdk-api.git
ms.ghast.translator.version: 1
permissioned-type: secret
---

# ID3D12Device3::EnqueueMakeResident


Asynchronously makes objects resident for the device.


## Syntax

```cpp
HRESULT EnqueueMakeResident(
    D3D12_RESIDENCY_FLAGS Flags,
    UINT NumObjects,
    ID3D12Pageable const  ppObjects,
    ID3D12Fence  pFenceToSignal,
    UINT64 FenceValueToSignal
)
```

### Parameters
*Flags*  
Type: D3D12_RESIDENCY_FLAGS

Controls whether the objects should be made resident if the application is over its memory budget.


*NumObjects*  
Type: UINT

The number of objects  in the <i>ppObjects</i> array to make resident for the device.


*ppObjects [in]*  
Type: ID3D12Pageable *const *

A pointer to a memory block; contains an array of [ID3D12Pageable](../../id3d12pageable/id3d12pageable_public.md) interface pointers for the objects.


Even though most D3D12 objects inherit from [ID3D12Pageable](../../id3d12pageable/id3d12pageable_public.md), residency changes are only supported on the following:

<ul>
<li>descriptor heaps</li>
<li>heaps</li>
<li>committed resources</li>
<li>query heaps</li>
</ul>


*pFenceToSignal [in]*  
Type: ID3D12Fence *

A pointer to the fence used to signal when the work is done.


*FenceValueToSignal*  
Type: UINT64

An unsigned 64-bit value signaled to the fence when the work is done.


### Return value
Type: HRESULT

This method returns one of the [Direct3D 12 Return Codes](https://learn.microsoft.com/windows/desktop/direct3d12/d3d12-graphics-reference-returnvalues).


## Remarks

<b>EnqueueMakeResident</b> performs the same actions as [MakeResident](../../id3d12device/methods/id3d12device_makeresident_public.md), but does not wait for the resources to be made resident. Instead, <b>EnqueueMakeResident</b> signals a fence when the work is done.

The system will not allow work that references the resources that are being made resident by using <b>EnqueueMakeResident</b> before its fence is signaled. Instead, calls to this API are guaranteed to signal their corresponding fence in order, so the same fence can be used from call to call.

## Requirements

**Header:** d3d12_xs.h or d3d12_x.h  
**Library:** d3d12_xs.lib or d3d12_x.lib  
**Supported Platforms**: Xbox Series consoles and Xbox One family

## See Also

[ID3D12Device](../gc\reference\graphics\d3d12_x\interfaces\id3d12device/id3d12device.md)



[ID3D12Device3](../gc\reference\graphics\d3d12_x\interfaces\id3d12device3/id3d12device3.md)

