---
author: sdgmiller
title: "CreateComponentPlacedResourceX2 (Xbox Series consoles)"
description: "Places a component of a resource (subresource)."
kindex: ID3D12Device11::CreateComponentPlacedResourceX2
ms.author: xgdev
ms.topic: reference
edited: 00/00/0000
ms.date: 02/10/2023
permissioned-type: secret
---

# ID3D12Device11::CreateComponentPlacedResourceX2 (Xbox Series consoles)  

Places a component of a resource (subresource).

## Syntax  
  
```cpp
HRESULT CreateComponentPlacedResourceX2(  
         const D3D12XBOX_COMPONENT_PLACED_ADDRESSES* pComponentLocations,  
         const D3D12_RESOURCE_DESC1* pDesc,  
         D3D12_BARRIER_LAYOUT InitialLayout,  
         const D3D12_CLEAR_VALUE* pOptimizedClearValue,  
         REFIID riid,  
         void** ppvResource  
)  
```  
  
### Parameters  
  
*pComponentLocations* &nbsp;&nbsp;\_In\_  
Type: [D3D12XBOX_COMPONENT_PLACED_ADDRESSES*](../gc\reference\graphics\d3d12_x\structs/d3d12xbox_component_placed_addresses.md)  

The component locations as a **D3D12XBOX_COMPONENT_PLACED_ADDRESSES** structure.  

*pDesc* &nbsp;&nbsp;\_In\_  
Type: [D3D12_RESOURCE_DESC1*](https://learn.microsoft.com/windows/desktop/api/d3d12/ns-d3d12-d3d12_resource_desc1)  

The description of the resource or subresource, as a pointer to a **D3D12_RESOURCE_DESC1** structure.  

*InitialLayout* &nbsp;&nbsp;  
Type: D3D12_BARRIER_LAYOUT

The initial layout of the texture resource; **D3D12_BARRIER_LAYOUT::D3D12_BARRIER_LAYOUT_UNDEFINED** for buffers.  

*pOptimizedClearValue* &nbsp;&nbsp;\_In\_opt\_  
Type: [D3D12_CLEAR_VALUE*](https://learn.microsoft.com/windows/desktop/api/d3d12/ns-d3d12-d3d12_clear_value)  

The optimized value to be used for clearing the component, as a pointer to a **D3D12_CLEAR_VALUE** structure.  

*riid* &nbsp;&nbsp;  
Type: REFIID  
  
The globally unique identifier (GUID) for the resource interface, [ID3D12Resource](https://learn.microsoft.com/windows/desktop/api/d3d12/nn-d3d12-id3d12resource).

To retrieve the [REFIID](https://learn.microsoft.com/openspecs/windows_protocols/ms-oaut/bbde795f-5398-42d8-9f59-3613da03c318) (or GUID) of the interface to the resource, use the [__uuidof()](https://learn.microsoft.com/cpp/cpp/uuidof-operator?view=vs-2019) macro. For example, to get the GUID of the interface to a command list, do the following:

```cpp
__uuidof(ID3D12Resource)  
```

*ppvResource* &nbsp;&nbsp;\_Outptr\_opt\_  
Type: void**  
  
The resource.  
  
### Return value

Type: HRESULT
  
One of the [Direct3D 12 return codes](https://learn.microsoft.com/windows/desktop/direct3d12/d3d12-graphics-reference-returnvalues).

## Remarks

Use **CreateComponentPlacedResourceX2** to create, at runtime, the offline and placement resources that you can pre-process by using the [XG library](../gc\reference\graphics\xg__NR/xg_members.md). The **XG library** provides a layout for the FMask and CMask settings.

**CreateComponentPlacedResourceX2** is similar to [CreatePlacedResourceX1](../gc\reference\graphics\d3d12_xs\interfaces\ID3D12Device11/id3d12device11.md) but allows the title to specify up to four separate virtual addresses that represent the individual pieces of the resource.

Unlike [CreateComponentPlacedResourceX1](../gc\reference\graphics\d3d12_x\interfaces\id3d12device\methods/id3d12device_createcomponentplacedresourcex1.md), this method takes a [D3D12_RESOURCE_DESC1](https://learn.microsoft.com/windows/desktop/api/d3d12/ns-d3d12-d3d12_resource_desc1) to allow the use of a sampler feedback mip region.

  
## Requirements  
  
**Header:** d3d12_xs.h  
**Library:** d3d12_xs.lib  
**Supported platforms:** Xbox Series consoles  
  
## See also

[ID3D12Device11](./id3d12device11_rehydrateraytracingaccelerationstructurex.md)

[CreateComponentPlacedResourceX](../gc\reference\graphics\d3d12_x\interfaces\id3d12device\methods/id3d12device_createcomponentplacedresourcex.md)

[CreateComponentPlacedResourceX1](../gc\reference\graphics\d3d12_x\interfaces\id3d12device\methods/id3d12device_createcomponentplacedresourcex1.md)

[CreatePlacedResourceX1](../gc\reference\graphics\d3d12_xs\interfaces\ID3D12Device11/id3d12device11.md)
  


