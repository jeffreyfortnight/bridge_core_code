---
author: sdgmiller
title: "CreateCommittedResource3 (Xbox Series consoles)"
description: "Creates a committed resource with an initial layout rather than an initial state."
kindex: ID3D12Device10::CreateCommittedResource3
ms.author: xgdev
ms.topic: reference
edited: 00/00/0000
ms.ghast.git.hash: 9c22aebb05e071adc7efd0a3a715b0f9ef04588f
ms.ghast.git.reporelativepath: sdk-api-src/content/d3d12/nf-d3d12-id3d12device10-createcommittedresource3.md
ms.ghast.git.repourl: https://github.com/MicrosoftDocs/sdk-api.git
ms.ghast.translator.version: 1
permissioned-type: secret
---

# ID3D12Device10::CreateCommittedResource3 (Xbox Series consoles)  


Creates a committed resource with an initial layout rather than an initial state.

Requires the DirectX 12 Agility SDK 1.7 or later.


## Syntax

```cpp
HRESULT CreateCommittedResource3(
    const D3D12_HEAP_PROPERTIES  pHeapProperties,
    D3D12_HEAP_FLAGS HeapFlags,
    const D3D12_RESOURCE_DESC1  pDesc,
    D3D12_BARRIER_LAYOUT InitialLayout,
    const D3D12_CLEAR_VALUE  pOptimizedClearValue,
    ID3D12ProtectedResourceSession  pProtectedSession,
    UINT32 NumCastableFormats,
    DXGI_FORMAT  pCastableFormats,
    const IID & riidResource,
    void  ppvResource
)
```

### Parameters
*pHeapProperties*  
Type: const D3D12_HEAP_PROPERTIES *

A pointer to a **D3D12_HEAP_PROPERTIES** structure that provides properties for the resource's heap.


*HeapFlags*  
Type: D3D12_HEAP_FLAGS

Heap options, as a bitwise-OR'd combination of **D3D12_HEAP_FLAGS** enumeration constants.


*pDesc*  
Type: const D3D12_RESOURCE_DESC1 *

A pointer to a **D3D12_RESOURCE_DESC1** structure that describes the resource, including a mip region.


*InitialLayout*  
Type: D3D12_BARRIER_LAYOUT

The initial layout of the texture resource; **D3D12_BARRIER_LAYOUT::D3D12_BARRIER_LAYOUT_UNDEFINED** for buffers.


*pOptimizedClearValue*  
Type: const D3D12_CLEAR_VALUE *

Specifies a **D3D12_CLEAR_VALUE** structure that describes the default value for a clear color.

*pOptimizedClearValue* specifies a value for which clear operations are most optimal. When the created resource is a texture with either the [D3D12_RESOURCE_FLAG_ALLOW_RENDER_TARGET](../gc\reference\graphics\d3d12_x\enums/d3d12_resource_flags.md) or **D3D12_RESOURCE_FLAG_ALLOW_DEPTH_STENCIL** flags, you should choose the value with which the clear operation will most commonly be called. You can call the clear operation with other values, but those operations won't be as efficient as when the value matches the one passed in to resource creation.

When you use [D3D12_RESOURCE_DIMENSION_BUFFER](../gc\reference\graphics\d3d12_x\enums/d3d12_resource_dimension.md), you must set *pOptimizedClearValue* to `nullptr`.


*pProtectedSession*  
Type: ID3D12ProtectedResourceSession *

An optional pointer to an object that represents a session for content protection. If provided, this session indicates that the resource should be protected. You can obtain an **ID3D12ProtectedResourceSession** by calling [ID3D12Device4::CreateProtectedResourceSession](../../id3d12device4/methods/id3d12device4_createprotectedresourcesession_public.md).


*NumCastableFormats*  
Type: UINT32

The number of elements in *pCastableFormats*.


*pCastableFormats*  
Type: DXGI_FORMAT *

A contiguous array of [DXGI_FORMAT](https://learn.microsoft.com/windows/win32/api/dxgiformat/ne-dxgiformat-dxgi_format) structures that this resource can be cast to.


*riidResource*  
Type: const IID &

A reference to the globally unique identifier (**GUID**) of the resource interface to return in *ppvResource*.

While *riidResource* is most commonly the **GUID** of [ID3D12Resource](../gc\reference\graphics\d3d12_xs\interfaces\ID3D12Resource/id3d12resource_xs.md), it may be the **GUID** of any interface. If the resource object doesn't support the interface for this **GUID**, then creation fails with **E_NOINTERFACE**.


*ppvResource*  
Type: void **

An optional pointer to a memory block that receives the requested interface pointer to the created resource object.

*ppvResource* can be `nullptr`, to enable capability testing. When *ppvResource* is `nullptr`, no object is created, and **S_FALSE** is returned when *pDesc* is valid.


### Return value
Type: HRESULT

If the function succeeds, it returns **S_OK**. Otherwise, it returns an [**HRESULT**](https://learn.microsoft.com/windows/desktop/com/structure-of-com-error-codes) [error code](https://learn.microsoft.com/windows/win32/com/com-error-codes-10).

|Return value|Description|
|-|-|
|E_OUTOFMEMORY|There is insufficient memory to create the resource.|

See [Direct3D 12 return codes](https://learn.microsoft.com/windows/win32/direct3d12/d3d12-graphics-reference-returnvalues) for other possible return values.


## Remarks

## Requirements

**Header:** d3d12_xs.h  
**Library:** d3d12_xs.lib  
**Supported Platforms**: Xbox Series consoles

## See Also

[ID3D12Device10](../gc\reference\graphics\d3d12\interfaces\id3d12device10/id3d12device10_public.md)

