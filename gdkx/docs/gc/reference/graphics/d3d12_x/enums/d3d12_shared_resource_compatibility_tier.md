---
author: sdgmiller
title: "D3D12_SHARED_RESOURCE_COMPATIBILITY_TIER (Xbox One family)"
description: "Defines constants that specify a cross-API sharing support tier."
kindex: D3D12_SHARED_RESOURCE_COMPATIBILITY_TIER
ms.author: xgdev
ms.topic: reference
edited: 00/00/0000
ms.date: '08/01/2022'
permissioned-type: secret
---

# D3D12_SHARED_RESOURCE_COMPATIBILITY_TIER (Xbox One family)  

Defines constants that specify a cross-API sharing support tier.

The resource data formats mentioned are members of the [DXGI_FORMAT enumeration](https://learn.microsoft.com/windows/win32/api/dxgiformat/ne-dxgiformat-dxgi_format).  

## Syntax  

```cpp
enum D3D12_SHARED_RESOURCE_COMPATIBILITY_TIER
{
  D3D12_SHARED_RESOURCE_COMPATIBILITY_TIER_0 = 0,
  D3D12_SHARED_RESOURCE_COMPATIBILITY_TIER_1 = ( D3D12_SHARED_RESOURCE_COMPATIBILITY_TIER_0 + 1 )
}
```

## Constants  

| Constant | Description |
| -------- | ----------- |
| D3D12_SHARED_RESOURCE_COMPATIBILITY_TIER_0 | See [D3D12_SHARED_RESOURCE_COMPATIBILITY_TIER](https://learn.microsoft.com/windows/win32/api/d3d12/ne-d3d12-d3d12_shared_resource_compatibility_tier) |
| D3D12_SHARED_RESOURCE_COMPATIBILITY_TIER_1 | See [D3D12_SHARED_RESOURCE_COMPATIBILITY_TIER](https://learn.microsoft.com/windows/win32/api/d3d12/ne-d3d12-d3d12_shared_resource_compatibility_tier) |


## Requirements  

Header: d3d12_x.h  

## See also  

[d3d12_x members](../gc\reference\graphics\d3d12_x/d3d12_x_members.md)  

