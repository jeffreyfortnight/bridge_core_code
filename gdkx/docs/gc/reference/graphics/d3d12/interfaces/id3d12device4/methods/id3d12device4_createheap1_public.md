---
author: sdgmiller
title: "CreateHeap1 (Xbox Series consoles)"
description: "Creates a heap (optionally for a protected session) that can be used with placed resources and reserved resources."
kindex: ID3D12Device4::CreateHeap1
ms.author: xgdev
ms.topic: reference
edited: 00/00/0000
ms.ghast.git.hash: eadd4680981fef20e4633b50a262e18e0ac0f037
ms.ghast.git.reporelativepath: sdk-api-src/content/d3d12/nf-d3d12-id3d12device4-createheap1.md
ms.ghast.git.repourl: https://github.com/MicrosoftDocs/sdk-api.git
ms.ghast.translator.version: 1
permissioned-type: secret
---

# ID3D12Device4::CreateHeap1 (Xbox Series consoles)  


Creates a heap (optionally for a protected session) that can be used with placed resources and reserved resources. Also see [ID3D12Device::CreateHeap](../../id3d12device/methods/id3d12device_createheap_public.md).


## Syntax

```cpp
HRESULT CreateHeap1(
    const D3D12_HEAP_DESC  pDesc,
    ID3D12ProtectedResourceSession  pProtectedSession,
    const IID & riid,
    void  ppvHeap
)
```

### Parameters
*pDesc [in]*  
Type: const D3D12_HEAP_DESC *

A pointer to a constant **D3D12_HEAP_DESC** structure that describes the heap.


*pProtectedSession [in, optional]*  
Type: ID3D12ProtectedResourceSession *

An optional pointer to an object that represents a session for content protection. If provided, this session indicates that the heap should be protected. You can obtain an **ID3D12ProtectedResourceSession** by calling [ID3D12Device4::CreateProtectedResourceSession](./id3d12device4_createprotectedresourcesession_public.md).

A heap with a protected session can't be created with the [D3D12_HEAP_FLAG_SHARED_CROSS_ADAPTER](../gc\reference\graphics\d3d12_x\enums/d3d12_heap_flags.md) flag.


*riid [in]*  
Type: const IID &

A reference to the globally unique identifier (**GUID**) of the heap interface to return in *ppvHeap*.

While *riidResource* is most commonly the **GUID** of [ID3D12Heap](../../id3d12heap/id3d12heap_public.md), it may be the **GUID** of any interface. If the resource object doesn't support the interface for this **GUID**, then creation fails with **E_NOINTERFACE**.


*ppvHeap [out, optional]*  
Type: void **

An optional pointer to a memory block that receives the requested interface pointer to the created heap object.

*ppvHeap* can be `nullptr`, to enable capability testing. When *ppvHeap* is `nullptr`, no object is created, and **S_FALSE** is returned when *pDesc* is valid.


### Return value
Type: HRESULT

If the function succeeds, it returns **S_OK**. Otherwise, it returns an [**HRESULT**](https://learn.microsoft.com/windows/desktop/com/structure-of-com-error-codes) [error code](https://learn.microsoft.com/windows/win32/com/com-error-codes-10).

|Return value|Description|
|-|-|
|E_OUTOFMEMORY|There is insufficient memory to create the heap.|

See [Direct3D 12 return codes](https://learn.microsoft.com/windows/win32/direct3d12/d3d12-graphics-reference-returnvalues) for other possible return values.


## Remarks

**CreateHeap1** creates a heap that can be used with placed resources and reserved resources.

Before releasing the final reference on the heap, your application must ensure that the GPU will no longer read or write to this heap.

A placed resource object holds a reference on the heap it is created on; but a reserved resource doesn't hold a reference for each mapping made to a heap.

## Requirements

**Header:** d3d12_xs.h  
**Library:** d3d12_xs.lib  
**Supported Platforms**: Xbox Series consoles

## See Also


