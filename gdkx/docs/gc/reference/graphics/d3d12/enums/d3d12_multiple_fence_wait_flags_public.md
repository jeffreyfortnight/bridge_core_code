---
author: sdgmiller
title: "D3D12_MULTIPLE_FENCE_WAIT_FLAGS"
description: "Specifies multiple wait flags for multiple fences."
kindex: D3D12_MULTIPLE_FENCE_WAIT_FLAGS
ms.author: xgdev
ms.topic: reference
edited: 00/00/0000
ms.ghast.git.hash: d3f9c3c32d73331b5f1479977942140bf8f5dafc
ms.ghast.git.reporelativepath: sdk-api-src/content/d3d12/ne-d3d12-d3d12_multiple_fence_wait_flags.md
ms.ghast.git.repourl: https://github.com/MicrosoftDocs/sdk-api.git
ms.ghast.translator.version: 1
permissioned-type: secret
---

# D3D12_MULTIPLE_FENCE_WAIT_FLAGS


Specifies multiple wait flags for multiple fences.



## Syntax

```cpp
typedef enum D3D12_MULTIPLE_FENCE_WAIT_FLAGS
{
    D3D12_MULTIPLE_FENCE_WAIT_FLAG_NONE = 0,
    D3D12_MULTIPLE_FENCE_WAIT_FLAG_ANY = 1,
    D3D12_MULTIPLE_FENCE_WAIT_FLAG_ALL = 0
} D3D12_MULTIPLE_FENCE_WAIT_FLAGS
```

## Constants

| Constant | Description |
| --- | --- |
| D3D12_MULTIPLE_FENCE_WAIT_FLAG_NONE | No flags are being passed. This means to use the default behavior, which is to wait for all fences before signaling the event.  |
| D3D12_MULTIPLE_FENCE_WAIT_FLAG_ANY | Modifies behavior to indicate that the event should be signaled after any one of the fence values has been reached by its corresponding fence.  |
| D3D12_MULTIPLE_FENCE_WAIT_FLAG_ALL | An alias for **D3D12_MULTIPLE_FENCE_WAIT_FLAG_NONE**, meaning to use the default behavior and wait for all fences.  |

## Remarks

This enum is used by the [SetEventOnMultipleFenceCompletion](../interfaces/id3d12device1/methods/id3d12device1_seteventonmultiplefencecompletion_public.md) method.

## Requirements

**Header:** d3d12_xs.h or d3d12_x.h  
**Library:** d3d12_xs.lib or d3d12_x.lib  
**Supported Platforms**: Xbox Series consoles and Xbox One family

## See Also

[Core Enumerations](https://learn.microsoft.com/windows/desktop/direct3d12/direct3d-12-enumerations)



[Root Signature Version 1.1](https://learn.microsoft.com/windows/desktop/direct3d12/root-signature-version-1-1)
