---
author: sdgmiller
title: "SetEventOnCompletion"
description: "Specifies an event that should be fired when the fence reaches a certain value. (ID3D12Fence.SetEventOnCompletion)"
kindex: ID3D12Fence::SetEventOnCompletion
ms.author: xgdev
ms.topic: reference
edited: 00/00/0000
ms.ghast.git.hash: 12ea658d1d81468de8b2c521ed1e667942767c51
ms.ghast.git.reporelativepath: sdk-api-src/content/d3d12/nf-d3d12-id3d12fence-seteventoncompletion.md
ms.ghast.git.repourl: https://github.com/MicrosoftDocs/sdk-api.git
ms.ghast.translator.version: 1
permissioned-type: secret
---

# ID3D12Fence::SetEventOnCompletion


Specifies an event that's raised when the fence reaches a certain value.


## Syntax

```cpp
HRESULT SetEventOnCompletion(
    UINT64 Value,
    HANDLE hEvent
)
```

### Parameters
*Value*  
Type: UINT64

The fence value when the event is to be signaled.


*hEvent*  
Type: HANDLE

A handle to the event object.


### Return value
Type: HRESULT

This method returns <b>E_OUTOFMEMORY</b> if the kernel components don't have sufficient memory to store the event in a list. See [Direct3D 12 return codes](https://learn.microsoft.com/windows/win32/direct3d12/d3d12-graphics-reference-returnvalues) for other possible return values.


## Remarks

To specify multiple fences before an event is triggered, refer to [SetEventOnMultipleFenceCompletion](../../id3d12device1/methods/id3d12device1_seteventonmultiplefencecompletion_public.md).

If *hEvent* is a null handle, then this API will not return until the specified fence value(s) have been reached.

This method can be safely called from multiple threads at one time.

## Examples

The [D3D12Multithreading](https://learn.microsoft.com/windows/win32/direct3d12/working-samples) sample uses <b>ID3D12Fence::SetEventOnCompletion</b> as follows:

```cpp
// Wait for the command list to execute; we are reusing the same command
// list in our main loop but for now, we just want to wait for setup to
// complete before continuing.

// Signal and increment the fence value.
const UINT64 fenceToWaitFor = m_fenceValue;
ThrowIfFailed(m_commandQueue->Signal(m_fence.Get(), fenceToWaitFor));
m_fenceValue++;

// Wait until the fence is completed.
ThrowIfFailed(m_fence->SetEventOnCompletion(fenceToWaitFor, m_fenceEvent));
WaitForSingleObject(m_fenceEvent, INFINITE);
```

Refer to the [Example code in the Direct3D 12 reference](https://learn.microsoft.com/windows/win32/direct3d12/notes-on-example-code).

## Requirements

**Header:** d3d12_xs.h or d3d12_x.h  
**Library:** d3d12_xs.lib or d3d12_x.lib  
**Supported Platforms**: Xbox Series consoles and Xbox One family

## See Also

[ID3D12Fence](../gc\reference\graphics\d3d12\interfaces\id3d12fence/id3d12fence_public.md)

[Multi-engine synchronization](https://learn.microsoft.com/windows/win32/direct3d12/user-mode-heap-synchronization)

