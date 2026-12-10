---
author: sdgmiller
title: "CopyDescriptorsSimple"
description: "Copies descriptors from a source to a destination. (ID3D12Device.CopyDescriptorsSimple)"
kindex: ID3D12Device::CopyDescriptorsSimple
ms.author: xgdev
ms.topic: reference
edited: 00/00/0000
ms.ghast.git.hash: 12ea658d1d81468de8b2c521ed1e667942767c51
ms.ghast.git.reporelativepath: sdk-api-src/content/d3d12/nf-d3d12-id3d12device-copydescriptorssimple.md
ms.ghast.git.repourl: https://github.com/MicrosoftDocs/sdk-api.git
ms.ghast.translator.version: 1
permissioned-type: secret
---

# ID3D12Device::CopyDescriptorsSimple


Copies descriptors from a source to a destination.


## Syntax

```cpp
void CopyDescriptorsSimple(
    UINT NumDescriptors,
    D3D12_CPU_DESCRIPTOR_HANDLE DestDescriptorRangeStart,
    D3D12_CPU_DESCRIPTOR_HANDLE SrcDescriptorRangeStart,
    D3D12_DESCRIPTOR_HEAP_TYPE DescriptorHeapsType
)
```

### Parameters
*NumDescriptors [in]*  
Type: UINT

The number of descriptors to copy.


*DestDescriptorRangeStart [in]*  
Type: D3D12_CPU_DESCRIPTOR_HANDLE

A <b>[D3D12_CPU_DESCRIPTOR_HANDLE](../../../structs/d3d12_cpu_descriptor_handle_public.md)</b> that describes the destination descriptors to start to copy to.

The destination and source descriptors must be in heaps of the same [D3D12_DESCRIPTOR_HEAP_TYPE](../../../enums/d3d12_descriptor_heap_type_public.md).


*SrcDescriptorRangeStart [in]*  
Type: D3D12_CPU_DESCRIPTOR_HANDLE

A <b>[D3D12_CPU_DESCRIPTOR_HANDLE](../../../structs/d3d12_cpu_descriptor_handle_public.md)</b> that describes the source descriptors to start to copy from.

> **Important:**  
> The *SrcDescriptorRangeStart* parameter must be in a non shader-visible descriptor heap. This is because shader-visible descriptor heaps may be created in **WRITE_COMBINE** memory or GPU local memory, which is prohibitively slow to read from. If your application manages descriptor heaps via copying the descriptors required for a given pass or frame from local "storage" descriptor heaps to the GPU-bound descriptor heap, then use shader-opaque heaps for the storage heaps and copy into the GPU-visible heap as required.


*DescriptorHeapsType [in]*  
Type: D3D12_DESCRIPTOR_HEAP_TYPE

The [D3D12_DESCRIPTOR_HEAP_TYPE](../../../enums/d3d12_descriptor_heap_type_public.md)-typed value that specifies the type of descriptor heap to copy with. This is required as different descriptor types may have different sizes.

Both the source and destination descriptor heaps must have the same type, else the debug layer will emit an error.


### Return value
Type: void

None.

## Remarks

Where applicable, prefer this method to [**ID3D12Device::CopyDescriptors**](../gc\reference\graphics\d3d12_x\interfaces\id3d12device/id3d12device.md). It can have a better CPU cache miss rate due to the linear nature of the copy.

## Requirements

**Header:** d3d12_xs.h or d3d12_x.h  
**Library:** d3d12_xs.lib or d3d12_x.lib  
**Supported Platforms**: Xbox Series consoles and Xbox One family

## See Also

[Copying Descriptors](https://learn.microsoft.com/windows/desktop/direct3d12/copying-descriptors)



[ID3D12Device](../gc\reference\graphics\d3d12_x\interfaces\id3d12device/id3d12device.md)


