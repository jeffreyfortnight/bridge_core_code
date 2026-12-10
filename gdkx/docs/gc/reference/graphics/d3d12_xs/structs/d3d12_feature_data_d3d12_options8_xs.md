---
author: sdgmiller
title: "D3D12_FEATURE_DATA_D3D12_OPTIONS8 (Xbox Series consoles)"
description: "Indicates the level of support that the adapter provides for unaligned block textures."
kindex: D3D12_FEATURE_DATA_D3D12_OPTIONS8
ms.author: xgdev
ms.topic: reference
edited: 00/00/0000
ms.date: '08/01/2022'
permissioned-type: secret
---

# D3D12_FEATURE_DATA_D3D12_OPTIONS8 (Xbox Series consoles)  

Indicates the level of support that the adapter provides for unaligned block textures.    

## Syntax  

```cpp
struct D3D12_FEATURE_DATA_D3D12_OPTIONS8 {
  _Out_ BOOL UnalignedBlockTexturesSupported;
}
```

## Members  

`UnalignedBlockTexturesSupported`  
Type: _Out_ BOOL  

Indicates whether or not unaligned block-compressed textures are supported.

If **false**, then Direct3D 12 requires that the dimensions of the top-level mip of a block-compressed texture are aligned to multiples of 4 (such alignment requirements do not apply to less-detailed mips). If **true**, then no such alignment requirement applies to any mip level of a block-compressed texture.  

## Requirements  

Header: d3d12_xs.h  

## See also  

[d3d12_xs members](../gc\reference\graphics\d3d12_xs/d3d12_xs_members.md)  

