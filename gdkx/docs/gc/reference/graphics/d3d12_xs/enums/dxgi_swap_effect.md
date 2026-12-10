---
author: sdgmiller
title: "DXGI_SWAP_EFFECT (Xbox Series consoles)"
description: "Defines options for handling pixels in a display surface."
kindex: DXGI_SWAP_EFFECT
ms.author: xgdev
ms.topic: reference
edited: 00/00/0000
ms.date: '08/01/2022'
permissioned-type: secret
---

# DXGI_SWAP_EFFECT (Xbox Series consoles)  

Defines options for handling pixels in a display surface.

## Syntax  
  
```cpp
typedef enum DXGI_SWAP_EFFECT    
{  
    DXGI_SWAP_EFFECT_DISCARD = 0,  
    DXGI_SWAP_EFFECT_SEQUENTIAL = 1,  
    DXGI_SWAP_EFFECT_FLIP_SEQUENTIAL = 3  
} DXGI_SWAP_EFFECT  
```  
  
## Constants  
  
| Constant | Description |
| --- | --- |
| DXGI_SWAP_EFFECT_DISCARD | Unsupported on Xbox Series consoles. |  
| DXGI_SWAP_EFFECT_SEQUENTIAL | Unsupported on Xbox Series consoles.   |  
| DXGI_SWAP_EFFECT_FLIP_SEQUENTIAL | Specifies the flip presentation model and that DXGI persist the contents of the back buffer. |  
  
## Requirements  
  
**Header:** d3d12_xs.h  
**Supported Platforms**: Xbox Series consoles  
  
## See also  
[d3d12_xs](../gc\reference\graphics\d3d12_xs/d3d12_xs_members.md)  

  
  

