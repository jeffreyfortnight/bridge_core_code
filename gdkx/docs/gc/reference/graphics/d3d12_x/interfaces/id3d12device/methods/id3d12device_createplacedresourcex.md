---
author: sdgmiller
title: "CreatePlacedResourceX (Xbox One family)"
description: "Places an entire resource."
kindex: ID3D12Device::CreatePlacedResourceX
ms.author: mattbron
ms.topic: reference
edited: '08/05/2019'
quality: good
ms.date: '08/01/2022'
permissioned-type: secret
---

# ID3D12Device::CreatePlacedResourceX (Xbox One family)  

Places an entire resource.

## Syntax  
  
```cpp
HRESULT CreatePlacedResourceX(  
         D3D12_GPU_VIRTUAL_ADDRESS ResourceLocation,  
         const D3D12_RESOURCE_DESC* pDesc,  
         D3D12_RESOURCE_STATES InitialState,  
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
Type: [D3D12_RESOURCE_DESC*](https://learn.microsoft.com/windows/desktop/api/d3d12/ns-d3d12-d3d12_resource_desc)  
  
The resource's description as a pointer to a **D3D12_RESOURCE_DESC** structure.  

*InitialState* &nbsp;&nbsp;  
Type: [D3D12_RESOURCE_STATES](../../../enums/d3d12_resource_states.md)  
  
The initial resource-usage state of the resource, as a bitwise-OR'd combination of **D3D12_RESOURCE_STATES** enumeration constants. For Xbox One, the **D3D12_RESOURCE_STATES** enumeration has additional, Xbox-specific enumeration constants, such as an indication of whether a compressed color is to be preserved.  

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

This method is used in conjunction with [CopyPageMappingsX](../../id3d12commandqueue/methods/id3d12commandqueue_copypagemappingsx.md) to update resource mappings at runtime.

Using **CreatePlacedResourceX** is similar to fully mapping a reserved resource to an offset within a heap, but the virtual address space associated with a heap may be reused as well.

For more information, see [CreatePlacedResource](https://learn.microsoft.com/windows/win32/api/d3d12/nf-d3d12-id3d12device-createplacedresource).

## Requirements  
  
**Header:** d3d12_x.h
  
**Library:** d3d12_x.lib
  
**Supported platforms:** Xbox One family  
  
## See also

[ID3D12Device](../gc\reference\graphics\d3d12\interfaces\id3d12device10/id3d12device10_public.md)


