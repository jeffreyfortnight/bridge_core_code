---
author: sdgmiller
title: "OpenSharedHandle"
description: "Opens a handle for shared resources, shared heaps, and shared fences, by using HANDLE and REFIID."
kindex: ID3D12Device::OpenSharedHandle
ms.author: xgdev
ms.topic: reference
edited: 00/00/0000
ms.ghast.git.hash: 853cad16578c3a1fcfd7118e9bc2afe836df1a36
ms.ghast.git.reporelativepath: sdk-api-src/content/d3d12/nf-d3d12-id3d12device-opensharedhandle.md
ms.ghast.git.repourl: https://github.com/MicrosoftDocs/sdk-api.git
ms.ghast.translator.version: 1
permissioned-type: secret
---

# ID3D12Device::OpenSharedHandle


Opens a handle for shared resources, shared heaps, and shared fences, by using HANDLE and REFIID.


## Syntax

```cpp
HRESULT OpenSharedHandle(
    HANDLE NTHandle,
    const IID & riid,
    void  ppvObj
)
```

### Parameters
*NTHandle [in]*  
Type: HANDLE

The handle that was output by the call to
[ID3D12Device::CreateSharedHandle](./id3d12device_createsharedhandle_public.md).


*riid*  
Type: const IID &

The globally unique identifier (<b>GUID</b>) for one of the following interfaces:


<ul>
<li>
[ID3D12Heap](../../id3d12heap/id3d12heap_public.md)
</li>
<li>
[ID3D12Resource](../gc\reference\graphics\d3d12_xs\interfaces\ID3D12Resource/id3d12resource_xs.md)
</li>
<li>
[ID3D12Fence](../../id3d12fence/id3d12fence_public.md)
</li>
</ul>
The <b>REFIID</b>, or <b>GUID</b>, of the interface can be obtained by using the __uuidof() macro.
For example, __uuidof(ID3D12Heap) will get the <b>GUID</b> of the interface to a resource.


*ppvObj [out, optional]*  
Type: void **

A pointer to a memory block that receives a pointer to one of the following interfaces:


<ul>
<li>
[ID3D12Heap](../../id3d12heap/id3d12heap_public.md)
</li>
<li>
[ID3D12Resource](../gc\reference\graphics\d3d12_xs\interfaces\ID3D12Resource/id3d12resource_xs.md)
</li>
<li>
[ID3D12Fence](../../id3d12fence/id3d12fence_public.md)
</li>
</ul>


### Return value
Type: HRESULT

This method returns one of the [Direct3D 12 Return Codes](https://learn.microsoft.com/windows/win32/direct3d12/d3d12-graphics-reference-returnvalues).


## Requirements

**Header:** d3d12_xs.h or d3d12_x.h  
**Library:** d3d12_xs.lib or d3d12_x.lib  
**Supported Platforms**: Xbox Series consoles and Xbox One family

## See Also

[ID3D12Device](../gc\reference\graphics\d3d12_x\interfaces\id3d12device/id3d12device.md)



[Multi-adapter systems](https://learn.microsoft.com/windows/win32/direct3d12/multi-engine)


