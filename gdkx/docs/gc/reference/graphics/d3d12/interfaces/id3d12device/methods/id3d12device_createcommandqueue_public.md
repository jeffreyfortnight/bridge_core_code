---
author: sdgmiller
title: "CreateCommandQueue"
description: "Creates a command queue."
kindex: ID3D12Device::CreateCommandQueue
ms.author: xgdev
ms.topic: reference
edited: 00/00/0000
ms.ghast.git.hash: b3e7079c2e369dad1178fc857bc9b34a07c754a0
ms.ghast.git.reporelativepath: sdk-api-src/content/d3d12/nf-d3d12-id3d12device-createcommandqueue.md
ms.ghast.git.repourl: https://github.com/MicrosoftDocs/sdk-api.git
ms.ghast.translator.version: 1
permissioned-type: secret
---

# ID3D12Device::CreateCommandQueue


Creates a command queue.

Also see [ID3D12Device9::CreateCommandQueue1](../../id3d12device9/methods/id3d12device9_createcommandqueue1_public.md).


## Syntax

```cpp
HRESULT CreateCommandQueue(
    const D3D12_COMMAND_QUEUE_DESC  pDesc,
    const IID & riid,
    void  ppCommandQueue
)
```

### Parameters
*pDesc*  
Type: const D3D12_COMMAND_QUEUE_DESC *

Specifies a **D3D12_COMMAND_QUEUE_DESC** that describes the command queue.


*riid*  
Type: const IID &

The globally unique identifier (GUID) for the command queue interface. See **Remarks**. An input parameter.


*ppCommandQueue*  
Type: void **

A pointer to a memory block that receives a pointer to the [ID3D12CommandQueue](../gc\reference\graphics\d3d12_xs\interfaces\ID3D12CommandQueue/id3d12commandqueue_xs.md) interface for the command queue.


### Return value
Type: HRESULT

This method returns <b>E_OUTOFMEMORY</b> if there is insufficient memory to create the command queue. See [Direct3D 12 return codes](https://learn.microsoft.com/windows/win32/direct3d12/d3d12-graphics-reference-returnvalues) for other possible return values.


## Remarks

The <b>REFIID</b>, or <b>GUID</b>, of the interface to the command queue can be obtained by using the __uuidof() macro. For example, __uuidof(ID3D12CommandQueue) will get the <b>GUID</b> of the interface to a command queue.

## Examples

The [D3D12HelloTriangle](https://learn.microsoft.com/windows/win32/direct3d12/working-samples) sample uses <b>ID3D12Device::CreateCommandQueue</b> as follows:

```cpp
D3D12_COMMAND_QUEUE_DESC queueDesc{};
queueDesc.Flags = D3D12_COMMAND_QUEUE_FLAG_NONE;
queueDesc.Type = D3D12_COMMAND_LIST_TYPE_DIRECT;

ThrowIfFailed(m_device->CreateCommandQueue(&queueDesc, IID_PPV_ARGS(&m_commandQueue)));
```

Refer to the [Example code in the D3D12 reference](https://learn.microsoft.com/windows/win32/direct3d12/notes-on-example-code).

## Requirements

**Header:** d3d12_xs.h or d3d12_x.h  
**Library:** d3d12_xs.lib or d3d12_x.lib  
**Supported Platforms**: Xbox Series consoles and Xbox One family

## See Also

* [ID3D12Device](../gc\reference\graphics\d3d12_x\interfaces\id3d12device/id3d12device.md)
* [ID3D12Device9::CreateCommandQueue1](../../id3d12device9/methods/id3d12device9_createcommandqueue1_public.md)

