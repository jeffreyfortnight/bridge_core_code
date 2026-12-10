---
author: sdgmiller
title: "DXGI_MODE_SCANLINE_ORDER (Xbox Series consoles)"
description: "Flags indicating the method the raster uses to create an image on a surface."
kindex: DXGI_MODE_SCANLINE_ORDER
ms.author: copritch
ms.topic: reference
edited: 00/00/0000
ms.date: '08/01/2022'
permissioned-type: secret
---

# DXGI_MODE_SCANLINE_ORDER (Xbox Series consoles)  

Flags indicating the method the raster uses to create an image on a surface. This is unsupported on Xbox Series consoles.

## Syntax  
  
```cpp
typedef enum DXGI_MODE_SCANLINE_ORDER    
{  
    DXGI_MODE_SCANLINE_ORDER_UNSPECIFIED = 0,  
    DXGI_MODE_SCANLINE_ORDER_PROGRESSIVE = 1,  
    DXGI_MODE_SCANLINE_ORDER_UPPER_FIELD_FIRST = 2,  
    DXGI_MODE_SCANLINE_ORDER_LOWER_FIELD_FIRST = 3  
} DXGI_MODE_SCANLINE_ORDER  
```  
  
## Constants  
  
| Constant | Description |
| --- | --- |
| DXGI_MODE_SCANLINE_ORDER_UNSPECIFIED | Scanline order is unspecified.   |  
| DXGI_MODE_SCANLINE_ORDER_PROGRESSIVE | The image is created from the first scanline to the last without skipping any.   |  
| DXGI_MODE_SCANLINE_ORDER_UPPER_FIELD_FIRST | The image is created beginning with the upper field.   |  
| DXGI_MODE_SCANLINE_ORDER_LOWER_FIELD_FIRST | The image is created beginning with the lower field.   |  
  
## Remarks  
  
This enum is not used on Xbox Series X&#124;S.  
  
## Requirements  
  
**Header:** d3d12_xs.h  
**Supported Platforms**: Xbox Series consoles  
  
## See also  
[d3d12_xs](../gc\reference\graphics\d3d12_xs/d3d12_xs_members.md)  

  
  

