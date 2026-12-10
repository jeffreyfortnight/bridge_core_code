---
author: sdgmiller
title: "D3D12_RESOURCE_BARRIER_FLAGS (Xbox One family)"
description: "Flags for setting a resource barrier."
kindex: D3D12_RESOURCE_BARRIER_FLAGS
ms.author: mattbron
ms.topic: reference
edited: 07/25/2019
quality: good
ms.date: '08/01/2022'
permissioned-type: secret
---

# D3D12_RESOURCE_BARRIER_FLAGS (Xbox One family)  

Flags that specify the settings for the resource barrier.  

## Syntax  
  
```cpp
typedef enum D3D12_RESOURCE_BARRIER_FLAGS
{  
    D3D12_RESOURCE_BARRIER_FLAG_NONE = 0x0,  
    D3D12_RESOURCE_BARRIER_FLAG_BEGIN_ONLY = 0x1,  
    D3D12_RESOURCE_BARRIER_FLAG_END_ONLY = 0x2,  
    D3D12XBOX_RESOURCE_BARRIER_FLAG_PREVENT_PIPELINE_FLUSH = 0x00010000,  
} D3D12_RESOURCE_BARRIER_FLAGS  
```  
  
## Constants  
  
| Constant | Description |
| --- | --- |
| D3D12_RESOURCE_BARRIER_FLAG_NONE | No flags are set.|  
| D3D12_RESOURCE_BARRIER_FLAG_BEGIN_ONLY | Starts a barrier transition in a new state. This puts a resource in a temporary no-access condition.|  
| D3D12_RESOURCE_BARRIER_FLAG_END_ONLY | Completes a transition. This sets a new state and restores active access to a resource.|  
| D3D12XBOX_RESOURCE_BARRIER_FLAG_PREVENT_PIPELINE_FLUSH | Prevents the pipeline from being flushed.|  
  
## Remarks  
  
The Flags member of the [D3D12_RESOURCE_BARRIER](https://learn.microsoft.com/windows/desktop/api/d3d12/ns-d3d12-d3d12_resource_barrier) structure uses this enumeration.  

The Microsoft Game Development Kit (GDK) for Xbox One defines the **D3D12XBOX_RESOURCE_BARRIER_FLAG_PREVENT_PIPELINE_FLUSH** extension member. For the non-Xbox&ndash;specific version of this enumeration, see [D3D12_RESOURCE_BARRIER_FLAGS](https://learn.microsoft.com/windows/desktop/api/d3d12/ne-d3d12-d3d12_resource_barrier_flags).
  
## Requirements  
  
**Header:** d3d12_x.h
  
**Supported platforms:** Xbox One family  
  
## See also

[d3d12_x](../gc\reference\graphics\d3d12_x/d3d12_x_members.md)
  

