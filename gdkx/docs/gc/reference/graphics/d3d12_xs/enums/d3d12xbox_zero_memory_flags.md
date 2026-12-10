---
author: sdgmiller
title: "D3D12XBOX_ZERO_MEMORY_FLAGS (Xbox Series consoles)"
description: "Defines the flags used to zero memory."
kindex: D3D12XBOX_ZERO_MEMORY_FLAGS
ms.author: xgdev
ms.topic: reference
edited: 00/00/0000
ms.date: '08/01/2022'
permissioned-type: secret
---

# D3D12XBOX_ZERO_MEMORY_FLAGS (Xbox Series consoles)  

Defines the flags used to zero memory.    

## Syntax  
  
```cpp
enum D3D12XBOX_ZERO_MEMORY_FLAGS    
{  
    D3D12XBOX_ZERO_MEMORY_FLAG_NONE = 0,  
    D3D12XBOX_ZERO_MEMORY_FLAG_CPU_MEMSET_ONLY = 1,  
}  
```  
  
## Constants  
  
| Constant | Description |
| --- | --- |
| D3D12XBOX_ZERO_MEMORY_FLAG_NONE | No flags are specified.  |  
| D3D12XBOX_ZERO_MEMORY_FLAG_CPU_MEMSET_ONLY | Use only the CPU `memset()` call to zero memory.   |  
  
## Requirements  
  
**Header:** d3d12_xs.h  
Xbox Series consoles  
  
## See also  
[d3d12_xs](../gc\reference\graphics\d3d12_xs/d3d12_xs_members.md)  
  
  

