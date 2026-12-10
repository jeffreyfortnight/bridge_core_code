---
author: sdgmiller
title: "CreateCommandList1 (Xbox Series consoles)"
description: "Creates a command list in the closed state."
kindex: ID3D12Device4::CreateCommandList1
ms.author: xgdev
ms.topic: reference
edited: 00/00/0000
ms.ghast.git.hash: 8f2547f96c61b4c1950a8bcfe2bc98739dc6f3b3
ms.ghast.git.reporelativepath: sdk-api-src/content/d3d12/nf-d3d12-id3d12device4-createcommandlist1.md
ms.ghast.git.repourl: https://github.com/MicrosoftDocs/sdk-api.git
ms.ghast.translator.version: 1
permissioned-type: secret
---

# ID3D12Device4::CreateCommandList1 (Xbox Series consoles)  


Creates a command list in the closed state. Also see [ID3D12Device::CreateCommandList](../../id3d12device/methods/id3d12device_createcommandlist_public.md).


## Syntax

```cpp
HRESULT CreateCommandList1(
    UINT nodeMask,
    D3D12_COMMAND_LIST_TYPE type,
    D3D12_COMMAND_LIST_FLAGS flags,
    const IID & riid,
    void  ppCommandList
)
```

### Parameters
*nodeMask [in]*  
Type: UINT

For single-GPU operation, set this to zero. If there are multiple GPU nodes, then set a bit to identify the node (the device's physical adapter) for which to create the command list. Each bit in the mask corresponds to a single node. Only one bit must be set. Also see [Multi-adapter systems](https://learn.microsoft.com/windows/win32/direct3d12/multi-engine).


*type [in]*  
Type: D3D12_COMMAND_LIST_TYPE

Specifies the type of command list to create.


*flags*  
Type: D3D12_COMMAND_LIST_FLAGS

Specifies creation flags.


*riid [in]*  
Type: const IID &

A reference to the globally unique identifier (**GUID**) of the command list interface to return in *ppCommandList*.


*ppCommandList [out]*  
Type: void **

A pointer to a memory block that receives a pointer to the [ID3D12CommandList](../../id3d12commandlist/id3d12commandlist_public.md) or [ID3D12GraphicsCommandList](../gc\reference\graphics\d3d12_xs\interfaces\ID3D12GraphicsCommandList/id3d12graphicscommandlist_xs.md) interface for the command list.


### Return value
Type: HRESULT

If the function succeeds, it returns **S_OK**. Otherwise, it returns an [**HRESULT**](https://learn.microsoft.com/windows/desktop/com/structure-of-com-error-codes) [error code](https://learn.microsoft.com/windows/win32/com/com-error-codes-10).

|Return value|Description|
|-|-|
|E_OUTOFMEMORY|There is insufficient memory to create the command list.|

See [Direct3D 12 return codes](https://learn.microsoft.com/windows/win32/direct3d12/d3d12-graphics-reference-returnvalues) for other possible return values.


## Remarks

## Requirements

**Header:** d3d12_xs.h  
**Library:** d3d12_xs.lib  
**Supported Platforms**: Xbox Series consoles

## See Also

[ID3D12Device::CreateCommandList](../../id3d12device/methods/id3d12device_createcommandlist_public.md)

