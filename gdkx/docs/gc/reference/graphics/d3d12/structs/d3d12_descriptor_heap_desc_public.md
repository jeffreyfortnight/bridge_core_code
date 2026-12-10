---
author: sdgmiller
title: "D3D12_DESCRIPTOR_HEAP_DESC"
description: "Describes the descriptor heap."
kindex: D3D12_DESCRIPTOR_HEAP_DESC
ms.author: xgdev
ms.topic: reference
edited: 00/00/0000
ms.ghast.git.hash: 853cad16578c3a1fcfd7118e9bc2afe836df1a36
ms.ghast.git.reporelativepath: sdk-api-src/content/d3d12/ns-d3d12-d3d12_descriptor_heap_desc.md
ms.ghast.git.repourl: https://github.com/MicrosoftDocs/sdk-api.git
ms.ghast.translator.version: 1
permissioned-type: secret
---

# D3D12_DESCRIPTOR_HEAP_DESC


Describes the descriptor heap.



## Syntax

```cpp
typedef struct D3D12_DESCRIPTOR_HEAP_DESC
{
    D3D12_DESCRIPTOR_HEAP_TYPE Type;
    UINT NumDescriptors;
    D3D12_DESCRIPTOR_HEAP_FLAGS Flags;
    UINT NodeMask;
} D3D12_DESCRIPTOR_HEAP_DESC
```

### Members
*Type*  
Type: D3D12_DESCRIPTOR_HEAP_TYPE

A [D3D12_DESCRIPTOR_HEAP_TYPE](../enums/d3d12_descriptor_heap_type_public.md)-typed value that specifies the types of descriptors in the heap.


*NumDescriptors*  
Type: UINT

The number of descriptors in the heap.


*Flags*  
Type: D3D12_DESCRIPTOR_HEAP_FLAGS

A combination of [D3D12_DESCRIPTOR_HEAP_FLAGS](../../d3d12_x/enums/d3d12_descriptor_heap_flags.md)-typed values that are combined by using a bitwise OR operation. The resulting value specifies options for the heap.


*NodeMask*  
Type: UINT

For single-adapter operation, set this to zero.
If there are multiple adapter nodes, set a bit to identify the node (one of the device's physical adapters) to which the descriptor heap applies.
Each bit in the mask corresponds to a single node.
Only one bit must be set.
See [Multi-adapter systems](https://learn.microsoft.com/windows/win32/direct3d12/multi-engine).


## Remarks

This structure is used by the following:


<ul>
<li>
[ID3D12DescriptorHeap::GetDesc](../interfaces/id3d12descriptorheap/methods/id3d12descriptorheap_getdesc_public.md)
</li>
<li>
[ID3D12Device::CreateDescriptorHeap](../interfaces/id3d12device/methods/id3d12device_createdescriptorheap_public.md)
</li>
</ul>

## Requirements

**Header:** d3d12_xs.h or d3d12_x.h  
**Library:** d3d12_xs.lib or d3d12_x.lib  
**Supported Platforms**: Xbox Series consoles and Xbox One family

## See Also

[Core Structures](https://learn.microsoft.com/windows/win32/direct3d12/direct3d-12-structures)



[Creating Descriptor Heaps](https://learn.microsoft.com/windows/win32/direct3d12/creating-descriptor-heaps)



[Descriptor Heaps](https://learn.microsoft.com/windows/win32/direct3d12/descriptor-heaps)
