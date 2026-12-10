---
author: sdgmiller
title: "D3D12_CPU_DESCRIPTOR_HANDLE"
description: "Describes a CPU descriptor handle."
kindex: D3D12_CPU_DESCRIPTOR_HANDLE
ms.author: xgdev
ms.topic: reference
edited: 00/00/0000
ms.ghast.git.hash: ac665cf65de41f7b0c7ffc55c01ca15c3a05ee0f
ms.ghast.git.reporelativepath: sdk-api-src/content/d3d12/ns-d3d12-d3d12_cpu_descriptor_handle.md
ms.ghast.git.repourl: https://github.com/MicrosoftDocs/sdk-api.git
ms.ghast.translator.version: 1
permissioned-type: secret
---

# D3D12_CPU_DESCRIPTOR_HANDLE


Describes a CPU descriptor handle.



## Syntax

```cpp
typedef struct D3D12_CPU_DESCRIPTOR_HANDLE
{
    SIZE_T ptr;
} D3D12_CPU_DESCRIPTOR_HANDLE
```

### Members
*ptr*  
Type: SIZE_T

The address of  the descriptor.


## Remarks

This structure is returned by the following methods:


<ul>
<li>
[ID3D12DescriptorHeap::GetCPUDescriptorHandleForHeapStart](../interfaces/id3d12descriptorheap/methods/id3d12descriptorheap_getcpudescriptorhandleforheapstart_public.md)
</li>
</ul>
This structure is passed into the following methods:


<ul>
<li>
[ID3D12Device::CopyDescriptors](../interfaces/id3d12device/methods/id3d12device_copydescriptors_public.md)
</li>
<li>
[ID3D12Device::CopyDescriptorsSimple](../interfaces/id3d12device/methods/id3d12device_copydescriptorssimple_public.md)
</li>
<li>
[ID3D12Device::CreateConstantBufferView](../interfaces/id3d12device/methods/id3d12device_createconstantbufferview_public.md)
</li>
<li>
[ID3D12Device::CreateShaderResourceView](../interfaces/id3d12device/methods/id3d12device_createshaderresourceview_public.md)
</li>
<li>
[ID3D12Device::CreateUnorderedAccessView](../interfaces/id3d12device/methods/id3d12device_createunorderedaccessview_public.md)
</li>
<li>
[ID3D12Device::CreateRenderTargetView](../interfaces/id3d12device/methods/id3d12device_createrendertargetview_public.md)
</li>
<li>
[ID3D12Device::CreateDepthStencilView](../interfaces/id3d12device/methods/id3d12device_createdepthstencilview_public.md)
</li>
<li>
[ID3D12Device::CreateSampler](../interfaces/id3d12device/methods/id3d12device_createsampler_public.md)
</li>
<li>
[ID3D12GraphicsCommandList::ClearDepthStencilView](../interfaces/id3d12graphicscommandlist/methods/id3d12graphicscommandlist_cleardepthstencilview_public.md)
</li>
<li>
[ID3D12GraphicsCommandList::ClearRenderTargetView](../../d3d12_xs/interfaces/ID3D12GraphicsCommandList/methods/id3d12graphicscommandlist_clearrendertargetview_xs.md)
</li>
<li>
[ID3D12GraphicsCommandList::ClearUnorderedAccessViewUint](../interfaces/id3d12graphicscommandlist/methods/id3d12graphicscommandlist_clearunorderedaccessviewuint_public.md)
</li>
<li>
[ID3D12GraphicsCommandList::ClearUnorderedAccessViewFloat](../interfaces/id3d12graphicscommandlist/methods/id3d12graphicscommandlist_clearunorderedaccessviewfloat_public.md)
</li>
<li>
[ID3D12GraphicsCommandList::OMSetRenderTargets](../interfaces/id3d12graphicscommandlist/methods/id3d12graphicscommandlist_omsetrendertargets_public.md)
</li>
</ul>

To get the handle increment size use [ID3D12Device.GetDescriptorHandleIncrementSize](../interfaces/id3d12device/methods/id3d12device_getdescriptorhandleincrementsize_public.md)

## Requirements

**Header:** d3d12_xs.h or d3d12_x.h  
**Library:** d3d12_xs.lib or d3d12_x.lib  
**Supported Platforms**: Xbox Series consoles and Xbox One family

## See Also

[CD3DX12_CPU_DESCRIPTOR_HANDLE](https://learn.microsoft.com/windows/desktop/direct3d12/cd3dx12-cpu-descriptor-handle)
[ID3D12Device.GetDescriptorHandleIncrementSize](../interfaces/id3d12device/methods/id3d12device_getdescriptorhandleincrementsize_public.md)


[Core Structures](https://learn.microsoft.com/windows/desktop/direct3d12/direct3d-12-structures)
