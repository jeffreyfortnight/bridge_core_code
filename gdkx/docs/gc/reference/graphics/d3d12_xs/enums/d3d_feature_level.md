---
author: sdgmiller
title: "D3D_FEATURE_LEVEL (Xbox Series consoles)"
description: "Describes the set of features targeted by a Direct3D device."
kindex: D3D_FEATURE_LEVEL
ms.author: xgdev
ms.topic: reference
edited: 00/00/0000
ms.date: '08/01/2022'
permissioned-type: secret
---


# D3D_FEATURE_LEVEL (Xbox Series consoles)  

Describes the set of features targeted by a Direct3D device.    

## Syntax  
  
```cpp
typedef enum D3D_FEATURE_LEVEL    
{  
    D3D_FEATURE_LEVEL_9_1 = 0x9100,  
    D3D_FEATURE_LEVEL_9_2 = 0x9200,  
    D3D_FEATURE_LEVEL_9_3 = 0x9300,  
    D3D_FEATURE_LEVEL_10_0 = 0xa000,  
    D3D_FEATURE_LEVEL_10_1 = 0xa100,  
    D3D_FEATURE_LEVEL_11_0 = 0xb000,  
    D3D_FEATURE_LEVEL_11_1 = 0xb100,  
    D3D_FEATURE_LEVEL_12_0 = 0xc000,  
    D3D_FEATURE_LEVEL_12_1 = 0xc100,
    D3D_FEATURE_LEVEL_12_2 = 0xc200
} D3D_FEATURE_LEVEL  
```  
  
## Constants  
  
| Constant | Description |
| --- | --- |
| D3D_FEATURE_LEVEL_9_1 | Targets features supported by feature level 9.1, including shader model 2.   |  
| D3D_FEATURE_LEVEL_9_2 | Targets features supported by feature level 9.2, including shader model 2.   |  
| D3D_FEATURE_LEVEL_9_3 | Targets features supported by feature level 9.3, including shader model 2.0b.   |  
| D3D_FEATURE_LEVEL_10_0 | Targets features supported by Direct3D 10.0, including shader model 4.   |  
| D3D_FEATURE_LEVEL_10_1 | Targets features supported by Direct3D 10.1, including shader model 4.   |  
| D3D_FEATURE_LEVEL_11_0 | Targets features supported by Direct3D 11.0, including shader model 5.   |  
| D3D_FEATURE_LEVEL_11_1 | Targets features supported by Direct3D 11.1, including shader model 5 and logical blend operations. This feature level requires a display driver that is at least implemented to WDDM for Windows 8 (WDDM 1.2).   |  
| D3D_FEATURE_LEVEL_12_0 | Targets features supported by Direct3D 12.0, including shader model 5.   |  
| D3D_FEATURE_LEVEL_12_1 | Targets features supported by Direct3D 12.1, including shader model 5.   |  
| D3D_FEATURE_LEVEL_12_2 | Targets features supported by Direct3D 12.2.   |  


## Remarks  
  
For an overview of the capabilities of each feature level, see [Direct3D feature levels](https://learn.microsoft.com/windows/desktop/direct3d11/overviews-direct3d-11-devices-downlevel-intro).  

For information about limitations creating non-hardware-type devices on certain feature levels, see [Limitations creating WARP and reference devices](https://learn.microsoft.com/windows/desktop/direct3d11/overviews-direct3d-11-devices-limitations).
  
## Requirements  
  
**Header:** d3d12_xs.h  
**Supported Platforms**: Xbox Series consoles  
  
## See also  
[d3d12_xs](../gc\reference\graphics\d3d12_xs/d3d12_xs_members.md)  

  
  

