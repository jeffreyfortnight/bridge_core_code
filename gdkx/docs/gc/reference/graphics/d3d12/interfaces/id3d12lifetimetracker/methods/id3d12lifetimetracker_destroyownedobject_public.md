---
author: sdgmiller
title: "DestroyOwnedObject"
description: "Destroys a lifetime-tracked object."
kindex: ID3D12LifetimeTracker::DestroyOwnedObject
ms.author: xgdev
ms.topic: reference
edited: 00/00/0000
ms.ghast.git.hash: 8f2547f96c61b4c1950a8bcfe2bc98739dc6f3b3
ms.ghast.git.reporelativepath: sdk-api-src/content/d3d12/nf-d3d12-id3d12lifetimetracker-destroyownedobject.md
ms.ghast.git.repourl: https://github.com/MicrosoftDocs/sdk-api.git
ms.ghast.translator.version: 1
permissioned-type: secret
---

# ID3D12LifetimeTracker::DestroyOwnedObject


Destroys a lifetime-tracked object.


## Syntax

```cpp
HRESULT DestroyOwnedObject(
    ID3D12DeviceChild  pObject
)
```

### Parameters
*pObject [in]*  
Type: ID3D12DeviceChild *

A pointer to an **ID3D12DeviceChild** interface representing the lifetime-tracked object.


### Return value
Type: HRESULT



## Remarks

## Requirements

**Header:** d3d12_xs.h or d3d12_x.h  
**Library:** d3d12_xs.lib or d3d12_x.lib  
**Supported Platforms**: Xbox Series consoles and Xbox One family

## See Also