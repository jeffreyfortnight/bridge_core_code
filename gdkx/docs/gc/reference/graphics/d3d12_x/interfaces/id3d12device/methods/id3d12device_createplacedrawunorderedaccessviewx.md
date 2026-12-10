---
author: sdgmiller
title: "CreatePlacedRawUnorderedAccessViewX (Xbox One family)"
description: "Creates an unordered access view descriptor directly from a resource and a resource view description, without creating an intermediate ID3D12Resource API object."
kindex: ID3D12Device::CreatePlacedRawUnorderedAccessViewX
ms.author: mattbron
ms.topic: reference
edited: 07/20/2019
quality: good
ms.date: '08/01/2022'
permissioned-type: secret
---

# ID3D12Device::CreatePlacedRawUnorderedAccessViewX (Xbox One family)  

Creates an unordered access view (UAV) descriptor directly from a resource and a resource view description, without creating an intermediate [ID3D12Resource](../../id3d12resource/id3d12resource.md) object.  

## Syntax  
  
```cpp
void CreatePlacedRawUnorderedAccessViewX(  
         const D3D12_RESOURCE_DESC* pResourceDesc,  
         const D3D12XBOX_UNORDERED_ACCESS_VIEW_DESC* pDesc,  
         D3D12_CPU_DESCRIPTOR_HANDLE DestDescriptor  
)  
```  
  
### Parameters  
  
*pResourceDesc* &nbsp;&nbsp;\_In\_  
Type: [D3D12_RESOURCE_DESC*](https://learn.microsoft.com/windows/desktop/api/d3d12/ns-d3d12-d3d12_resource_desc)  
  
The resource description as a pointer to a [D3D12_RESOURCE_DESC](https://learn.microsoft.com/windows/desktop/api/d3d12/ns-d3d12-d3d12_resource_desc) structure.  

*pDesc* &nbsp;&nbsp;\_In\_  
Type: [D3D12XBOX_UNORDERED_ACCESS_VIEW_DESC*](../../../structs/d3d12xbox_unordered_access_view_desc.md)  
  
The unordered access view description as a pointer to a **D3D12XBOX_UNORDERED_ACCESS_VIEW_DESC** structure.

The **ResourceLocation** member of *pDesc* must contain a valid (non-zero) GPU virtual address.  

*DestDescriptor* &nbsp;&nbsp;\_In\_  
Type: [D3D12_CPU_DESCRIPTOR_HANDLE](https://learn.microsoft.com/windows/desktop/api/d3d12/ns-d3d12-d3d12_cpu_descriptor_handle)  
  
The CPU descriptor as a **D3D12_CPU_DESCRIPTOR_HANDLE** structure.  
  
### Return value

Type: void
  
## Remarks  
  
This extension API is intended for low-overhead use of UAV content, such as compute shader pipeline inputs and outputs that are always accessed as UAVs. Without an [ID3D12Resource](https://learn.microsoft.com/windows/desktop/api/d3d12/nn-d3d12-id3d12resource) API object pointing to the resource content, operations such as [CopyTextureRegion](https://learn.microsoft.com/windows/desktop/api/d3d12/nf-d3d12-id3d12graphicscommandlist-copytextureregion) and resource barriers cannot be performed. Resource content associated with placed, raw UAV descriptors is excluded from validation.  
  
## Requirements  
  
**Header:** d3d12_x.h
  
**Library:** d3d12_x.lib
  
**Supported platforms:** Xbox One family  
  
## See also

[ID3D12Device](../gc\reference\graphics\d3d12\interfaces\id3d12device10/id3d12device10_public.md)
  


