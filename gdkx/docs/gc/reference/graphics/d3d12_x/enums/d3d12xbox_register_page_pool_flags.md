---
author: jackell
title: "D3D12XBOX_REGISTER_PAGE_POOL_FLAGS (Xbox One family)"
description: "Flags to be used with the RegisterPagePool2X API"
kindex: D3D12XBOX_REGISTER_PAGE_POOL_FLAGS
ms.author: jackell
ms.topic: reference
edited: 00/00/0000
ms.date: '08/01/2022'
permissioned-type: secret
---

# D3D12XBOX_REGISTER_PAGE_POOL_FLAGS (Xbox One family)  

Flags to be used with the [RegisterPagePool2X](../interfaces/id3d12device3/methods/id3d12device3_registerpagepool2x.md) API 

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
| D3D12XBOX_REGISTER_PAGE_POOL_FLAG_NONE | default behaviour |
| D3D12XBOX_REGISTER_PAGE_POOL_FLAG_2MB_PAGES | Enforce 2 MB pages for this pool |


## Requirements  

**Header:** d3d12_x.h  

## See also  

[d3d12_x members](../gc\reference\graphics\d3d12_x/d3d12_x_members.md)  

