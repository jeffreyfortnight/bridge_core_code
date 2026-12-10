---
author: sdgmiller
title: "D3D12_FEATURE_DATA_DISPLAYABLE (Xbox Series consoles)"
description: "This feature is currently in preview."
kindex: D3D12_FEATURE_DATA_DISPLAYABLE
ms.author: xgdev
ms.topic: reference
edited: 00/00/0000
ms.date: '08/01/2022'
permissioned-type: secret
---

# D3D12_FEATURE_DATA_DISPLAYABLE (Xbox Series consoles)  

This feature is currently in preview.    

## Syntax  

```cpp
struct D3D12_FEATURE_DATA_DISPLAYABLE {
  _Out_ BOOL DisplayableTexture;
  _Out_ D3D12_SHARED_RESOURCE_COMPATIBILITY_TIER SharedResourceCompatibilityTier;
}
```

## Members  

`DisplayableTexture`  
Type: _Out_ BOOL  

Textures can be displayable.    

`SharedResourceCompatibilityTier`  
Type: _Out_ D3D12_SHARED_RESOURCE_COMPATIBILITY_TIER  

See [D3D12_SHARED_RESOURCE_COMPATIBILITY_TIER](https://learn.microsoft.com/windows/win32/api/d3d12/ne-d3d12-d3d12_shared_resource_compatibility_tier)    

## Requirements  

Header: d3d12_xs.h  

## See also  

[d3d12_xs members](../gc\reference\graphics\d3d12_xs/d3d12_xs_members.md)  

