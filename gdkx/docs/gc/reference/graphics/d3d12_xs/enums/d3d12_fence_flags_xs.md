---
author: sdgmiller
title: "D3D12_FENCE_FLAGS (Xbox Series consoles)"
description: "Specifies fence options."
kindex: D3D12_FENCE_FLAGS
ms.author: xgdev
ms.topic: reference
edited: 00/00/0000
permissioned-type: secret
---

# D3D12_FENCE_FLAGS (Xbox Series consoles) 

Specifies fence options.  

## Syntax  
  
```cpp
typedef enum D3D12_FENCE_FLAGS    
{  
    D3D12_FENCE_FLAG_NONE = 0,  
    D3D12_FENCE_FLAG_SHARED = 0x1,  
    D3D12_FENCE_FLAG_SHARED_CROSS_ADAPTER = 0x2,  
    D3D12_FENCE_FLAG_NON_MONITORED = 0x4,  
    D3D12XBOX_FENCE_FLAG_DSTORAGE_DEBUG_USE_AFTER_FREE = 0x80,  
} D3D12_FENCE_FLAGS  
```  
  
## Constants  
  
| Constant | Description |
| --- | --- |
| D3D12_FENCE_FLAG_NONE | No options are specified.   |  
| D3D12_FENCE_FLAG_SHARED | The fence is shared.   |  
| D3D12_FENCE_FLAG_SHARED_CROSS_ADAPTER | The fence is shared with another GPU adapter.   |  
| D3D12_FENCE_FLAG_NON_MONITORED | The fence is of the non-monitored type. Non-monitored fences should only be used when the adapter doesn't support monitored fences, or when a fence is shared with an adapter that doesn't support monitored fences.   |  
| D3D12XBOX_FENCE_FLAG_DSTORAGE_DEBUG_USE_AFTER_FREE | TBD   |  
  
## Requirements  
  
**Header:** d3d12_xs.h
  
**Supported Platforms**: Xbox Series consoles
  
## See also  

[d3d12_xs](../gc\reference\graphics\d3d12_xs/d3d12_xs_members.md)  
  

