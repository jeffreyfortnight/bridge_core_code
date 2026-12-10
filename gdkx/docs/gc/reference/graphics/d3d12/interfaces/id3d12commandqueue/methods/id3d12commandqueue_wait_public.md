---
author: sdgmiller
title: "Wait"
description: "Queues a GPU-side wait, and returns immediately. A GPU-side wait is where the GPU waits until the specified fence reaches or exceeds the specified value."
kindex: ID3D12CommandQueue::Wait
ms.author: xgdev
ms.topic: reference
edited: 00/00/0000
ms.ghast.git.hash: 76216716ea0b4912c8905eaa4aa1b0c91c33d0a9
ms.ghast.git.reporelativepath: sdk-api-src/content/d3d12/nf-d3d12-id3d12commandqueue-wait.md
ms.ghast.git.repourl: https://github.com/MicrosoftDocs/sdk-api.git
ms.ghast.translator.version: 1
permissioned-type: secret
---

# ID3D12CommandQueue::Wait


Queues a GPU-side wait, and returns immediately. A GPU-side wait is where the GPU waits until the specified fence reaches or exceeds the specified value.


## Syntax

```cpp
HRESULT Wait(
    ID3D12Fence  pFence,
    UINT64 Value
)
```

### Parameters
*pFence*  
Type: ID3D12Fence *

A pointer to the [ID3D12Fence](../../id3d12fence/id3d12fence_public.md) object.


*Value*  
Type: UINT64

The value that the command queue is waiting for the fence to reach or exceed.  So when  [ID3D12Fence::GetCompletedValue](../../id3d12fence/methods/id3d12fence_getcompletedvalue_public.md) is greater than or equal to <i>Value</i>, the wait is terminated.


### Return value
Type: HRESULT

This method returns one of the [Direct3D 12 Return Codes](https://learn.microsoft.com/windows/win32/direct3d12/d3d12-graphics-reference-returnvalues).


## Remarks

Because a wait is being queued, the API returns immediately. It's the command queue that waits (during which time no work is executed) until the fence specified reaches the requested value.

If you want to perform a CPU-side wait (where the calling thread blocks until a fence reaches a particular value), then you should use the [**ID3D12Fence::SetEventOnCompletion**](../../id3d12fence/methods/id3d12fence_seteventoncompletion_public.md) API in conjunction with [**WaitForSingleObject**](https://learn.microsoft.com/windows/win32/api/synchapi/nf-synchapi-waitforsingleobject) (or a similar API).

## Requirements

**Header:** d3d12_xs.h or d3d12_x.h  
**Library:** d3d12_xs.lib or d3d12_x.lib  
**Supported Platforms**: Xbox Series consoles and Xbox One family

## See Also

[ID3D12CommandQueue](../gc\reference\graphics\d3d12_xs\interfaces\ID3D12CommandQueue/id3d12commandqueue_xs.md)



[Multi-engine synchronization](https://learn.microsoft.com/windows/win32/direct3d12/user-mode-heap-synchronization)

