---
author: sdgmiller
title: "D3D_PARAMETER_FLAGS (Xbox Series consoles and Xbox One family)"
description: "Indicates semantic flags for function parameters."
kindex: D3D_PARAMETER_FLAGS
ms.author: xgdev
ms.topic: reference
edited: 00/00/0000
ms.date: '08/01/2022'
permissioned-type: secret
---

# D3D_PARAMETER_FLAGS (Xbox Series consoles and Xbox One family)  

Indicates semantic flags for function parameters.    

## Syntax  
  
```cpp
typedef enum _D3D_PARAMETER_FLAGS    
{  
    D3D_PF_NONE = 0,  
    D3D_PF_IN = 0x1,  
    D3D_PF_OUT = 0x2,  
    D3D_PF_FORCE_DWORD = 0x7fffffff  
} D3D_PARAMETER_FLAGS  
```  
  
## Constants  
  
| Constant | Description |
| --- | --- |
| D3D_PF_NONE | The parameter has no semantic flags.   |  
| D3D_PF_IN | Indicates an input parameter.   |  
| D3D_PF_OUT | Indicates an output parameter.   |  
| D3D_PF_FORCE_DWORD | Forces this enumeration to compile to 32 bits in size. Without this value, some compilers would allow this enumeration to compile to a size other than 32 bits. This value is not used.   |  
  
## Requirements  
  
**Header:** d3d12shader_x.h and d3d12video_xs.h  
**Supported Platforms**: Xbox Series consoles and Xbox One family  
  
## See also  
[d3d12shader_x](../gc\reference\graphics\d3d12shader_x/d3d12shader_x_members.md)  

  
  

