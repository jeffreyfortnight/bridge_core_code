---
author: sdgmiller
title: "CreateFence"
description: "Creates a fence object. (ID3D12Device.CreateFence)"
kindex: ID3D12Device::CreateFence
ms.author: xgdev
ms.topic: reference
edited: 00/00/0000
ms.ghast.git.hash: 12ea658d1d81468de8b2c521ed1e667942767c51
ms.ghast.git.reporelativepath: sdk-api-src/content/d3d12/nf-d3d12-id3d12device-createfence.md
ms.ghast.git.repourl: https://github.com/MicrosoftDocs/sdk-api.git
ms.ghast.translator.version: 1
permissioned-type: secret
---

# ID3D12Device::CreateFence


Creates a fence object.


## Syntax

```cpp
HRESULT CreateFence(
    UINT64 InitialValue,
    D3D12_FENCE_FLAGS Flags,
    const IID & riid,
    void  ppFence
)
```

### Parameters
*InitialValue*  
Type: UINT64

The initial value for the fence.


*Flags*  
Type: D3D12_FENCE_FLAGS

A combination of [D3D12_FENCE_FLAGS](../../../enums/d3d12_fence_flags_public.md)-typed values that are combined by using a bitwise OR operation.
The resulting value specifies options for the fence.


*riid*  
Type: const IID &

The globally unique identifier (<b>GUID</b>) for the fence interface ([ID3D12Fence](../../id3d12fence/id3d12fence_public.md)).
The <b>REFIID</b>, or <b>GUID</b>, of the interface to the fence can be obtained by using the __uuidof() macro.
For example, __uuidof(ID3D12Fence) will get the <b>GUID</b> of the interface to a fence.


*ppFence [out]*  
Type: void **

A pointer to a memory block that receives a pointer to the [ID3D12Fence](../../id3d12fence/id3d12fence_public.md) interface that is used to access the fence.


### Return value
Type: HRESULT

Returns <b>S_OK</b> if successful; otherwise, returns one of the [Direct3D 12 Return Codes](https://learn.microsoft.com/windows/desktop/direct3d12/d3d12-graphics-reference-returnvalues).


## Requirements

**Header:** d3d12_xs.h or d3d12_x.h  
**Library:** d3d12_xs.lib or d3d12_x.lib  
**Supported Platforms**: Xbox Series consoles and Xbox One family

## See Also

[ID3D12Device](../gc\reference\graphics\d3d12_x\interfaces\id3d12device/id3d12device.md)

