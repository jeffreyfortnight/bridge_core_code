---
author: sdgmiller
title: "D3D_INTERPOLATION_MODE (Xbox Series consoles and Xbox One family)"
description: "Specifies interpolation mode, which affects how values are calculated during rasterization."
kindex: D3D_INTERPOLATION_MODE
ms.author: xgdev
ms.topic: reference
edited: 00/00/0000
ms.date: '08/01/2022'
permissioned-type: secret
---

# D3D_INTERPOLATION_MODE (Xbox Series consoles and Xbox One family)  

Specifies interpolation mode, which affects how values are calculated during rasterization.    

## Syntax  
  
```cpp
typedef enum D3D_INTERPOLATION_MODE    
{  
    D3D_INTERPOLATION_UNDEFINED = 0,  
    D3D_INTERPOLATION_CONSTANT = 1,  
    D3D_INTERPOLATION_LINEAR = 2,  
    D3D_INTERPOLATION_LINEAR_CENTROID = 3,  
    D3D_INTERPOLATION_LINEAR_NOPERSPECTIVE = 4,  
    D3D_INTERPOLATION_LINEAR_NOPERSPECTIVE_CENTROID = 5,  
    D3D_INTERPOLATION_LINEAR_SAMPLE = 6,  
    D3D_INTERPOLATION_LINEAR_NOPERSPECTIVE_SAMPLE = 7  
} D3D_INTERPOLATION_MODE  
```  
  
## Constants  
  
| Constant | Description |
| --- | --- |
| D3D_INTERPOLATION_UNDEFINED | The interpolation mode is undefined.   |  
| D3D_INTERPOLATION_CONSTANT | Don't interpolate between register values.   |  
| D3D_INTERPOLATION_LINEAR | Interpolate linearly between register values.   |  
| D3D_INTERPOLATION_LINEAR_CENTROID | Interpolate linearly between register values but centroid clamped when multisampling.   |  
| D3D_INTERPOLATION_LINEAR_NOPERSPECTIVE | Interpolate linearly between register values but with no perspective correction.   |  
| D3D_INTERPOLATION_LINEAR_NOPERSPECTIVE_CENTROID | Interpolate linearly between register values but with no perspective correction and centroid clamped when multisampling.   |  
| D3D_INTERPOLATION_LINEAR_SAMPLE | Interpolate linearly between register values but sample clamped when multisampling.   |  
| D3D_INTERPOLATION_LINEAR_NOPERSPECTIVE_SAMPLE | Interpolate linearly between register values but with no perspective correction and sample clamped when multisampling.   |  
  
## Requirements  
  
**Header:** d3d12shader_x.h and d3d12video_xs.h  
**Supported Platforms**: Xbox Series consoles and Xbox One family  
  
## See also  
[d3d12shader_x](../gc\reference\graphics\d3d12shader_x/d3d12shader_x_members.md)  

  
  

