---
author: sdgmiller
title: "CreateCommittedResourceX (Xbox One family)"
description: "Creates both a resource and an implicit heap large enough to contain the entire resource. The resource is mapped to the heap."
kindex: ID3D12Device::CreateCommittedResourceX
ms.author: mattbron
ms.topic: reference
edited: '08/05/2019'
quality: good
ms.date: '08/01/2022'
permissioned-type: secret
---

# ID3D12Device::CreateCommittedResourceX (Xbox One family)  

Creates both a resource and an implicit heap large enough to contain the entire resource. The resource is mapped to the heap.  

## Syntax  
  
```cpp
HRESULT CreateCommittedResourceX(  
         const D3D12_HEAP_PROPERTIES* pHeapProperties,  
         D3D12_HEAP_FLAGS HeapFlags,  
         const D3D12XBOX_RESOURCE_DESC* pResourceDesc,  
         D3D12_RESOURCE_STATES InitialState,  
         const D3D12_CLEAR_VALUE* pOptimizedClearValue,  
         REFIID riidResource,  
         void** ppvResource  
)  
```  
  
### Parameters  
  
*pHeapProperties* &nbsp;&nbsp;\_In\_  
Type: [D3D12_HEAP_PROPERTIES*](https://learn.microsoft.com/windows/desktop/api/d3d12/ns-d3d12-d3d12_heap_properties)  
  
A pointer to a **D3D12_HEAP_PROPERTIES** structure that provides properties for the resource's heap.  

*HeapFlags* &nbsp;&nbsp;  
Type: [D3D12_HEAP_FLAGS](https://learn.microsoft.com/windows/win32/api/d3d12/ne-d3d12-d3d12_heap_flags)
  
Heap options as a bitwise-OR'd combination of **D3D12_HEAP_FLAGS** enumeration constants.  

*pResourceDesc* &nbsp;&nbsp;\_In\_  
Type: [D3D12XBOX_RESOURCE_DESC*](../../../structs/d3d12xbox_resource_desc.md)  
  
A pointer to a **D3D12XBOX_RESOURCE_DESC** structure that describes the resource.  

*InitialState* &nbsp;&nbsp;  
Type: [D3D12_RESOURCE_STATES](../../../enums/d3d12_resource_states.md)  
  
The initial state of the resource, as a bitwise-OR'd combination of **D3D12_RESOURCE_STATES** enumeration constants.  

When a resource is created together with a **D3D12_HEAP_TYPE_UPLOAD** heap, *InitialState* must be **D3D_RESOURCE_STATE_GENERIC_READ**. When a resource is created together with a **D3D12_HEAP_TYPE_READBACK** heap, *InitialState* must be **D3D12_RESOURCE_STATE_COPY_DEST**.  

*pOptimizedClearValue* &nbsp;&nbsp;\_In\_opt\_  
Type: [D3D12_CLEAR_VALUE*](https://learn.microsoft.com/windows/desktop/api/d3d12/ns-d3d12-d3d12_clear_value)  
  
Specifies a **D3D12_CLEAR_VALUE** that describes the default value for a clear color.  

*riidResource* &nbsp;&nbsp;  
Type: REFIID  
  
The globally unique identifier (GUID) for the resource interface. This is an input parameter. To retrieve the [REFIID](https://learn.microsoft.com/openspecs/windows_protocols/ms-oaut/bbde795f-5398-42d8-9f59-3613da03c318) (or GUID) of the interface to the command queue, use the [__uuidof()](https://learn.microsoft.com/cpp/cpp/uuidof-operator?view=vs-2019) macro. For example, to get the GUID of the interface to a resource:

```cpp
__uuidof(ID3D12Resource)  
```

Although *riidResource* is most commonly the GUID for *ID3D12Resource*, it can be any GUID for any interface. If the resource object doesn't support the interface for this GUID, creation fails and returns **E_NOINTERFACE**.  

*ppvResource* &nbsp;&nbsp;\_Outptr\_opt\_  
Type: void**  
  
A pointer to memory that receives the requested interface pointer to the created resource object. **ppvResource** can be **null**, to enable capability testing; when **CreateCommittedResourceX** is called with **ppvResource** set to **null**, no object will be created and **S_FALSE** will be returned when **pResourceDesc** is valid.  

### Return value

Type: HRESULT
  
**E_OUTOFMEMORY** if there's not enough memory to create the resource. For other possible return values, see the [Direct3D 12 return codes](https://learn.microsoft.com/windows/desktop/direct3d12/d3d12-graphics-reference-returnvalues).  
  
## Remarks  
  
This function creates both a resource and an implicit heap large enough to contain the entire resource, which is mapped there. The application cannot obtain the created heap. The application must ensure the GPU can no longer read or write to this resource before releasing the final reference on the resource.  

The implicit heap is made resident for GPU access before the function returns to the application. For more information, see [Residency](https://learn.microsoft.com/windows/win32/direct3d12/residency).  

The resource GPU VA mapping cannot be changed. For more information, see [UpdateTileMappings](https://learn.microsoft.com/windows/win32/api/d3d12/nf-d3d12-id3d12commandqueue-updatetilemappings) and [Volume Tiled Resources](https://learn.microsoft.com/windows/win32/direct3d12/volume-tiled-resources).  

This function is thread safe.
  
## Requirements  
  
**Header:** d3d12_x.h
  
**Library:** d3d12_x.lib
  
**Supported platforms:** Xbox One family  
  
## See also

[ID3D12Device](../gc\reference\graphics\d3d12\interfaces\id3d12device10/id3d12device10_public.md)


