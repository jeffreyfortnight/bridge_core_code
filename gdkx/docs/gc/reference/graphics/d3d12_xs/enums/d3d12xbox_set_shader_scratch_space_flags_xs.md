---
author: sdgmiller
title: "D3D12XBOX_SET_SHADER_SCRATCH_SPACE_FLAGS (Xbox Series consoles)"
description: "Defines the flags used to manage scratch space."
kindex: D3D12XBOX_SET_SHADER_SCRATCH_SPACE_FLAGS
ms.author: xgdev
ms.topic: reference
edited: 00/00/0000
ms.date: '08/01/2022'
permissioned-type: secret
---

# D3D12XBOX_SET_SHADER_SCRATCH_SPACE_FLAGS (Xbox Series consoles)  

Defines the flags used to manage scratch space.     

## Syntax  
  
```cpp
typedef enum D3D12XBOX_SET_SHADER_SCRATCH_SPACE_FLAGS    
{  
    D3D12XBOX_SET_SHADER_SCRATCH_SPACE_FLAGS_GRAPHICS = 0x1,  
    D3D12XBOX_SET_SHADER_SCRATCH_SPACE_FLAGS_COMPUTE = 0x2,  
    D3D12XBOX_SET_SHADER_SCRATCH_SPACE_FLAGS_W32 = 0x4
} D3D12XBOX_SET_SHADER_SCRATCH_SPACE_FLAGS  
```  
  
## Constants  
  
| Constant | Description |
| --- | --- |
| D3D12XBOX_SET_SHADER_SCRATCH_SPACE_FLAGS_GRAPHICS | Use graphics for the scratch space.  |  
| D3D12XBOX_SET_SHADER_SCRATCH_SPACE_FLAGS_COMPUTE | Use compute for the scratch space.  |  
| D3D12XBOX_SET_SHADER_SCRATCH_SPACE_FLAGS_W32 | Use a 32-bit stride index for the scratch space. If not specified, a 64-bit stride index is used by default.  |  
  
## Requirements  
  
**Header:** d3d12_xs.h  
**Supported Platforms**: Xbox Series X&#124;S  
  
## See also  
[d3d12_xs](../gc\reference\graphics\d3d12_xs/d3d12_xs_members.md)  

  
  

