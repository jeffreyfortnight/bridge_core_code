---
author: sdgmiller
title: "CreateCommandQueue1 (Xbox Series consoles)"
description: "Creates a command queue with a creator ID."
kindex: ID3D12Device9::CreateCommandQueue1
ms.author: xgdev
ms.topic: reference
edited: 00/00/0000
ms.ghast.git.hash: 8f2547f96c61b4c1950a8bcfe2bc98739dc6f3b3
ms.ghast.git.reporelativepath: sdk-api-src/content/d3d12/nf-d3d12-id3d12device9-createcommandqueue1.md
ms.ghast.git.repourl: https://github.com/MicrosoftDocs/sdk-api.git
ms.ghast.translator.version: 1
permissioned-type: secret
---

# ID3D12Device9::CreateCommandQueue1 (Xbox Series consoles)  


Creates a command queue with a creator ID.

Also see [ID3D12Device::CreateCommandQueue](../../id3d12device/methods/id3d12device_createcommandqueue_public.md).


## Syntax

```cpp
HRESULT CreateCommandQueue1(
    const D3D12_COMMAND_QUEUE_DESC  pDesc,
    const IID & CreatorID,
    const IID & riid,
    void  ppCommandQueue
)
```

### Parameters
*pDesc*  
Type: const D3D12_COMMAND_QUEUE_DESC *

Specifies a **D3D12_COMMAND_QUEUE_DESC** that describes the command queue.


*CreatorID*  
Type: const IID &

A creator ID. See **Remarks**.


*riid*  
Type: const IID &

The globally unique identifier (GUID) for the command queue interface.


*ppCommandQueue*  
Type: void **

A pointer to a memory block that receives a pointer to the [ID3D12CommandQueue](../gc\reference\graphics\d3d12_xs\interfaces\ID3D12CommandQueue/id3d12commandqueue_xs.md) interface for the command queue.


### Return value
Type: HRESULT

Returns **E_OUTOFMEMORY** if there's insufficient memory to create the command queue; otherwise **S_OK**. See [Direct3D 12 return codes](https://learn.microsoft.com/windows/win32/direct3d12/d3d12-graphics-reference-returnvalues) for other possible return values.


## Remarks

When multiple components in the same process are sharing a single Direct3D 12 device, often they will end up with separate workloads on independent command queues. In some hardware implementations, independent queues can run in parallel only with specific other command queues.

Direct3D 12 applies a first-come, first-serve grouping for queues, which might not work well for all application or component designs. To help inform Direct3D 12's grouping of queues, you can specify a *creator ID* (which is unique per component) that restricts the grouping to other queues with the same ID. When possible, a component should choose the same unique ID for all of its queues. Microsoft has reserved a few well-known creator IDs for use by Microsoft-developed implementations of APIs on top of Direct3D 12.

## Requirements

**Header:** d3d12_xs.h  
**Library:** d3d12_xs.lib  
**Supported Platforms**: Xbox Series consoles

## See Also

* [ID3D12Device::CreateCommandQueue](../../id3d12device/methods/id3d12device_createcommandqueue_public.md)

