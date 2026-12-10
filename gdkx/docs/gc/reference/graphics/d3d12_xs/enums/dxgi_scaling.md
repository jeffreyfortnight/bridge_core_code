---
author: sdgmiller
title: "DXGI_SCALING (Xbox Series consoles)"
description: "Identifies resize behavior when the back-buffer size does not match the size of the target output."
kindex: DXGI_SCALING
ms.author: copritch
ms.topic: reference
edited: 00/00/0000
ms.date: '08/01/2022'
permissioned-type: secret
---

# DXGI_SCALING (Xbox Series consoles)  

Identifies resize behavior when the back-buffer size does not match the size of the target output.

## Syntax  
  
```cpp
typedef enum DXGI_SCALING    
{  
    DXGI_SCALING_STRETCH = 0,  
    DXGI_SCALING_NONE = 1,  
} DXGI_SCALING  
```  
  
## Constants  
  
| Constant | Description |
| --- | --- |
| DXGI_SCALING_STRETCH | Directs DXGI to make the back-buffer contents scale to fit the presentation target size.   |  
| DXGI_SCALING_NONE | Directs DXGI to make the back-buffer contents appear without any scaling when the presentation target size is not equal to the back-buffer size.   |  
  
## Remarks  
  
This enum is not used on Xbox Series X&#124;S.
  
## Requirements  
  
**Header:** d3d12_xs.h  
**Supported Platforms**: Xbox Series consoles  
  
## See also  
[d3d12_xs](../gc\reference\graphics\d3d12_xs/d3d12_xs_members.md)  

  
  

