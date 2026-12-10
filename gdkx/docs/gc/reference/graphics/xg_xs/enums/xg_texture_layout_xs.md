---
author: sdgmiller
title: "XG_TEXTURE_LAYOUT (Xbox Series consoles)"
description: "Specifies the options for a texture layout. On Xbox, this enumeration includes Xbox extension members."
kindex: XG_TEXTURE_LAYOUT
ms.author: xgdev
ms.topic: reference
edited: 00/00/0000
ms.date: '08/01/2022'
permissioned-type: secret
---

# XG_TEXTURE_LAYOUT (Xbox Series consoles)  

Specifies the options for a texture layout. On Xbox, this enumeration includes Xbox extension members.   

## Syntax  
  
```cpp
typedef enum XG_TEXTURE_LAYOUT    
{  
    XG_TEXTURE_LAYOUT_UNKNOWN = 0,  
    XG_TEXTURE_LAYOUT_DEFAULT = XG_TEXTURE_LAYOUT_UNKNOWN,  
    XG_TEXTURE_LAYOUT_ROW_MAJOR = 1,  
    XG_TEXTURE_LAYOUT_64KB_UNDEFINED_SWIZZLE = 2,  
    XG_TEXTURE_LAYOUT_64KB_STANDARD_SWIZZLE = 3,  
    XG_TEXTURE_LAYOUT_SWIZZLE_MODE_LINEAR = ( 0x100 | XG_SWIZZLE_MODE_LINEAR ),  
    XG_TEXTURE_LAYOUT_SWIZZLE_MODE_256B_S = ( 0x100 | XG_SWIZZLE_MODE_256B_S ),  
    XG_TEXTURE_LAYOUT_SWIZZLE_MODE_256B_D = ( 0x100 | XG_SWIZZLE_MODE_256B_D ),  
    XG_TEXTURE_LAYOUT_SWIZZLE_MODE_256B_R = ( 0x100 | XG_SWIZZLE_MODE_256B_R ),  
    XG_TEXTURE_LAYOUT_SWIZZLE_MODE_4KB_Z = ( 0x100 | XG_SWIZZLE_MODE_4KB_Z ),  
    XG_TEXTURE_LAYOUT_SWIZZLE_MODE_4KB_S = ( 0x100 | XG_SWIZZLE_MODE_4KB_S ),  
    XG_TEXTURE_LAYOUT_SWIZZLE_MODE_4KB_D = ( 0x100 | XG_SWIZZLE_MODE_4KB_D ),  
    XG_TEXTURE_LAYOUT_SWIZZLE_MODE_4KB_R = ( 0x100 | XG_SWIZZLE_MODE_4KB_R ),  
    XG_TEXTURE_LAYOUT_SWIZZLE_MODE_64KB_Z = ( 0x100 | XG_SWIZZLE_MODE_64KB_Z ),  
    XG_TEXTURE_LAYOUT_SWIZZLE_MODE_64KB_S = ( 0x100 | XG_SWIZZLE_MODE_64KB_S ),  
    XG_TEXTURE_LAYOUT_SWIZZLE_MODE_64KB_D = ( 0x100 | XG_SWIZZLE_MODE_64KB_D ),  
    XG_TEXTURE_LAYOUT_SWIZZLE_MODE_64KB_R = ( 0x100 | XG_SWIZZLE_MODE_64KB_R ),  
    XG_TEXTURE_LAYOUT_SWIZZLE_MODE_VAR_Z = ( 0x100 | XG_SWIZZLE_MODE_VAR_Z ),  
    XG_TEXTURE_LAYOUT_SWIZZLE_MODE_VAR_S = ( 0x100 | XG_SWIZZLE_MODE_VAR_S ),  
    XG_TEXTURE_LAYOUT_SWIZZLE_MODE_VAR_D = ( 0x100 | XG_SWIZZLE_MODE_VAR_D ),  
    XG_TEXTURE_LAYOUT_SWIZZLE_MODE_VAR_R = ( 0x100 | XG_SWIZZLE_MODE_VAR_R ),  
    XG_TEXTURE_LAYOUT_SWIZZLE_MODE_64KB_Z_T = ( 0x100 | XG_SWIZZLE_MODE_64KB_Z_T ),  
    XG_TEXTURE_LAYOUT_SWIZZLE_MODE_64KB_S_T = ( 0x100 | XG_SWIZZLE_MODE_64KB_S_T ),  
    XG_TEXTURE_LAYOUT_SWIZZLE_MODE_64KB_D_T = ( 0x100 | XG_SWIZZLE_MODE_64KB_D_T ),  
    XG_TEXTURE_LAYOUT_SWIZZLE_MODE_64KB_R_T = ( 0x100 | XG_SWIZZLE_MODE_64KB_R_T ),  
    XG_TEXTURE_LAYOUT_SWIZZLE_MODE_4KB_Z_X = ( 0x100 | XG_SWIZZLE_MODE_4KB_Z_X ),  
    XG_TEXTURE_LAYOUT_SWIZZLE_MODE_4KB_S_X = ( 0x100 | XG_SWIZZLE_MODE_4KB_S_X ),  
    XG_TEXTURE_LAYOUT_SWIZZLE_MODE_4KB_D_X = ( 0x100 | XG_SWIZZLE_MODE_4KB_D_X ),  
    XG_TEXTURE_LAYOUT_SWIZZLE_MODE_4KB_R_X = ( 0x100 | XG_SWIZZLE_MODE_4KB_R_X ),  
    XG_TEXTURE_LAYOUT_SWIZZLE_MODE_64KB_Z_X = ( 0x100 | XG_SWIZZLE_MODE_64KB_Z_X ),  
    XG_TEXTURE_LAYOUT_SWIZZLE_MODE_64KB_S_X = ( 0x100 | XG_SWIZZLE_MODE_64KB_S_X ),  
    XG_TEXTURE_LAYOUT_SWIZZLE_MODE_64KB_D_X = ( 0x100 | XG_SWIZZLE_MODE_64KB_D_X ),  
    XG_TEXTURE_LAYOUT_SWIZZLE_MODE_64KB_R_X = ( 0x100 | XG_SWIZZLE_MODE_64KB_R_X ),  
    XG_TEXTURE_LAYOUT_SWIZZLE_MODE_VAR_Z_X = ( 0x100 | XG_SWIZZLE_MODE_VAR_Z_X ),  
    XG_TEXTURE_LAYOUT_SWIZZLE_MODE_VAR_S_X = ( 0x100 | XG_SWIZZLE_MODE_VAR_S_X ),  
    XG_TEXTURE_LAYOUT_SWIZZLE_MODE_VAR_D_X = ( 0x100 | XG_SWIZZLE_MODE_VAR_D_X ),  
    XG_TEXTURE_LAYOUT_SWIZZLE_MODE_VAR_R_X = ( 0x100 | XG_SWIZZLE_MODE_VAR_R_X ),  
} XG_TEXTURE_LAYOUT  
```  
  
## Constants  
  
| Constant | Description |
| --- | --- |
| XG_TEXTURE_LAYOUT_UNKNOWN | The layout is unspecified, and/or the driver can select the texture layout.   |  
| XG_TEXTURE_LAYOUT_DEFAULT | The layout is unspecified, and/or the driver can select the texture layout. |  
| XG_TEXTURE_LAYOUT_ROW_MAJOR | Linear texture/buffer layout.  |  
| XG_TEXTURE_LAYOUT_64KB_UNDEFINED_SWIZZLE | Specifies a driver-selected swizzle pattern with 64KB blocks. |  
| XG_TEXTURE_LAYOUT_64KB_STANDARD_SWIZZLE | Specifies a driver-selected swizzle pattern with 64KB blocks in a standardized pattern. |  
| XG_TEXTURE_LAYOUT_SWIZZLE_MODE_LINEAR |See Remarks.   |  
| XG_TEXTURE_LAYOUT_SWIZZLE_MODE_256B_S |See Remarks.   |  
| XG_TEXTURE_LAYOUT_SWIZZLE_MODE_256B_D |See Remarks.   |  
| XG_TEXTURE_LAYOUT_SWIZZLE_MODE_256B_R |See Remarks.   |  
| XG_TEXTURE_LAYOUT_SWIZZLE_MODE_4KB_Z | See Remarks.  |  
| XG_TEXTURE_LAYOUT_SWIZZLE_MODE_4KB_S | See Remarks.  |  
| XG_TEXTURE_LAYOUT_SWIZZLE_MODE_4KB_D | See Remarks.  |  
| XG_TEXTURE_LAYOUT_SWIZZLE_MODE_4KB_R | See Remarks.  |  
| XG_TEXTURE_LAYOUT_SWIZZLE_MODE_64KB_Z |See Remarks.   |  
| XG_TEXTURE_LAYOUT_SWIZZLE_MODE_64KB_S |See Remarks.   |  
| XG_TEXTURE_LAYOUT_SWIZZLE_MODE_64KB_D |See Remarks.   |  
| XG_TEXTURE_LAYOUT_SWIZZLE_MODE_64KB_R |See Remarks.   |  
| XG_TEXTURE_LAYOUT_SWIZZLE_MODE_VAR_Z | See Remarks.  |  
| XG_TEXTURE_LAYOUT_SWIZZLE_MODE_VAR_S | See Remarks.  |  
| XG_TEXTURE_LAYOUT_SWIZZLE_MODE_VAR_D | See Remarks.  |  
| XG_TEXTURE_LAYOUT_SWIZZLE_MODE_VAR_R | See Remarks.  |  
| XG_TEXTURE_LAYOUT_SWIZZLE_MODE_64KB_Z_T |See Remarks. |  
| XG_TEXTURE_LAYOUT_SWIZZLE_MODE_64KB_S_T |See Remarks. |  
| XG_TEXTURE_LAYOUT_SWIZZLE_MODE_64KB_D_T |See Remarks. |  
| XG_TEXTURE_LAYOUT_SWIZZLE_MODE_64KB_R_T |See Remarks. |  
| XG_TEXTURE_LAYOUT_SWIZZLE_MODE_4KB_Z_X | See Remarks.|  
| XG_TEXTURE_LAYOUT_SWIZZLE_MODE_4KB_S_X | See Remarks.|  
| XG_TEXTURE_LAYOUT_SWIZZLE_MODE_4KB_D_X | See Remarks.|  
| XG_TEXTURE_LAYOUT_SWIZZLE_MODE_4KB_R_X | See Remarks.|  
| XG_TEXTURE_LAYOUT_SWIZZLE_MODE_64KB_Z_X |See Remarks. |  
| XG_TEXTURE_LAYOUT_SWIZZLE_MODE_64KB_S_X |See Remarks. |  
| XG_TEXTURE_LAYOUT_SWIZZLE_MODE_64KB_D_X |See Remarks. |  
| XG_TEXTURE_LAYOUT_SWIZZLE_MODE_64KB_R_X |See Remarks. |  
| XG_TEXTURE_LAYOUT_SWIZZLE_MODE_VAR_Z_X | See Remarks.|  
| XG_TEXTURE_LAYOUT_SWIZZLE_MODE_VAR_S_X | See Remarks.|  
| XG_TEXTURE_LAYOUT_SWIZZLE_MODE_VAR_D_X | See Remarks.|  
| XG_TEXTURE_LAYOUT_SWIZZLE_MODE_VAR_R_X | See Remarks.|  
  
## Remarks  
  
The XG_TEXTURE_LAYOUT_SWIZZLE_MODE_* texture layout values specify Xbox hardware specific swizzle modes. See the corresponding members of [XG_SWIZZLE_MODE](./xg_swizzle_mode.md) for more details.
  
## Requirements  
  
**Header:** xg_xs.h  
**Supported Platforms**: Xbox Series consoles  
  
## See also  
[Texture layouts and tiling for Xbox Series X&#124;S](https://learn.microsoft.com/gaming/gdk/_content/gc/graphics/scarlett-tex-layouts)

[xg_xs](../gc\reference\graphics\xg_xs/xg_xs_members.md)  

  
  


