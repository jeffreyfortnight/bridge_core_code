---
author: sdgmiller
title: "D3D12_FEATURE_DATA_EXISTING_HEAPS"
description: "Provides detail about whether the adapter supports creating heaps from existing system memory."
kindex: D3D12_FEATURE_DATA_EXISTING_HEAPS
ms.author: xgdev
ms.topic: reference
edited: 00/00/0000
ms.ghast.git.hash: '0797841e74f7d55cba99a08948b601604799ef07'
ms.ghast.git.reporelativepath: sdk-api-src/content/d3d12/ns-d3d12-d3d12_feature_data_existing_heaps.md
ms.ghast.git.repourl: https://github.com/MicrosoftDocs/sdk-api.git
ms.ghast.translator.version: 1
permissioned-type: secret
---

# D3D12_FEATURE_DATA_EXISTING_HEAPS


Provides detail about whether the adapter supports creating heaps from existing system memory. Such heaps are not intended for general use, but are exceptionally useful for diagnostic purposes, because they are guaranteed to persist even after the adapter faults or experiences a device-removal event. Persistence is not guaranteed for heaps returned by [ID3D12Device::CreateHeap](../interfaces/id3d12device/methods/id3d12device_createheap_public.md) or [ID3D12Device::CreateCommittedResource](../interfaces/id3d12device/methods/id3d12device_createcommittedresource_public.md), even when the heap resides in system memory.



## Syntax

```cpp
typedef struct D3D12_FEATURE_DATA_EXISTING_HEAPS
{
    BOOL Supported;
} D3D12_FEATURE_DATA_EXISTING_HEAPS
```

### Members
*Supported*  
Type: BOOL

<b>TRUE</b> if the adapter can create a heap from existing system memory. Otherwise, <b>FALSE</b>.


## Remarks

For a variety of performance and compatibility reasons, applications should not make use of this feature except for diagnostic purposes. In particular, heaps created using this feature only support system-memory heaps with cross-adapter properties, which precludes many optimization opportunities that typical application scenarios could otherwise take advantage of.

## Requirements

**Header:** d3d12_xs.h or d3d12_x.h  
**Library:** d3d12_xs.lib or d3d12_x.lib  
**Supported Platforms**: Xbox Series consoles and Xbox One family

## See Also

[Core Structures](https://learn.microsoft.com/windows/desktop/direct3d12/direct3d-12-structures)



[D3D12_FEATURE](../enums/d3d12_feature_public.md)



[ID3D12Device::CreateCommittedResource](../interfaces/id3d12device/methods/id3d12device_createcommittedresource_public.md)



[ID3D12Device::CreateHeap](../interfaces/id3d12device/methods/id3d12device_createheap_public.md)
