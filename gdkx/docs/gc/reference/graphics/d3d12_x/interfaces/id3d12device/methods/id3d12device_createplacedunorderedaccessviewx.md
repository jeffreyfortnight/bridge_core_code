---
author: sdgmiller
title: "CreatePlacedUnorderedAccessViewX (Xbox One family)"
description: "Places an unordered access view (UAV)."
kindex: ID3D12Device::CreatePlacedUnorderedAccessViewX
ms.author: mattbron
ms.topic: reference
edited: '08/05/2019'
ms.date: '08/01/2022'
permissioned-type: secret
---

# ID3D12Device::CreatePlacedUnorderedAccessViewX (Xbox One family)  

Places an unordered access view (UAV).

## Syntax  
  
```cpp
void CreatePlacedUnorderedAccessViewX(  
         ID3D12Resource* pResource,  
         const D3D12XBOX_UNORDERED_ACCESS_VIEW_DESC* pDesc,  
         D3D12_CPU_DESCRIPTOR_HANDLE DestDescriptor  
)  
```  
  
### Parameters  
  
*pResource* &nbsp;&nbsp;\_In\_opt\_  
Type: [ID3D12Resource](https://learn.microsoft.com/windows/win32/api/d3d12/nn-d3d12-id3d12resource)*  
  
The resource as a pointer to **ID3D12Resource**.
  
*pDesc* &nbsp;&nbsp;\_In\_opt\_  
Type: [D3D12XBOX_UNORDERED_ACCESS_VIEW_DESC*](../../../structs/d3d12xbox_unordered_access_view_desc.md)  
  
The description of the UAV, as a pointer to a **D3D12XBOX_UNORDERED_ACCESS_VIEW_DESC** structure.
  
*DestDescriptor* &nbsp;&nbsp;\_In\_  
Type: [D3D12_CPU_DESCRIPTOR_HANDLE](https://learn.microsoft.com/windows/desktop/api/d3d12/ns-d3d12-d3d12_cpu_descriptor_handle)  
  
The destination descriptor as a **D3D12_CPU_DESCRIPTOR_HANDLE** structure.
  
### Return value

Type: void

## Remarks

In some situations, you can use **CreatePlacedShaderResourceViewX** to skip over the step of creating a resource and, instead, create resource view descriptors directly from a graphics virtual address and the resource format and dimensions.
  
## Requirements  
  
**Header:** d3d12_x.h
  
**Library:** d3d12_x.lib
  
**Supported platforms:** Xbox One family  
  
## See also

[ID3D12Device](../gc\reference\graphics\d3d12\interfaces\id3d12device10/id3d12device10_public.md)  
[CreatePlacedResourceX](../gc\reference\graphics\d3d12_x\interfaces\id3d12device/id3d12device.md)  
[CreateComponentPlacedResourceX](../gc\reference\graphics\d3d12_x\interfaces\id3d12device/id3d12device.md)  


