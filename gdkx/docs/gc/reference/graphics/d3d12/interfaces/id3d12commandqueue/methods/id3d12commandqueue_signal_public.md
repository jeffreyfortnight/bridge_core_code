---
author: sdgmiller
title: "ID3D12CommandQueue::Signal"
description: "Updates a fence to a specified value."
kindex: ID3D12CommandQueue::Signal
ms.author: xgdev
ms.topic: reference
edited: 00/00/0000
ms.ghast.git.hash: 853cad16578c3a1fcfd7118e9bc2afe836df1a36
ms.ghast.git.reporelativepath: sdk-api-src/content/d3d12/nf-d3d12-id3d12commandqueue-signal.md
ms.ghast.git.repourl: https://github.com/MicrosoftDocs/sdk-api.git
ms.ghast.translator.version: 1
permissioned-type: secret
---

# ID3D12CommandQueue::Signal


Updates a fence to a specified value.


## Syntax

```cpp
HRESULT Signal(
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

The value to set the fence to.


### Return value
Type: HRESULT

This method returns one of the [Direct3D 12 Return Codes](https://learn.microsoft.com/windows/win32/direct3d12/d3d12-graphics-reference-returnvalues).


## Remarks

Use this method to set a fence value from the GPU side. Use [ID3D12Fence::Signal](../../id3d12fence/methods/id3d12fence_signal_public.md) to set a fence from the CPU side.


#### Examples

Adds a signal to the command queue, then waits for the compute shader to complete the simulation, finally signal and increment the fence value.


```cpp
// Wait for the compute shader to complete the simulation.
UINT64 threadFenceValue = InterlockedIncrement(&m_threadFenceValues[threadIndex]);
ThrowIfFailed(pCommandQueue->Signal(pFence, threadFenceValue));
ThrowIfFailed(pFence->SetEventOnCompletion(threadFenceValue, m_threadFenceEvents[threadIndex]));
WaitForSingleObject(m_threadFenceEvents[threadIndex], INFINITE);

```

```cpp
// Add a signal command to the queue.
ThrowIfFailed(m_commandQueue->Signal(m_renderContextFence.Get(), m_renderContextFenceValue));

```

```cpp
// Signal and increment the fence value.
ThrowIfFailed(m_commandQueue->Signal(m_renderContextFence.Get(), m_renderContextFenceValue));
m_renderContextFenceValue++;

```


Refer to the [Example Code in the D3D12 Reference](https://learn.microsoft.com/windows/win32/direct3d12/notes-on-example-code).

<div class="code"></div>

## Requirements

**Header:** d3d12_xs.h or d3d12_x.h  
**Library:** d3d12_xs.lib or d3d12_x.lib  
**Supported Platforms**: Xbox Series consoles and Xbox One family

## See Also

[ID3D12CommandQueue](../gc\reference\graphics\d3d12_xs\interfaces\ID3D12CommandQueue/id3d12commandqueue_xs.md)



[Multi-engine synchronization](https://learn.microsoft.com/windows/win32/direct3d12/user-mode-heap-synchronization)

