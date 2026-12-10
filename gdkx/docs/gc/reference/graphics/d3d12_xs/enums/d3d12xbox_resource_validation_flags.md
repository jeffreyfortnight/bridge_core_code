---
author: sdgmiller
title: "D3D12XBOX_RESOURCE_VALIDATION_FLAGS (Xbox Series consoles)"
description: "Flags that control validation behavior for individual resources."
kindex: D3D12XBOX_RESOURCE_VALIDATION_FLAGS
ms.author: xgdev
ms.topic: reference
edited: 00/00/0000
ms.date: '08/01/2022'
permissioned-type: secret
---

# D3D12XBOX_RESOURCE_VALIDATION_FLAGS (Xbox Series consoles)  

Flags that control validation behavior for individual resources.   

## Syntax  
  
```cpp
typedef enum D3D12XBOX_RESOURCE_VALIDATION_FLAGS    
{  
    D3D12XBOX_RESOURCE_VALIDATION_FLAG_NONE = 0,  
    D3D12XBOX_RESOURCE_VALIDATION_FLAG_DISABLE_BARRIER_VALIDATION = 1,  
} D3D12XBOX_RESOURCE_VALIDATION_FLAGS  
```  
  
## Constants  
  
| Constant | Description |
| --- | --- |
| D3D12XBOX_RESOURCE_VALIDATION_FLAG_NONE | None. |  
| D3D12XBOX_RESOURCE_VALIDATION_FLAG_DISABLE_BARRIER_VALIDATION | Disables barrier validation associated with just this resource. This flag is useful for resources that are passed between command queues and synchronized using custom GPU synchronization primitives.   |  
    
## Requirements  
  
**Header:** d3d12_xs.h  
**Supported Platforms**: Xbox Series consoles  
  
## See also  
[d3d12_xs](../gc\reference\graphics\d3d12_xs/d3d12_xs_members.md)  
[ID3D12Resource::SetValidationFlagsX](../interfaces/ID3D12Resource/methods/id3d12resource_setvalidationflagsx.md)

  
  

