---
author: sdgmiller
title: "CreateLifetimeTracker (Xbox Series consoles)"
description: "Creates a lifetime tracker associated with an application-defined callback; the callback receives notifications when the lifetime of a tracked object is changed."
kindex: ID3D12Device5::CreateLifetimeTracker
ms.author: xgdev
ms.topic: reference
edited: 00/00/0000
ms.ghast.git.hash: 8f2547f96c61b4c1950a8bcfe2bc98739dc6f3b3
ms.ghast.git.reporelativepath: sdk-api-src/content/d3d12/nf-d3d12-id3d12device5-createlifetimetracker.md
ms.ghast.git.repourl: https://github.com/MicrosoftDocs/sdk-api.git
ms.ghast.translator.version: 1
permissioned-type: secret
---

# ID3D12Device5::CreateLifetimeTracker (Xbox Series consoles)  


Creates a lifetime tracker associated with an application-defined callback; the callback receives notifications when the lifetime of a tracked object is changed.


## Syntax

```cpp
HRESULT CreateLifetimeTracker(
    ID3D12LifetimeOwner  pOwner,
    const IID & riid,
    void  ppvTracker
)
```

### Parameters
*pOwner [in]*  
Type: ID3D12LifetimeOwner *

A pointer to an **ID3D12LifetimeOwner** interface representing the application-defined callback.


*riid [in]*  
Type: const IID &

A reference to the interface identifier (IID) of the interface to return in *ppvTracker*.


*ppvTracker [out]*  
Type: void **

A pointer to a memory block that receives the requested interface pointer to the created object.


### Return value
Type: HRESULT



## Remarks

## Requirements

**Header:** d3d12_xs.h  
**Library:** d3d12_xs.lib  
**Supported Platforms**: Xbox Series consoles

## See Also