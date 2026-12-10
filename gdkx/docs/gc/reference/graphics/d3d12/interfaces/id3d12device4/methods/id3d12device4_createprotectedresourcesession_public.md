---
author: sdgmiller
title: "CreateProtectedResourceSession (Xbox Series consoles)"
description: "Creates an object that represents a session for content protection."
kindex: ID3D12Device4::CreateProtectedResourceSession
ms.author: xgdev
ms.topic: reference
edited: 00/00/0000
ms.ghast.git.hash: 8f2547f96c61b4c1950a8bcfe2bc98739dc6f3b3
ms.ghast.git.reporelativepath: sdk-api-src/content/d3d12/nf-d3d12-id3d12device4-createprotectedresourcesession.md
ms.ghast.git.repourl: https://github.com/MicrosoftDocs/sdk-api.git
ms.ghast.translator.version: 1
permissioned-type: secret
---

# ID3D12Device4::CreateProtectedResourceSession (Xbox Series consoles)  


Creates an object that represents a session for content protection. You can then provide that session when you're creating resource or heap objects, to indicate that they should be protected.

> **Note:**  
> Memory contents can't be transferred from a protected resource to an unprotected resource.


## Syntax

```cpp
HRESULT CreateProtectedResourceSession(
    const D3D12_PROTECTED_RESOURCE_SESSION_DESC  pDesc,
    const IID & riid,
    void  ppSession
)
```

### Parameters
*pDesc [in]*  
Type: const D3D12_PROTECTED_RESOURCE_SESSION_DESC *

A pointer to a constant **D3D12_PROTECTED_RESOURCE_SESSION_DESC** structure, describing the session to create.


*riid [in]*  
Type: const IID &

A reference to the globally unique identifier (**GUID**) of the [ID3D12ProtectedResourceSession](../../id3d12protectedresourcesession/id3d12protectedresourcesession_public.md) interface.


*ppSession [out]*  
Type: void **

A pointer to a memory block that receives an [ID3D12ProtectedResourceSession](../../id3d12protectedresourcesession/id3d12protectedresourcesession_public.md) interface pointer to the created session object.


### Return value
Type: HRESULT



## Remarks

## Requirements

**Header:** d3d12_xs.h  
**Library:** d3d12_xs.lib  
**Supported Platforms**: Xbox Series consoles

## See Also
