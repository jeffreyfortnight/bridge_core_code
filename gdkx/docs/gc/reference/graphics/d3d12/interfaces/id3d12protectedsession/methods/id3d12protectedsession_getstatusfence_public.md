---
author: sdgmiller
title: "GetStatusFence"
description: "Retrieves the fence for the protected session. From the fence, you can retrieve the current uniqueness validity value (using ID3D12Fence::GetCompletedValue), and add monitors for changes to its value. This is a read-only fence."
kindex: ID3D12ProtectedSession::GetStatusFence
ms.author: xgdev
ms.topic: reference
edited: 00/00/0000
ms.ghast.git.hash: f44f0efc2871deb1c4c244f1bd5b5b782360f48b
ms.ghast.git.reporelativepath: sdk-api-src/content/d3d12/nf-d3d12-id3d12protectedsession-getstatusfence.md
ms.ghast.git.repourl: https://github.com/MicrosoftDocs/sdk-api.git
ms.ghast.translator.version: 1
permissioned-type: secret
---

# ID3D12ProtectedSession::GetStatusFence


Retrieves the fence for the protected session. From the fence, you can retrieve the current uniqueness validity value (using [ID3D12Fence::GetCompletedValue](../../id3d12fence/methods/id3d12fence_getcompletedvalue_public.md)), and add monitors for changes to its value. This is a read-only fence.


## Syntax

```cpp
HRESULT GetStatusFence(
    const IID & riid,
    void  ppFence
)
```

### Parameters
*riid*  
Type: const IID &

The GUID of the interface to a fence. Most commonly, [ID3D12Fence](../../id3d12fence/id3d12fence_public.md), although it may be any GUID for any interface. If the protected session object doesn't support the interface for this GUID, the function returns <b>E_NOINTERFACE</b>.


*ppFence [optional]*  
Type: void **

A pointer to a memory block that receives a pointer to the fence for the given protected session.


### Return value
Type: HRESULT

If this method succeeds, it returns <b>S_OK</b>. Otherwise, it returns an <b>HRESULT</b> error code.


## Requirements

**Header:** d3d12_xs.h or d3d12_x.h  
**Library:** d3d12_xs.lib or d3d12_x.lib  
**Supported Platforms**: Xbox Series consoles and Xbox One family

## See Also

[ID3D12ProtectedSession](../gc\reference\graphics\d3d12\interfaces\id3d12protectedsession/id3d12protectedsession_public.md)

