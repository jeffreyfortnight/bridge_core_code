---
author: sdgmiller
title: "CreateCommandAllocator"
description: "Creates a command allocator object."
kindex: ID3D12Device::CreateCommandAllocator
ms.author: xgdev
ms.topic: reference
edited: 00/00/0000
ms.ghast.git.hash: '0797841e74f7d55cba99a08948b601604799ef07'
ms.ghast.git.reporelativepath: sdk-api-src/content/d3d12/nf-d3d12-id3d12device-createcommandallocator.md
ms.ghast.git.repourl: https://github.com/MicrosoftDocs/sdk-api.git
ms.ghast.translator.version: 1
permissioned-type: secret
---

# ID3D12Device::CreateCommandAllocator


Creates a command allocator object.


## Syntax

```cpp
HRESULT CreateCommandAllocator(
    D3D12_COMMAND_LIST_TYPE type,
    const IID & riid,
    void  ppCommandAllocator
)
```

### Parameters
*type [in]*  
Type: D3D12_COMMAND_LIST_TYPE

A [D3D12_COMMAND_LIST_TYPE](../gc\reference\graphics\d3d12_x\enums/d3d12_command_list_type.md)-typed value that specifies the type of command allocator to create.
The type of command allocator can be the type that records either direct command lists or bundles.


*riid*  
Type: const IID &

The globally unique identifier (<b>GUID</b>) for the command allocator interface ([ID3D12CommandAllocator](../gc\reference\graphics\d3d12_x\interfaces\ID3D12CommandAllocator/id3d12commandallocator.md)).
The <b>REFIID</b>, or <b>GUID</b>, of the interface to the command allocator can be obtained by using the __uuidof() macro.
For example, __uuidof(ID3D12CommandAllocator) will get the <b>GUID</b> of the interface to a command allocator.


*ppCommandAllocator [out]*  
Type: void **

A pointer to a memory block that receives a pointer to the [ID3D12CommandAllocator](../gc\reference\graphics\d3d12_x\interfaces\ID3D12CommandAllocator/id3d12commandallocator.md) interface for the command allocator.


### Return value
Type: HRESULT

This method returns <b>E_OUTOFMEMORY</b> if there is insufficient memory to create the command allocator.
See [Direct3D 12 Return Codes](https://learn.microsoft.com/windows/desktop/direct3d12/d3d12-graphics-reference-returnvalues) for other possible return values.


## Remarks

The device creates command lists from the command allocator.



#### Examples

The [D3D12Bundles](https://learn.microsoft.com/windows/desktop/direct3d12/working-samples) sample uses <b>ID3D12Device::CreateCommandAllocator</b> as follows:



```cpp
ThrowIfFailed(pDevice->CreateCommandAllocator(D3D12_COMMAND_LIST_TYPE_DIRECT, IID_PPV_ARGS(&m_commandAllocator)));
ThrowIfFailed(pDevice->CreateCommandAllocator(D3D12_COMMAND_LIST_TYPE_BUNDLE, IID_PPV_ARGS(&m_bundleAllocator)));

```


Refer to the [Example Code in the D3D12 Reference](https://learn.microsoft.com/windows/desktop/direct3d12/notes-on-example-code).

<div class="code"></div>

## Requirements

**Header:** d3d12_xs.h or d3d12_x.h  
**Library:** d3d12_xs.lib or d3d12_x.lib  
**Supported Platforms**: Xbox Series consoles and Xbox One family

## See Also

[ID3D12Device](../gc\reference\graphics\d3d12_x\interfaces\id3d12device/id3d12device.md)

