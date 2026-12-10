---
author: sdgmiller
title: "CreateComponentPlacedResourceX1 (Xbox One family)"
description: "Places a component of a resource (subresource) described by D3D12XBOX_RESOURCE_DESC."
kindex: ID3D12Device::CreateComponentPlacedResourceX1
ms.author: mattbron
ms.topic: reference
edited: '08/05/2019'
quality: good
ms.date: '08/01/2022'
permissioned-type: secret
---

# ID3D12Device::CreateComponentPlacedResourceX1 (Xbox One family)  

Places a component of a resource (subresource) described by a [D3D12XBOX_RESOURCE_DESC](../../../structs/d3d12xbox_resource_desc.md).  

## Syntax  
  
```cpp
HRESULT CreateComponentPlacedResourceX1(  
         const D3D12XBOX_COMPONENT_PLACED_ADDRESSES* pComponentLocations,  
         const D3D12XBOX_RESOURCE_DESC* pDesc,  
         D3D12_RESOURCE_STATES InitialState,  
         const D3D12_CLEAR_VALUE* pOptimizedClearValue,  
         REFIID riid,  
         void** ppvResource  
)  
```  
  
### Parameters  
  
*pComponentLocations* &nbsp;&nbsp;\_In\_  
Type: [D3D12XBOX_COMPONENT_PLACED_ADDRESSES*](../../../structs/d3d12xbox_component_placed_addresses.md)  
  
The component locations as a **D3D12XBOX_COMPONENT_PLACED_ADDRESSES** structure.  

*pDesc* &nbsp;&nbsp;\_In\_  
Type: [D3D12XBOX_RESOURCE_DESC*](../../../structs/d3d12xbox_resource_desc.md)  
  
The description of the resource or subresource, as a pointer to a **D3D12XBOX_RESOURCE_DESC** structure.  

*InitialState* &nbsp;&nbsp;  
Type: [D3D12_RESOURCE_STATES](../../../enums/d3d12_resource_states.md)  
  
The initial resource-usage state of the resource component, as a bitwise-OR'd combination of D3D12_RESOURCE_STATES enumeration constants. For Xbox One, the **D3D12_RESOURCE_STATES** enumeration has additional, Xbox-specific enumeration constants, such as an indication of whether a compressed color is to be preserved.  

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

Use **CreateComponentPlacedResourceX1** to create, at runtime, the offline and placement resources that you can pre-process by using the [XG library](../gc\reference\graphics\xg__NR/xg_members.md). The **XG library** provides a layout for the FMask and CMask settings.

**CreateComponentPlacedResourceX1** is similar to [CreatePlacedResourceX](../gc\reference\graphics\d3d12_x\interfaces\id3d12device/id3d12device.md) but allows the title to specify up to four separate virtual addresses that represent the individual pieces of the resource.
  
## Requirements  
  
**Header:** d3d12_x.h
  
**Library:** d3d12_x.lib
  
**Supported platforms:** Xbox One family  
  
## See also

[ID3D12Device](../gc\reference\graphics\d3d12\interfaces\id3d12device10/id3d12device10_public.md)
  


