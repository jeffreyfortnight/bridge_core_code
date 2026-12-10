---
author: mattbron
title: "D3D12_SAMPLER_FEEDBACK_TIER (Xbox One family)"
description: "Defines constants that specify sampler feedback support."
kindex: D3D12_SAMPLER_FEEDBACK_TIER
ms.author: mattbron
ms.topic: reference
edited: 00/00/0000
ms.date: '08/01/2022'
permissioned-type: secret
---

# D3D12_SAMPLER_FEEDBACK_TIER (Xbox One family)  

Defines constants that specify sampler feedback support.  

## Syntax  

```cpp
enum D3D12_SAMPLER_FEEDBACK_TIER
{
  D3D12_SAMPLER_FEEDBACK_TIER_NOT_SUPPORTED = 0,
  D3D12_SAMPLER_FEEDBACK_TIER_0_9 = 90,
  D3D12_SAMPLER_FEEDBACK_TIER_1_0 = 100,
  D3D12_SAMPLER_FEEDBACK_TIER_1_X = 101
}
```

## Constants  

| Constant | Description |
| -------- | ----------- |
| D3D12_SAMPLER_FEEDBACK_TIER_NOT_SUPPORTED | Specifies that sampler feedback is not supported. Attempts at calling sampler feedback APIs represent an error. |
| D3D12_SAMPLER_FEEDBACK_TIER_0_9 | See [D3D12_SAMPLER_FEEDBACK_TIER ](https://learn.microsoft.com/windows/win32/api/d3d12/ne-d3d12-d3d12_sampler_feedback_tier)
| D3D12_SAMPLER_FEEDBACK_TIER_1_0 | Specifies sample feedback is supported to tier 1.0. This indicates that sampler feedback is supported for all texture addressing modes, and feedback-writing methods are supported irrespective of the passed-in shader resource view. |
| D3D12_SAMPLER_FEEDBACK_TIER_1_X | Specifies the Xbox tier of sampler feedback support |


## Requirements  

Header: d3d12_x.h  

## See also  

[d3d12_x members](../gc\reference\graphics\d3d12_x/d3d12_x_members.md)  

