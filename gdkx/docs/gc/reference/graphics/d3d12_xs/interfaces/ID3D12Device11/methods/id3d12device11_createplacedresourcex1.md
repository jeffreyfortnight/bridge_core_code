---
author: sdgmiller
title: "CreatePlacedResourceX1 (Xbox Series consoles)"
description: "Places an entire resource."
kindex: ID3D12Device11::CreatePlacedResourceX1
ms.author: xgdev
ms.topic: reference
edited: 00/00/0000
ms.date: 02/10/2023
permissioned-type: secret
---

# ID3D12Device11::CreatePlacedResourceX1 (Xbox Series consoles)  

Places an entire resource.

## Syntax  
  
```cpp
HRESULT CreatePlacedResourceX1(  
         D3D12_GPU_VIRTUAL_ADDRESS ResourceLocation,
         const D3D12_RESOURCE_DESC1* pDesc,
         D3D12_BARRIER_LAYOUT InitialLayout,
         const D3D12_CLEAR_VALUE* pOptimizedClearValue,
         REFIID riid,  
         void** ppvResource  
)  
```  
  
### Parameters  
  
*ResourceLocation* &nbsp;&nbsp;\_In\_  
Type: D3D12_GPU_VIRTUAL_ADDRESS  
  
The address of the resource (a UINT64).  

*pDesc* &nbsp;&nbsp;\_In\_  
Type: [D3D12_RESOURCE_DESC1*](https://learn.microsoft.com/windows/desktop/api/d3d12/ns-d3d12-d3d12_resource_desc1)  
  
The resource's description as a pointer to a **D3D12_RESOURCE_DESC1** structure.  

*InitialLayout* &nbsp;&nbsp;  
Type: D3D12_BARRIER_LAYOUT
  
The initial layout of the texture resource; **D3D12_BARRIER_LAYOUT::D3D12_BARRIER_LAYOUT_UNDEFINED** for buffers.  

*pOptimizedClearValue* &nbsp;&nbsp;\_In\_opt\_  
Type: [D3D12_CLEAR_VALUE*](https://learn.microsoft.com/windows/desktop/api/d3d12/ns-d3d12-d3d12_clear_value)  
  
Color optimizations that can benefit some GPU architectures that store a clear color in their resource descriptors. A pointer to a **D3D12_CLEAR_VALUE** structure.  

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

This method is used in conjunction with [CopyPageMappingsX](../gc\reference\graphics\d3d12_x\interfaces\id3d12commandqueue\methods/id3d12commandqueue_copypagemappingsx.md) to update resource mappings at runtime.

Using **CreatePlacedResourceX1** is similar to fully mapping a reserved resource to an offset within a heap, but the virtual address space associated with a heap may be reused as well.

Unlike [CreatePlacedResourceX](../gc\reference\graphics\d3d12_x\interfaces\id3d12device\methods/id3d12device_createplacedresourcex.md), this method takes a [D3D12_RESOURCE_DESC1](https://learn.microsoft.com/windows/desktop/api/d3d12/ns-d3d12-d3d12_resource_desc1) to allow the use of a sampler feedback mip region.

To specify virtual addresses for the individual pieces of the resource, refer to [CreateComponentPlacedResourceX2](../gc\reference\graphics\d3d12_xs\interfaces\ID3D12Device11/id3d12device11.md)

For more information, see [CreatePlacedResource](https://learn.microsoft.com/windows/win32/api/d3d12/nf-d3d12-id3d12device-createplacedresource).

## Requirements  
  
**Header:** d3d12_xs.h  
**Library:** d3d12_xs.lib  
**Supported platforms:** Xbox Series consoles  
  
## See also

[ID3D12Device11](./id3d12device11_rehydrateraytracingaccelerationstructurex.md)

[CreatePlacedResourceX](../gc\reference\graphics\d3d12_x\interfaces\id3d12device\methods/id3d12device_createplacedresourcex.md)

[CreateComponentPlacedResourceX2](../gc\reference\graphics\d3d12_xs\interfaces\ID3D12Device11/id3d12device11.md)
  


