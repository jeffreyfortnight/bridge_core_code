---
author: sdgmiller
title: "CopyDescriptors"
description: "Copies descriptors from a source to a destination. (ID3D12Device.CopyDescriptors)"
kindex: ID3D12Device::CopyDescriptors
ms.author: xgdev
ms.topic: reference
edited: 00/00/0000
ms.ghast.git.hash: 12ea658d1d81468de8b2c521ed1e667942767c51
ms.ghast.git.reporelativepath: sdk-api-src/content/d3d12/nf-d3d12-id3d12device-copydescriptors.md
ms.ghast.git.repourl: https://github.com/MicrosoftDocs/sdk-api.git
ms.ghast.translator.version: 1
permissioned-type: secret
---

# ID3D12Device::CopyDescriptors


Copies descriptors from a source to a destination.


## Syntax

```cpp
void CopyDescriptors(
    UINT NumDestDescriptorRanges,
    const D3D12_CPU_DESCRIPTOR_HANDLE  pDestDescriptorRangeStarts,
    const UINT  pDestDescriptorRangeSizes,
    UINT NumSrcDescriptorRanges,
    const D3D12_CPU_DESCRIPTOR_HANDLE  pSrcDescriptorRangeStarts,
    const UINT  pSrcDescriptorRangeSizes,
    D3D12_DESCRIPTOR_HEAP_TYPE DescriptorHeapsType
)
```

### Parameters
*NumDestDescriptorRanges [in]*  
Type: UINT

The number of destination descriptor ranges to copy to.


*pDestDescriptorRangeStarts [in]*  
Type: const D3D12_CPU_DESCRIPTOR_HANDLE *

An array of <b>[D3D12_CPU_DESCRIPTOR_HANDLE](../../../structs/d3d12_cpu_descriptor_handle_public.md)</b> objects to copy to.

All the destination and source descriptors must be in heaps of the same [D3D12_DESCRIPTOR_HEAP_TYPE](../../../enums/d3d12_descriptor_heap_type_public.md).


*pDestDescriptorRangeSizes [in, optional]*  
Type: const UINT *

An array of destination descriptor range sizes to copy to.


*NumSrcDescriptorRanges [in]*  
Type: UINT

The number of source descriptor ranges to copy from.


*pSrcDescriptorRangeStarts [in]*  
Type: const D3D12_CPU_DESCRIPTOR_HANDLE *

An array of <b>[D3D12_CPU_DESCRIPTOR_HANDLE](../../../structs/d3d12_cpu_descriptor_handle_public.md)</b> objects to copy from.

> **Important:**  
> All elements in the *pSrcDescriptorRangeStarts* parameter must be in a non shader-visible descriptor heap. This is because shader-visible descriptor heaps may be created in **WRITE_COMBINE** memory or GPU local memory, which is prohibitively slow to read from. If your application manages descriptor heaps via copying the descriptors required for a given pass or frame from local "storage" descriptor heaps to the GPU-bound descriptor heap, use shader-opaque heaps for the storage heaps and copy into the GPU-visible heap as required.


*pSrcDescriptorRangeSizes [in, optional]*  
Type: const UINT *

An array of source descriptor range sizes to copy from.


*DescriptorHeapsType [in]*  
Type: D3D12_DESCRIPTOR_HEAP_TYPE

The [D3D12_DESCRIPTOR_HEAP_TYPE](../../../enums/d3d12_descriptor_heap_type_public.md)-typed value that specifies the type of descriptor heap to copy with. This is required as different descriptor types may have different sizes.

Both the source and destination descriptor heaps must have the same type, else the debug layer will emit an error.


### Return value
Type: void

None.

## Remarks

Where applicable, prefer [**ID3D12Device::CopyDescriptorsSimple**](../gc\reference\graphics\d3d12_x\interfaces\id3d12device/id3d12device.md) to this method. It can have a better CPU cache miss rate due to the linear nature of the copy.

## Requirements

**Header:** d3d12_xs.h or d3d12_x.h  
**Library:** d3d12_xs.lib or d3d12_x.lib  
**Supported Platforms**: Xbox Series consoles and Xbox One family

## See Also

[Copying Descriptors](https://learn.microsoft.com/windows/desktop/direct3d12/copying-descriptors)



[ID3D12Device](../gc\reference\graphics\d3d12_x\interfaces\id3d12device/id3d12device.md)


