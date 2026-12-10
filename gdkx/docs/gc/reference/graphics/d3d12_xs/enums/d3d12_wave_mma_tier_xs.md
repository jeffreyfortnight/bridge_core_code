---
author: sdgmiller
title: "D3D12_WAVE_MMA_TIER (Xbox Series consoles)"
description: "Defines constants that specify a level of support for WaveMMA (wave_matrix) operations."
kindex: D3D12_WAVE_MMA_TIER
ms.author: xgdev
ms.topic: reference
edited: 00/00/0000
ms.date: '08/01/2022'
permissioned-type: secret
---

# D3D12_WAVE_MMA_TIER (Xbox Series consoles)  

Defines constants that specify a level of support for WaveMMA (wave_matrix) operations.  

## Syntax  

```cpp
enum D3D12_WAVE_MMA_TIER
{
  D3D12_WAVE_MMA_TIER_NOT_SUPPORTED = 0,
  D3D12_WAVE_MMA_TIER_1_0 = 10
}
```

## Constants  

| Constant | Description |
| -------- | ----------- |
| D3D12_WAVE_MMA_TIER_NOT_SUPPORTED | Specifies that WaveMMA (wave_matrix) operations are not supported. |
| D3D12_WAVE_MMA_TIER_1_0 | Specifies that WaveMMA (wave_matrix) operations are supported. |

## Requirements  
  
**Header:** d3d12_xs.h  
**Supported Platforms**: Xbox Series X&#124;S  

## See also  

[d3d12_xs members](../gc\reference\graphics\d3d12_xs/d3d12_xs_members.md)  

