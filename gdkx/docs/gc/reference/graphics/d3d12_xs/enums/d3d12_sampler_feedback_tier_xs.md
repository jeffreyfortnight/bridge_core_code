---
author: sdgmiller
title: "D3D12_SAMPLER_FEEDBACK_TIER (Xbox Series consoles)"
description: "Hardware and driver support level for Sampler Feedback."
kindex: D3D12_SAMPLER_FEEDBACK_TIER
ms.author: xgdev
ms.topic: reference
edited: 00/00/0000
ms.date: '08/01/2022'
permissioned-type: secret
---

# D3D12_SAMPLER_FEEDBACK_TIER (Xbox Series consoles)  

Hardware and driver support level for Sampler Feedback.

## Syntax  
  
```cpp
typedef enum D3D12_SAMPLER_FEEDBACK_TIER    
{  
    D3D12_SAMPLER_FEEDBACK_TIER_NOT_SUPPORTED = 0,  
    D3D12_SAMPLER_FEEDBACK_TIER_0_9 = 90,  
    D3D12_SAMPLER_FEEDBACK_TIER_1_0 = 100,  
    D3D12_SAMPLER_FEEDBACK_TIER_1_X = 101,  
} D3D12_SAMPLER_FEEDBACK_TIER  
```  
  
## Constants  
  
| Constant | Description |
| --- | --- |
| D3D12_SAMPLER_FEEDBACK_TIER_NOT_SUPPORTED | Sampler Feedback is not supported.  |  
| D3D12_SAMPLER_FEEDBACK_TIER_0_9 | Sampler Feedback is only supported for certain texture addressing modes and with other restrictions. |  
| D3D12_SAMPLER_FEEDBACK_TIER_1_0 | Sampler Feedback is supported for all texture addressing modes, and feedback-writing methods are supported, irrespective of the passed-in shader resource view. |  
| D3D12_SAMPLER_FEEDBACK_TIER_1_X | Sampler Feedback feature support on Xbox Series X&#124;S is greater than the 1.0 tier. |  
  
## Remarks  
  
See the [Sampler Feedback feature specification](https://microsoft.github.io/DirectX-Specs/d3d/SamplerFeedback.html#feature-support) for more details.
  
## Requirements  
  
**Header:** d3d12_xs.h  
**Supported Platforms**: Xbox Series consoles  
  
## See also  
[d3d12_xs](../gc\reference\graphics\d3d12_xs/d3d12_xs_members.md)  

  
  

