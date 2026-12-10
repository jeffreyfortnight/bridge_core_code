---
author: sdgmiller
title: "DXGI_MODE_ROTATION (Xbox Series consoles)"
description: "Flags that indicate how the back buffers should be rotated to fit the physical rotation of a monitor."
kindex: DXGI_MODE_ROTATION
ms.author: xgdev
ms.topic: reference
edited: 00/00/0000
ms.date: '08/01/2022'
permissioned-type: secret
---

# DXGI_MODE_ROTATION (Xbox Series consoles)  

Flags that indicate how the back buffers should be rotated to fit the physical rotation of a monitor.
This is unsupported on Xbox Series consoles.

## Syntax  
  
```cpp
typedef enum DXGI_MODE_ROTATION    
{  
    DXGI_MODE_ROTATION_UNSPECIFIED = 0,  
    DXGI_MODE_ROTATION_IDENTITY = 1,  
    DXGI_MODE_ROTATION_ROTATE90 = 2,  
    DXGI_MODE_ROTATION_ROTATE180 = 3,  
    DXGI_MODE_ROTATION_ROTATE270 = 4  
} DXGI_MODE_ROTATION  
```  
  
## Constants  
  
| Constant | Description |
| --- | --- |
| DXGI_MODE_ROTATION_UNSPECIFIED | Unspecified rotation.   |  
| DXGI_MODE_ROTATION_IDENTITY | Specifies no rotation.   |  
| DXGI_MODE_ROTATION_ROTATE90 | Specifies 90 degrees of rotation.   |  
| DXGI_MODE_ROTATION_ROTATE180 | Specifies 180 degrees of rotation.   |  
| DXGI_MODE_ROTATION_ROTATE270 | Specifies 270 degrees of rotation.   |  
  
  
## Requirements  
  
**Header:** d3d12_xs.h  
**Supported Platforms**: Xbox Series consoles  
  
## See also  
[d3d12_xs](../gc\reference\graphics\d3d12_xs/d3d12_xs_members.md)  

  
  

