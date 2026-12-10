---
author: sdgmiller
title: "D3D12_STANDARD_MULTISAMPLE_QUALITY_LEVELS (Xbox Series consoles)"
description: "Specifies a multi-sample pattern type."
kindex: D3D12_STANDARD_MULTISAMPLE_QUALITY_LEVELS
ms.author: xgdev
ms.topic: reference
edited: 00/00/0000
ms.date: '08/01/2022'
permissioned-type: secret
---

# D3D12_STANDARD_MULTISAMPLE_QUALITY_LEVELS (Xbox Series consoles)  

Specifies a multi-sample pattern type.    

## Syntax  
  
```cpp
typedef enum D3D12_STANDARD_MULTISAMPLE_QUALITY_LEVELS    
{  
    D3D12_STANDARD_MULTISAMPLE_PATTERN = 0xffffffff,  
    D3D12_CENTER_MULTISAMPLE_PATTERN = 0xfffffffe  
} D3D12_STANDARD_MULTISAMPLE_QUALITY_LEVELS  
```  
  
## Constants  
  
| Constant | Description |
| --- | --- |
| D3D12_STANDARD_MULTISAMPLE_PATTERN | Pre-defined multi-sample patterns required for Direct3D 11 and Direct3D 10.1 hardware.   |  
| D3D12_CENTER_MULTISAMPLE_PATTERN | Pattern where all of the samples are located at the pixel center.   |  
  
## Remarks  
  
Useful for advanced and custom MSAA techniques.  
  
## Requirements  
  
**Header:** d3d12_xs.h  
**Supported Platforms**: Xbox Series consoles  
  
## See also  
[d3d12_xs](../gc\reference\graphics\d3d12_xs/d3d12_xs_members.md)  

  
  

