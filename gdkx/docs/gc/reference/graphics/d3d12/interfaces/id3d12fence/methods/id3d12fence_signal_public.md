---
author: sdgmiller
title: "ID3D12Fence::Signal"
description: "Sets the fence to the specified value."
kindex: ID3D12Fence::Signal
ms.author: xgdev
ms.topic: reference
edited: 00/00/0000
ms.ghast.git.hash: 853cad16578c3a1fcfd7118e9bc2afe836df1a36
ms.ghast.git.reporelativepath: sdk-api-src/content/d3d12/nf-d3d12-id3d12fence-signal.md
ms.ghast.git.repourl: https://github.com/MicrosoftDocs/sdk-api.git
ms.ghast.translator.version: 1
permissioned-type: secret
---

# ID3D12Fence::Signal


Sets the fence to the specified value.


## Syntax

```cpp
HRESULT Signal(
    UINT64 Value
)
```

### Parameters
*Value*  
Type: UINT64

The value to set the fence to.


### Return value
Type: HRESULT

This method returns one of the [Direct3D 12 Return Codes](https://learn.microsoft.com/windows/win32/direct3d12/d3d12-graphics-reference-returnvalues).


## Remarks

Use this method to set a fence value from the CPU side. Use [ID3D12CommandQueue::Signal](../../id3d12commandqueue/methods/id3d12commandqueue_signal_public.md) to set a fence from the GPU side.

## Requirements

**Header:** d3d12_xs.h or d3d12_x.h  
**Library:** d3d12_xs.lib or d3d12_x.lib  
**Supported Platforms**: Xbox Series consoles and Xbox One family

## See Also

[ID3D12Fence](../gc\reference\graphics\d3d12\interfaces\id3d12fence/id3d12fence_public.md)



[Multi-engine synchronization](https://learn.microsoft.com/windows/win32/direct3d12/user-mode-heap-synchronization)

