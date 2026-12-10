---
author: sdgmiller
title: "D3D12XBOX_VIRTUAL_MEMORY_CONFIGURATION_FLAGS (Xbox Series consoles)"
description: "Configuration flags for the D3D12ConfigureVirtualMemoryX API."
kindex: D3D12XBOX_VIRTUAL_MEMORY_CONFIGURATION_FLAGS
ms.author: xgdev
ms.topic: reference
edited: 00/00/0000
ms.date: '08/01/2022'
permissioned-type: secret
---

# D3D12XBOX_VIRTUAL_MEMORY_CONFIGURATION_FLAGS (Xbox Series consoles)  

Configuration flags for the D3D12ConfigureVirtualMemoryX API.  

## Syntax  
  
```cpp
enum D3D12XBOX_VIRTUAL_MEMORY_CONFIGURATION_FLAGS    
{  
    D3D12XBOX_VIRTUAL_MEMORY_CONFIGURATION_FLAG_NONE = 0,  
    D3D12XBOX_VIRTUAL_MEMORY_CONFIGURATION_FLAG_ENABLE_LEGACY_LOWER_BOUND = 0x0001,  
}  
```  
  
## Constants  
  
| Constant | Description |
| --- | --- |
| D3D12XBOX_VIRTUAL_MEMORY_CONFIGURATION_FLAG_NONE | None. |  
| D3D12XBOX_VIRTUAL_MEMORY_CONFIGURATION_FLAG_ENABLE_LEGACY_LOWER_BOUND | No longer supported.   |  
  
## Remarks  
  
The only currently supported flag is D3D12XBOX_VIRTUAL_MEMORY_CONFIGURATION_FLAG_NONE.
  
## Requirements  
  
**Header:** d3d12_xs.h  
**Supported Platforms**: Xbox Series consoles  
  
## See also  

[d3d12_xs](../gc\reference\graphics\d3d12_xs/d3d12_xs_members.md)  

[D3D12ConfigureVirtualMemoryX](../functions/d3d12configurevirtualmemoryx.md)
  
  

