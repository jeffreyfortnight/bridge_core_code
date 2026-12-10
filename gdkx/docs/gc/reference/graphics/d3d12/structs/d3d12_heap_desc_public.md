---
author: sdgmiller
title: "D3D12_HEAP_DESC"
description: "Describes a heap."
kindex: D3D12_HEAP_DESC
ms.author: xgdev
ms.topic: reference
edited: 00/00/0000
ms.ghast.git.hash: '0797841e74f7d55cba99a08948b601604799ef07'
ms.ghast.git.reporelativepath: sdk-api-src/content/d3d12/ns-d3d12-d3d12_heap_desc.md
ms.ghast.git.repourl: https://github.com/MicrosoftDocs/sdk-api.git
ms.ghast.translator.version: 1
permissioned-type: secret
---

# D3D12_HEAP_DESC


Describes a heap.



## Syntax

```cpp
typedef struct D3D12_HEAP_DESC
{
    UINT64 SizeInBytes;
    D3D12_HEAP_PROPERTIES Properties;
    UINT64 Alignment;
    D3D12_HEAP_FLAGS Flags;
} D3D12_HEAP_DESC
```

### Members
*SizeInBytes*  
Type: UINT64

The size, in bytes, of the heap.
To avoid wasting memory, applications should pass <i>SizeInBytes</i> values which are multiples of the effective <i>Alignment</i>;
but non-aligned <i>SizeInBytes</i> is also supported, for convenience.
To find out how large a heap must be to support textures with undefined layouts and adapter-specific sizes, call [ID3D12Device::GetResourceAllocationInfo](../interfaces/id3d12device/methods/id3d12device_getresourceallocationinfo_public.md).


*Properties*  
Type: D3D12_HEAP_PROPERTIES

A [D3D12_HEAP_PROPERTIES](./d3d12_heap_properties_public.md) structure that describes the heap properties.


*Alignment*  
Type: UINT64

The alignment value for the heap.  Valid values:


<table>
<tr>
<th>Value</th>
<th>Description</th>
</tr>
<tr>
<td>0
</td>
<td>An alias for 64KB.
</td>
</tr>
<tr>
<td>D3D12_DEFAULT_RESOURCE_PLACEMENT_ALIGNMENT
</td>
<td>#defined as 64KB.
</td>
</tr>
<tr>
<td>D3D12_DEFAULT_MSAA_RESOURCE_PLACEMENT_ALIGNMENT
</td>
<td>#defined as 4MB.
An application must decide whether the heap will contain multi-sample anti-aliasing (MSAA), in which case, the application must choose D3D12_DEFAULT_MSAA_RESOURCE_PLACEMENT_ALIGNMENT.
</td>
</tr>
</table>


*Flags*  
Type: D3D12_HEAP_FLAGS

A combination of [D3D12_HEAP_FLAGS](../../d3d12_x/enums/d3d12_heap_flags.md)-typed values that are combined by using a bitwise-OR operation.
The resulting value identifies heap options.
When creating heaps to support adapters with resource heap tier 1, an application must choose some flags.


## Remarks

This structure is used by the [CreateHeap](../interfaces/id3d12device/methods/id3d12device_createheap_public.md) method, and returned by the [GetDesc](https://learn.microsoft.com/windows/desktop/direct3d12/id3d12heap-getdesc) method.

## Requirements

**Header:** d3d12_xs.h or d3d12_x.h  
**Library:** d3d12_xs.lib or d3d12_x.lib  
**Supported Platforms**: Xbox Series consoles and Xbox One family

## See Also

[CD3DX12_HEAP_DESC](https://learn.microsoft.com/windows/desktop/direct3d12/cd3dx12-heap-desc)



[Core Structures](https://learn.microsoft.com/windows/desktop/direct3d12/direct3d-12-structures)



[Descriptor Heaps](https://learn.microsoft.com/windows/desktop/direct3d12/descriptor-heaps)

