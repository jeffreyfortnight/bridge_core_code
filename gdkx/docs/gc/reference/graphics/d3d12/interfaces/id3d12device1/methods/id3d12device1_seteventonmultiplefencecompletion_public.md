---
author: sdgmiller
title: "SetEventOnMultipleFenceCompletion"
description: "Specifies an event that should be fired when one or more of a collection of fences reach specific values."
kindex: ID3D12Device1::SetEventOnMultipleFenceCompletion
ms.author: xgdev
ms.topic: reference
edited: 00/00/0000
ms.ghast.git.hash: '0797841e74f7d55cba99a08948b601604799ef07'
ms.ghast.git.reporelativepath: sdk-api-src/content/d3d12/nf-d3d12-id3d12device1-seteventonmultiplefencecompletion.md
ms.ghast.git.repourl: https://github.com/MicrosoftDocs/sdk-api.git
ms.ghast.translator.version: 1
permissioned-type: secret
---

# ID3D12Device1::SetEventOnMultipleFenceCompletion


Specifies an event that should be fired when one or more of a collection of fences reach specific values.


## Syntax

```cpp
HRESULT SetEventOnMultipleFenceCompletion(
    ID3D12Fence const  ppFences,
    const UINT64  pFenceValues,
    UINT NumFences,
    D3D12_MULTIPLE_FENCE_WAIT_FLAGS Flags,
    HANDLE hEvent
)
```

### Parameters
*ppFences [in]*  
Type: ID3D12Fence *const *

An array of length <i>NumFences</i> that specifies the [ID3D12Fence](../../id3d12fence/id3d12fence_public.md) objects.


*pFenceValues [in]*  
Type: const UINT64 *

An array of length <i>NumFences</i> that specifies the fence values required for the event is to be signaled.


*NumFences*  
Type: UINT

Specifies the number of fences to be included.


*Flags*  
Type: D3D12_MULTIPLE_FENCE_WAIT_FLAGS

Specifies one  of the [D3D12_MULTIPLE_FENCE_WAIT_FLAGS](../../../enums/d3d12_multiple_fence_wait_flags_public.md) that determines how to proceed.


*hEvent*  
Type: HANDLE

A handle to the event object.


### Return value
Type: HRESULT

This method returns an HRESULT success or error code.


## Remarks

To specify a single fence refer to the [SetEventOnCompletion](../../id3d12fence/methods/id3d12fence_seteventoncompletion_public.md) method.

If *hEvent* is a null handle, then this API will not return until the specified fence value(s) have been reached.

## Requirements

**Header:** d3d12_xs.h or d3d12_x.h  
**Library:** d3d12_xs.lib or d3d12_x.lib  
**Supported Platforms**: Xbox Series consoles and Xbox One family

## See Also

[ID3D12Device1](../gc\reference\graphics\d3d12_x\interfaces\id3d12device/id3d12device.md)


