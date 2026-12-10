---
author: sdgmiller
title: "D3D12_HEAP_PROPERTIES"
description: "Describes heap properties."
kindex: D3D12_HEAP_PROPERTIES
ms.author: xgdev
ms.topic: reference
edited: 00/00/0000
ms.ghast.git.hash: 0e7907e2c66e2417796b3afd55d5bbcf787d4186
ms.ghast.git.reporelativepath: sdk-api-src/content/d3d12/ns-d3d12-d3d12_heap_properties.md
ms.ghast.git.repourl: https://github.com/MicrosoftDocs/sdk-api.git
ms.ghast.translator.version: 1
permissioned-type: secret
---

# D3D12_HEAP_PROPERTIES


Describes heap properties.



## Syntax

```cpp
typedef struct D3D12_HEAP_PROPERTIES
{
    D3D12_HEAP_TYPE Type;
    D3D12_CPU_PAGE_PROPERTY CPUPageProperty;
    D3D12_MEMORY_POOL MemoryPoolPreference;
    UINT CreationNodeMask;
    UINT VisibleNodeMask;
} D3D12_HEAP_PROPERTIES
```

### Members
*Type*  
Type: D3D12_HEAP_TYPE

A [D3D12_HEAP_TYPE](../enums/d3d12_heap_type_public.md)-typed value that specifies the type of heap.


*CPUPageProperty*  
Type: D3D12_CPU_PAGE_PROPERTY

A [D3D12_CPU_PAGE_PROPERTY](../enums/d3d12_cpu_page_property_public.md)-typed value that specifies the CPU-page properties for the heap.


*MemoryPoolPreference*  
Type: D3D12_MEMORY_POOL

A [D3D12_MEMORY_POOL](../enums/d3d12_memory_pool_public.md)-typed value that specifies the memory pool for the heap.


*CreationNodeMask*  
Type: UINT

For multi-adapter operation, this indicates the node where the resource should be created.

Exactly one bit of this UINT must be set. See [Multi-adapter systems](https://learn.microsoft.com/windows/win32/direct3d12/multi-engine).

Passing zero is equivalent to passing one, in order to simplify the usage of single-GPU adapters.


*VisibleNodeMask*  
Type: UINT

For multi-adapter operation, this indicates the set of nodes where the resource is visible.

<i>VisibleNodeMask</i> must have the same bit set that is set in <i>CreationNodeMask</i>. <i>VisibleNodeMask</i> can *also* have additional bits set for cross-node resources, but doing so can potentially reduce performance for resource accesses, so you should do so only when needed.

Passing zero is equivalent to passing one, in order to simplify the usage of single-GPU adapters.


## Remarks

This structure is used by the following:

<ul>
<li>
[D3D12_HEAP_DESC](./d3d12_heap_desc_public.md) structure
</li>
<li>
[ID3D12Resource::GetHeapProperties](../interfaces/id3d12resource/methods/id3d12resource_getheapproperties_public.md)
</li>
<li>
[ID3D12Device::GetCustomHeapProperties](../interfaces/id3d12device/methods/id3d12device_getcustomheapproperties_public.md)
</li>
<li>
[ID3D12Device::CreateCommittedResource](../interfaces/id3d12device/methods/id3d12device_createcommittedresource_public.md)
</li>
</ul>
Valid combinations of struct member values:

<ul>
<li>When <b>Type</b> is [D3D12_HEAP_TYPE](../enums/d3d12_heap_type_public.md)_CUSTOM,
<b>CPUPageProperty</b> and <b>MemoryPoolPreference</b> must not be ..._UNKNOWN.
</li>
<li>When <b>Type</b> is not D3D12_HEAP_TYPE_CUSTOM,
<b>CPUPageProperty</b> and <b>MemoryPoolPreference</b> must be ..._UNKNOWN.
</li>
<li>When using D3D12_HEAP_TYPE_CUSTOM and [D3D12_MEMORY_POOL](../enums/d3d12_memory_pool_public.md)_L1, on NUMA adapters,
<b>CPUPageProperty</b> must be [D3D12_CPU_PAGE_PROPERTY](../enums/d3d12_cpu_page_property_public.md)_NOT_AVAILABLE.
To differentiate NUMA from UMA adapters, see
[D3D12_FEATURE](../enums/d3d12_feature_public.md)_ARCHITECTURE and
[D3D12_FEATURE_DATA_ARCHITECTURE](./d3d12_feature_data_architecture_public.md).
</li>
</ul>

## Requirements

**Header:** d3d12_xs.h or d3d12_x.h  
**Library:** d3d12_xs.lib or d3d12_x.lib  
**Supported Platforms**: Xbox Series consoles and Xbox One family

## See Also

[CD3DX12_HEAP_PROPERTIES](https://learn.microsoft.com/windows/win32/direct3d12/cd3dx12-heap-properties)

[Core structures](https://learn.microsoft.com/windows/win32/direct3d12/direct3d-12-structures)

[Descriptor heaps](https://learn.microsoft.com/windows/win32/direct3d12/descriptor-heaps)

