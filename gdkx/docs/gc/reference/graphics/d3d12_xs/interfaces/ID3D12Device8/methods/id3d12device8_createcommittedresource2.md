---
author: sdgmiller
title: "CreateCommittedResource2 (Xbox Series consoles)"
description: "Creates both a resource and a heap, such that the heap is big enough to contain the entire resource, and the resource is mapped to the heap."
kindex: ID3D12Device8::CreateCommittedResource2
ms.author: xgdev
ms.topic: reference
edited: 00/00/0000
ms.date: '08/01/2022'
permissioned-type: secret
---

# ID3D12Device8::CreateCommittedResource2 (Xbox Series consoles)  

Creates both a resource and a heap, such that the heap is big enough to contain the entire resource, and the resource is mapped to the heap.    

## Syntax  
  
```cpp
HRESULT CreateCommittedResource2(  
         const D3D12_HEAP_PROPERTIES* pHeapProperties,  
         D3D12_HEAP_FLAGS HeapFlags,  
         const D3D12_RESOURCE_DESC1* pDesc,  
         D3D12_RESOURCE_STATES InitialResourceState,  
         const D3D12_CLEAR_VALUE* pOptimizedClearValue,  
         ID3D12ProtectedResourceSession* pProtectedSession,  
         REFIID riidResource,  
         void** ppvResource  
)  
```  
  
### Parameters  
  
*pHeapProperties* &nbsp;&nbsp;\_In\_  
Type: D3D12_HEAP_PROPERTIES*  
  
A pointer to a D3D12_HEAP_PROPERTIES structure that provides properties for the resource's heap.   
  
*HeapFlags* &nbsp;&nbsp;  
Type: [D3D12_HEAP_FLAGS](../gc\reference\graphics\d3d12_x\enums/d3d12_heap_flags.md)  
  
Heap options, as a bitwise-OR'd combination of D3D12_HEAP_FLAGS enumeration constants. 
  
*pDesc* &nbsp;&nbsp;\_In\_  
Type: [D3D12_RESOURCE_DESC1*](../../../structs/d3d12_resource_desc1.md)  
  
A pointer to a D3D12_RESOURCE_DESC1 structure that describes the resource.    
  
*InitialResourceState* &nbsp;&nbsp;  
Type: [D3D12_RESOURCE_STATES](../gc\reference\graphics\d3d12_x\enums/d3d12_resource_states.md)  
  
The initial state of the resource, as a bitwise-OR'd combination of D3D12_RESOURCE_STATES enumeration constants.

When you create a resource together with a D3D12_HEAP_TYPE_UPLOAD heap, you must set InitialResourceState to D3D12_RESOURCE_STATE_GENERIC_READ.

When you create a resource together with a D3D12_HEAP_TYPE_READBACK heap, you must set InitialResourceState to D3D12_RESOURCE_STATE_COPY_DEST.

*pOptimizedClearValue* &nbsp;&nbsp;\_In\_opt\_  
Type: D3D12_CLEAR_VALUE*  
  
Specifies a D3D12_CLEAR_VALUE structure that describes the default value for a clear color.

pOptimizedClearValue specifies a value for which clear operations are most optimal. When the created resource is a texture with either the D3D12_RESOURCE_FLAG_ALLOW_RENDER_TARGET or D3D12_RESOURCE_FLAG_ALLOW_DEPTH_STENCIL flags, you should choose the value with which the clear operation will most commonly be called. You can call the clear operation with other values, but those operations won't be as efficient as when the value matches the one passed in to resource creation.

When you use D3D12_RESOURCE_DIMENSION_BUFFER, you must set pOptimizedClearValue to nullptr.

*pProtectedSession* &nbsp;&nbsp;\_In\_opt\_  
Type: ID3D12ProtectedResourceSession*  
  
An optional pointer to an object that represents a session for content protection. Not supported on Xbox, and must be NULL.

*riidResource* &nbsp;&nbsp;\_In\_  
Type: REFIID  
  
A reference to the globally unique identifier (GUID) of the resource interface to return in ppvResource.

While riidResource is most commonly the GUID of ID3D12Resource, it may be the GUID of any interface. If the resource object doesn't support the interface for this GUID, then creation fails with E_NOINTERFACE.

*ppvResource* &nbsp;&nbsp;\_COM\_Outptr\_  
Type: void**  
  
An optional pointer to a memory block that receives the requested interface pointer to the created resource object.

ppvResource can be nullptr, to enable capability testing. When ppvResource is nullptr, no object is created, and S_FALSE is returned when pDesc is valid.  
  
### Return value  
Type: HRESULT
  
If the function succeeds, it returns S_OK. Otherwise, it returns an HRESULT error code.

|Return value|Description|
| --- | --- |
|E_OUTOFMEMORY|There is insufficient memory to create the resource.|

See Direct3D 12 return codes for other possible return values.

## Remarks  
  
This method creates both a resource and a heap, such that the heap is big enough to contain the entire resource, and the resource is mapped to the heap. The created heap is known as an implicit heap, because the heap object can't be obtained by the application. Before releasing the final reference on the resource, your application must ensure that the GPU will no longer read nor write to this resource.

The implicit heap is made resident for GPU access before the method returns control to your application. Also see Residency.

The resource GPU VA mapping can't be changed. 

This method may be called by multiple threads concurrently.

## Requirements  
  
**Header:** d3d12_xs.h  
  
**Library:** d3d12_xs.lib  
**Supported Platforms**: Xbox Series consoles  
  
## See also  
[Sampler Feedback Direct3D 12 API overview](https://learn.microsoft.com/gaming/gdk/_content/gc/graphics/newfeatures/sfs/sf-api-design)

[ID3D12Device8](./id3d12device8_serializestateobjectx.md)

  
  


