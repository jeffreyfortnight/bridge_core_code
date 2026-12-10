---
author: sdgmiller
title: "StoreValue"
description: "Adds an entry to the cache."
kindex: ID3D12ShaderCacheSession::StoreValue
ms.author: xgdev
ms.topic: reference
edited: 00/00/0000
ms.ghast.git.hash: 8f2547f96c61b4c1950a8bcfe2bc98739dc6f3b3
ms.ghast.git.reporelativepath: sdk-api-src/content/d3d12/nf-d3d12-id3d12shadercachesession-storevalue.md
ms.ghast.git.repourl: https://github.com/MicrosoftDocs/sdk-api.git
ms.ghast.translator.version: 1
permissioned-type: secret
---

# ID3D12ShaderCacheSession::StoreValue


Adds an entry to the cache.


## Syntax

```cpp
HRESULT StoreValue(
    const void  pKey,
    UINT KeySize,
    const void  pValue,
    UINT ValueSize
)
```

### Parameters
*pKey*  
Type: const void *

The key of the entry to add.


*KeySize*  
Type: UINT

The size of the key, in bytes.


*pValue*  
Type: const void *

A pointer to a memory block containing the entry to add.


*ValueSize*  
Type: UINT

The size of the entry to add, in bytes.


### Return value
Type: HRESULT

If the function succeeds, it returns **S_OK**. Otherwise, it returns an [**HRESULT**](https://learn.microsoft.com/windows/desktop/com/structure-of-com-error-codes) [error code](https://learn.microsoft.com/windows/win32/com/com-error-codes-10).

|Return value|Description|
|-|-|
| DXGI_ERROR_ALREADY_EXISTS | There's an entry with the same key. |
| DXGI_ERROR_CACHE_HASH_COLLISION | There's an entry with the same hash as the provided key, but the key doesn't match. |
| DXGI_ERROR_CACHE_FULL | Adding this entry would cause the cache to become larger than its maximum size. |


## Remarks

## Requirements

**Header:** d3d12_xs.h or d3d12_x.h  
**Library:** d3d12_xs.lib or d3d12_x.lib  
**Supported Platforms**: Xbox Series consoles and Xbox One family

## See Also
* [D3D12 shader cache APIs](https://microsoft.github.io/DirectX-Specs/d3d/ShaderCache.html)