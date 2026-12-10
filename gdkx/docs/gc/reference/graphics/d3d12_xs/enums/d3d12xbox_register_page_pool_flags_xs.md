---
author: sdgmiller
title: "D3D12XBOX_REGISTER_PAGE_POOL_FLAGS (Xbox Series consoles)"
description: "Defines the flags used to register a page pool."
kindex: D3D12XBOX_REGISTER_PAGE_POOL_FLAGS
ms.author: xgdev
ms.topic: reference
edited: 00/00/0000
ms.date: '08/01/2022'
permissioned-type: secret
---

# D3D12XBOX_REGISTER_PAGE_POOL_FLAGS (Xbox Series consoles)  

Defines the flags used to register a page pool.

## Syntax  

```cpp
enum D3D12XBOX_REGISTER_PAGE_POOL_FLAGS
{
  D3D12XBOX_REGISTER_PAGE_POOL_FLAG_NONE = 0,
  D3D12XBOX_REGISTER_PAGE_POOL_FLAG_2MB_PAGES = 1
}
```

## Constants  

| Constant | Description |
| -------- | ----------- |
| D3D12XBOX_REGISTER_PAGE_POOL_FLAG_NONE | No flags are set. |
| D3D12XBOX_REGISTER_PAGE_POOL_FLAG_2MB_PAGES | The page pool uses huge (2MB) pages. |

## Requirements  

**Header:** d3d12_xs.h  
**Supported platforms:** Xbox One family  

## See also  

[d3d12_xs members](../gc\reference\graphics\d3d12_xs/d3d12_xs_members.md)  

