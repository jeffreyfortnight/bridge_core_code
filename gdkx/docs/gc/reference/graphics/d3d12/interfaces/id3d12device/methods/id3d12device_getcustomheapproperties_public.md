---
author: sdgmiller
title: "GetCustomHeapProperties"
description: "Divulges the equivalent custom heap properties that are used for non-custom heap types, based on the adapter's architectural properties."
kindex: ID3D12Device::GetCustomHeapProperties
ms.author: xgdev
ms.topic: reference
edited: 00/00/0000
ms.ghast.git.hash: 853cad16578c3a1fcfd7118e9bc2afe836df1a36
ms.ghast.git.reporelativepath: sdk-api-src/content/d3d12/nf-d3d12-id3d12device-getcustomheapproperties.md
ms.ghast.git.repourl: https://github.com/MicrosoftDocs/sdk-api.git
ms.ghast.translator.version: 1
permissioned-type: secret
---

# ID3D12Device::GetCustomHeapProperties


Divulges the equivalent custom heap properties that are used for non-custom heap types, based on the adapter's architectural properties.


## Syntax

```cpp
D3D12_HEAP_PROPERTIES GetCustomHeapProperties(
    UINT nodeMask,
    D3D12_HEAP_TYPE heapType
)
```

### Parameters
*nodeMask [in]*  
Type: UINT

For single-GPU operation, set this to zero.
If there are multiple GPU nodes, set a bit to identify the node (the  device's physical adapter).
Each bit in the mask corresponds to a single node.
Only 1 bit must be set.
See [Multi-adapter systems](https://learn.microsoft.com/windows/win32/direct3d12/multi-engine).


*heapType*  
Type: <b>[D3D12_HEAP_TYPE](../../../enums/d3d12_heap_type_public.md)</b>

A [D3D12_HEAP_TYPE](../../../enums/d3d12_heap_type_public.md)-typed value that specifies the heap to get properties for.
D3D12_HEAP_TYPE_CUSTOM is not supported as a parameter value.


### Return value
Type: D3D12_HEAP_PROPERTIES

Returns a [D3D12_HEAP_PROPERTIES](../../../structs/d3d12_heap_properties_public.md) structure that provides properties for the specified heap.
The <b>Type</b> member of the returned D3D12_HEAP_PROPERTIES is always D3D12_HEAP_TYPE_CUSTOM.


When [D3D12_FEATURE_DATA_ARCHITECTURE](../../../structs/d3d12_feature_data_architecture_public.md)::UMA is FALSE, the returned D3D12_HEAP_PROPERTIES members convert as follows:


<table>
<tr>
<th>Heap Type</th>
<th>How the returned D3D12_HEAP_PROPERTIES members convert</th>
</tr>
<tr>
<td>D3D12_HEAP_TYPE_UPLOAD</td>
<td><b>CPUPageProperty</b> = WRITE_COMBINE, <b>MemoryPoolPreference</b> = L0.
</td>
</tr>
<tr>
<td>D3D12_HEAP_TYPE_DEFAULT</td>
<td><b>CPUPageProperty</b> = NOT_AVAILABLE, <b>MemoryPoolPreference</b> = L1.
</td>
</tr>
<tr>
<td>D3D12_HEAP_TYPE_READBACK</td>
<td><b>CPUPageProperty</b> = WRITE_BACK, <b>MemoryPoolPreference</b> = L0.
</td>
</tr>
</table>


When D3D12_FEATURE_DATA_ARCHITECTURE::UMA is TRUE and D3D12_FEATURE_DATA_ARCHITECTURE::CacheCoherentUMA is FALSE, the returned D3D12_HEAP_PROPERTIES members convert as follows:


<table>
<tr>
<th>Heap Type</th>
<th>How the returned D3D12_HEAP_PROPERTIES members convert</th>
</tr>
<tr>
<td>D3D12_HEAP_TYPE_UPLOAD</td>
<td><b>CPUPageProperty</b> = WRITE_COMBINE, <b>MemoryPoolPreference</b> = L0.
</td>
</tr>
<tr>
<td>D3D12_HEAP_TYPE_DEFAULT</td>
<td><b>CPUPageProperty</b> = NOT_AVAILABLE, <b>MemoryPoolPreference</b> = L0.
</td>
</tr>
<tr>
<td>D3D12_HEAP_TYPE_READBACK</td>
<td><b>CPUPageProperty</b> = WRITE_BACK, <b>MemoryPoolPreference</b> = L0.
</td>
</tr>
</table>


When D3D12_FEATURE_DATA_ARCHITECTURE::UMA is TRUE and D3D12_FEATURE_DATA_ARCHITECTURE::CacheCoherentUMA is TRUE, the returned D3D12_HEAP_PROPERTIES members convert as follows:


<table>
<tr>
<th>Heap Type</th>
<th>How the returned D3D12_HEAP_PROPERTIES members convert</th>
</tr>
<tr>
<td>D3D12_HEAP_TYPE_UPLOAD</td>
<td><b>CPUPageProperty</b> = WRITE_BACK, <b>MemoryPoolPreference</b> = L0.
</td>
</tr>
<tr>
<td>D3D12_HEAP_TYPE_DEFAULT</td>
<td><b>CPUPageProperty</b> = NOT_AVAILABLE, <b>MemoryPoolPreference</b> = L0.
</td>
</tr>
<tr>
<td>D3D12_HEAP_TYPE_READBACK</td>
<td><b>CPUPageProperty</b> = WRITE_BACK, <b>MemoryPoolPreference</b> = L0.
</td>
</tr>
</table>


## Requirements

**Header:** d3d12_xs.h or d3d12_x.h  
**Library:** d3d12_xs.lib or d3d12_x.lib  
**Supported Platforms**: Xbox Series consoles and Xbox One family

## See Also

[ID3D12Device](../gc\reference\graphics\d3d12_x\interfaces\id3d12device/id3d12device.md)

