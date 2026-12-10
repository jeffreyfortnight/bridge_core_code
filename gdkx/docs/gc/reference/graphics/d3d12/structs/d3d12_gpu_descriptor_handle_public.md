---
author: sdgmiller
title: "D3D12_GPU_DESCRIPTOR_HANDLE"
description: "Describes a GPU descriptor handle."
kindex: D3D12_GPU_DESCRIPTOR_HANDLE
ms.author: xgdev
ms.topic: reference
edited: 00/00/0000
ms.ghast.git.hash: ac665cf65de41f7b0c7ffc55c01ca15c3a05ee0f
ms.ghast.git.reporelativepath: sdk-api-src/content/d3d12/ns-d3d12-d3d12_gpu_descriptor_handle.md
ms.ghast.git.repourl: https://github.com/MicrosoftDocs/sdk-api.git
ms.ghast.translator.version: 1
permissioned-type: secret
---

# D3D12_GPU_DESCRIPTOR_HANDLE


Describes a GPU descriptor handle.



## Syntax

```cpp
typedef struct D3D12_GPU_DESCRIPTOR_HANDLE
{
    UINT64 ptr;
} D3D12_GPU_DESCRIPTOR_HANDLE
```

### Members
*ptr*  
Type: UINT64

The address of the descriptor.


## Remarks

This structure is returned by [ID3D12DescriptorHeap::GetGPUDescriptorHandleForHeapStart](../interfaces/id3d12descriptorheap/methods/id3d12descriptorheap_getgpudescriptorhandleforheapstart_public.md).


This structure is passed into the following methods:


<ul>
<li>
[ID3D12GraphicsCommandList::ClearUnorderedAccessViewFloat](../interfaces/id3d12graphicscommandlist/methods/id3d12graphicscommandlist_clearunorderedaccessviewfloat_public.md)
</li>
<li>
[ID3D12GraphicsCommandList::ClearUnorderedAccessViewUint](../interfaces/id3d12graphicscommandlist/methods/id3d12graphicscommandlist_clearunorderedaccessviewuint_public.md)
</li>
<li>
[ID3D12GraphicsCommandList:SetComputeRootDescriptorTable](../interfaces/id3d12graphicscommandlist/methods/id3d12graphicscommandlist_setcomputerootdescriptortable_public.md)
</li>
<li>
[ID3D12GraphicsCommandList::SetGraphicsRootDescriptorTable](../interfaces/id3d12graphicscommandlist/methods/id3d12graphicscommandlist_setgraphicsrootdescriptortable_public.md)
</li>
</ul>

To get the handle increment size use [ID3D12Device.GetDescriptorHandleIncrementSize](../interfaces/id3d12device/methods/id3d12device_getdescriptorhandleincrementsize_public.md)

## Requirements

**Header:** d3d12_xs.h or d3d12_x.h  
**Library:** d3d12_xs.lib or d3d12_x.lib  
**Supported Platforms**: Xbox Series consoles and Xbox One family

## See Also

[CD3DX12_GPU_DESCRIPTOR_HANDLE](https://learn.microsoft.com/windows/desktop/direct3d12/cd3dx12-gpu-descriptor-handle)
[ID3D12Device.GetDescriptorHandleIncrementSize](../interfaces/id3d12device/methods/id3d12device_getdescriptorhandleincrementsize_public.md)


[Core Structures](https://learn.microsoft.com/windows/desktop/direct3d12/direct3d-12-structures)
