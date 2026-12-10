---
author: sdgmiller
title: "CreateUnorderedAccessView"
description: "Creates a view for unordered accessing."
kindex: ID3D12Device::CreateUnorderedAccessView
ms.author: xgdev
ms.topic: reference
edited: 00/00/0000
ms.ghast.git.hash: a4321813ee4fbf1e64c464ee5c895e07494f784a
ms.ghast.git.reporelativepath: sdk-api-src/content/d3d12/nf-d3d12-id3d12device-createunorderedaccessview.md
ms.ghast.git.repourl: https://github.com/MicrosoftDocs/sdk-api.git
ms.ghast.translator.version: 1
permissioned-type: secret
---

# ID3D12Device::CreateUnorderedAccessView


Creates a view for unordered accessing.


## Syntax

```cpp
void CreateUnorderedAccessView(
    ID3D12Resource  pResource,
    ID3D12Resource  pCounterResource,
    const D3D12_UNORDERED_ACCESS_VIEW_DESC  pDesc,
    D3D12_CPU_DESCRIPTOR_HANDLE DestDescriptor
)
```

### Parameters
*pResource*  
Type: ID3D12Resource *

A pointer to the [ID3D12Resource](../gc\reference\graphics\d3d12_xs\interfaces\ID3D12Resource/id3d12resource_xs.md) object that represents the unordered access.

At least one of <i>pResource</i> or <i>pDesc</i> must be provided.

A null <i>pResource</i> is used to initialize a null descriptor, which guarantees Direct3D 11-like null binding behavior (reading 0s, writes are discarded), but must have a valid <i>pDesc</i> in order to determine the descriptor type.


*pCounterResource*  
Type: ID3D12Resource *

The [ID3D12Resource](../gc\reference\graphics\d3d12_xs\interfaces\ID3D12Resource/id3d12resource_xs.md) for the counter (if any) associated with the UAV.

If <i>pCounterResource</i> is not specified, then the <b>CounterOffsetInBytes</b> member of the [D3D12_BUFFER_UAV](../../../structs/d3d12_buffer_uav_public.md) structure must be 0.

If <i>pCounterResource</i> is specified, then there is a counter associated with the UAV, and the runtime performs validation of the following requirements:

<ul>
<li>The <b>StructureByteStride</b> member of the [D3D12_BUFFER_UAV](../../../structs/d3d12_buffer_uav_public.md) structure must be greater than 0.
</li>
<li>The format must be DXGI_FORMAT_UNKNOWN.
</li>
<li>The D3D12_BUFFER_UAV_FLAG_RAW flag (a [D3D12_BUFFER_UAV_FLAGS](../gc\reference\graphics\d3d12_xs\enums/d3d12_buffer_uav_flags_xs.md) enumeration constant) must not be set.
</li>
<li>Both of the resources (<i>pResource</i> and <i>pCounterResource</i>) must be buffers.
</li>
<li>The <b>CounterOffsetInBytes</b> member of the [D3D12_BUFFER_UAV](../../../structs/d3d12_buffer_uav_public.md) structure must be a multiple of **D3D12_UAV_COUNTER_PLACEMENT_ALIGNMENT** (4096), and must be within the range of the counter resource.
</li>
<li><i>pResource</i> cannot be NULL
</li>
<li><i>pDesc</i> cannot be NULL.
</li>
</ul>


*pDesc*  
Type: const D3D12_UNORDERED_ACCESS_VIEW_DESC *

A pointer to a [D3D12_UNORDERED_ACCESS_VIEW_DESC](../../../structs/d3d12_unordered_access_view_desc_public.md) structure that describes the unordered-access view.

A null <i>pDesc</i> is used to initialize a default descriptor, if possible. This behavior is identical to the D3D11 null descriptor behavior, where defaults are filled in. This behavior inherits the resource format and dimension (if not typeless) and for buffers UAVs target a full buffer and are typed, and for textures UAVs target the first mip and all array slices. Not all resources support null descriptor initialization.


*DestDescriptor [in]*  
Type: D3D12_CPU_DESCRIPTOR_HANDLE

Describes the CPU descriptor handle that represents the start of the heap that holds the unordered-access view.


### Return value
Type: void

None.

## Requirements

**Header:** d3d12_xs.h or d3d12_x.h  
**Library:** d3d12_xs.lib or d3d12_x.lib  
**Supported Platforms**: Xbox Series consoles and Xbox One family

## See Also

[ID3D12Device](../gc\reference\graphics\d3d12_x\interfaces\id3d12device/id3d12device.md)

