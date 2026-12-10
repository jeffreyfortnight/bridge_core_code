---
author: sdgmiller
title: "XG_SWIZZLE_MODE (Xbox Series consoles)"
description: "Enumeration of swizzle modes that select texture swizzling patterns."
kindex: XG_SWIZZLE_MODE
ms.author: xgdev
ms.topic: reference
edited: 00/00/0000
ms.date: '08/01/2022'
permissioned-type: secret
---

# XG_SWIZZLE_MODE (Xbox Series consoles)  

Enumeration of swizzle modes that select texture swizzling patterns.

## Syntax  
  
```cpp
enum XG_SWIZZLE_MODE    
{  
    XG_SWIZZLE_MODE_LINEAR = 0x00000000,  
    XG_SWIZZLE_MODE_256B_S = 0x00000001,  
    XG_SWIZZLE_MODE_256B_D = 0x00000002,  
    XG_SWIZZLE_MODE_256B_R = 0x00000003,  
    XG_SWIZZLE_MODE_4KB_Z = 0x00000004,  
    XG_SWIZZLE_MODE_4KB_S = 0x00000005,  
    XG_SWIZZLE_MODE_4KB_D = 0x00000006,  
    XG_SWIZZLE_MODE_4KB_R = 0x00000007,  
    XG_SWIZZLE_MODE_64KB_Z = 0x00000008,  
    XG_SWIZZLE_MODE_64KB_S = 0x00000009,  
    XG_SWIZZLE_MODE_64KB_D = 0x0000000a,  
    XG_SWIZZLE_MODE_64KB_R = 0x0000000b,  
    XG_SWIZZLE_MODE_VAR_Z = 0x0000000c,  
    XG_SWIZZLE_MODE_VAR_S = 0x0000000d,  
    XG_SWIZZLE_MODE_VAR_D = 0x0000000e,  
    XG_SWIZZLE_MODE_VAR_R = 0x0000000f,  
    XG_SWIZZLE_MODE_64KB_Z_T = 0x00000010,  
    XG_SWIZZLE_MODE_64KB_S_T = 0x00000011,  
    XG_SWIZZLE_MODE_64KB_D_T = 0x00000012,  
    XG_SWIZZLE_MODE_64KB_R_T = 0x00000013,  
    XG_SWIZZLE_MODE_4KB_Z_X = 0x00000014,  
    XG_SWIZZLE_MODE_4KB_S_X = 0x00000015,  
    XG_SWIZZLE_MODE_4KB_D_X = 0x00000016,  
    XG_SWIZZLE_MODE_4KB_R_X = 0x00000017,  
    XG_SWIZZLE_MODE_64KB_Z_X = 0x00000018,  
    XG_SWIZZLE_MODE_64KB_S_X = 0x00000019,  
    XG_SWIZZLE_MODE_64KB_D_X = 0x0000001a,  
    XG_SWIZZLE_MODE_64KB_R_X = 0x0000001b,  
    XG_SWIZZLE_MODE_VAR_Z_X = 0x0000001c,  
    XG_SWIZZLE_MODE_VAR_S_X = 0x0000001d,  
    XG_SWIZZLE_MODE_VAR_D_X = 0x0000001e,  
    XG_SWIZZLE_MODE_VAR_R_X = 0x0000001f,  
    XG_SWIZZLE_MODE_INVALID = 0xffffffff,  
}  
```  
  
## Constants  
  
| Constant | Description |
| --- | --- |
| XG_SWIZZLE_MODE_LINEAR | Linear swizzle mode with 256 byte row pitch alignment. |  
| XG_SWIZZLE_MODE_256B_S | 256 byte block swizzle with "S" microtiling pattern.   |  
| XG_SWIZZLE_MODE_256B_D | 256 byte block swizzle with "D" microtiling pattern.   |  
| XG_SWIZZLE_MODE_256B_R | 256 byte block swizzle with "R" microtiling pattern.   |  
| XG_SWIZZLE_MODE_4KB_Z | 4KB block swizzle with "Z" microtiling pattern.   |  
| XG_SWIZZLE_MODE_4KB_S | 4KB block swizzle with "S" microtiling pattern.   |  
| XG_SWIZZLE_MODE_4KB_D | 4KB block swizzle with "D" microtiling pattern.   |  
| XG_SWIZZLE_MODE_4KB_R | 4KB block swizzle with "R" microtiling pattern.   |  
| XG_SWIZZLE_MODE_64KB_Z | 64KB block swizzle with "Z" microtiling pattern.   |  
| XG_SWIZZLE_MODE_64KB_S | 64KB block swizzle with "S" microtiling pattern.   |  
| XG_SWIZZLE_MODE_64KB_D | 64KB block swizzle with "D" microtiling pattern.   |  
| XG_SWIZZLE_MODE_64KB_R | 64KB block swizzle with "R" microtiling pattern.   |  
| XG_SWIZZLE_MODE_VAR_Z | Not yet supported.   |  
| XG_SWIZZLE_MODE_VAR_S | Not yet supported.  |  
| XG_SWIZZLE_MODE_VAR_D | Not yet supported.  |  
| XG_SWIZZLE_MODE_VAR_R | Not yet supported.  |  
| XG_SWIZZLE_MODE_64KB_Z_T | 64KB block swizzle with "Z" microtiling pattern, and pipe swizzling limited to within the 64KB block.   |  
| XG_SWIZZLE_MODE_64KB_S_T | 64KB block swizzle with "S" microtiling pattern, and pipe swizzling limited to within the 64KB block.   |  
| XG_SWIZZLE_MODE_64KB_D_T | 64KB block swizzle with "D" microtiling pattern, and pipe swizzling limited to within the 64KB block.   |  
| XG_SWIZZLE_MODE_64KB_R_T | 64KB block swizzle with "R" microtiling pattern, and pipe swizzling limited to within the 64KB block.   |  
| XG_SWIZZLE_MODE_4KB_Z_X | 4KB block swizzle with "Z" microtiling pattern, and full pipe swizzling that spans multiple blocks. |  
| XG_SWIZZLE_MODE_4KB_S_X | 4KB block swizzle with "S" microtiling pattern, and full pipe swizzling that spans multiple blocks. |  
| XG_SWIZZLE_MODE_4KB_D_X | 4KB block swizzle with "D" microtiling pattern, and full pipe swizzling that spans multiple blocks. |  
| XG_SWIZZLE_MODE_4KB_R_X | 4KB block swizzle with "R" microtiling pattern, and full pipe swizzling that spans multiple blocks. |  
| XG_SWIZZLE_MODE_64KB_Z_X | 64KB block swizzle with "Z" microtiling pattern, and full pipe swizzling that spans multiple blocks. **The only supported swizzle mode for depth stencil resources.** |  
| XG_SWIZZLE_MODE_64KB_S_X | 64KB block swizzle with "S" microtiling pattern, and full pipe swizzling that spans multiple blocks.  |  
| XG_SWIZZLE_MODE_64KB_D_X | 64KB block swizzle with "D" microtiling pattern, and full pipe swizzling that spans multiple blocks.  |  
| XG_SWIZZLE_MODE_64KB_R_X | 64KB block swizzle with "R" microtiling pattern, and full pipe swizzling that spans multiple blocks. **The default swizzle mode for render target resources.**  |  
| XG_SWIZZLE_MODE_VAR_Z_X | Not yet supported.  |  
| XG_SWIZZLE_MODE_VAR_S_X | Not yet supported.  |  
| XG_SWIZZLE_MODE_VAR_D_X | Not yet supported.  |  
| XG_SWIZZLE_MODE_VAR_R_X | Not yet supported.  |  
| XG_SWIZZLE_MODE_INVALID | Represents an invalid swizzle mode. |  
  
## Remarks  

Not all swizzle modes are supported for all usages.

The swizzle patterns defined for each swizzle mode are dependent on element bytes per pixel, sample count, as well as resource dimension (2D versus 3D).

The swizzle modes that incorporate pipe swizzling have patterns dependent on hardware configuration (i.e. Anaconda vs Lockhart).
  
## Requirements  
  
**Header:** xg_xs.h  
**Supported Platforms**: Xbox Series consoles  
  
## See also  
[Texture layouts and tiling for Xbox Series X&#124;S](https://learn.microsoft.com/gaming/gdk/_content/gc/graphics/scarlett-tex-layouts)

[xg_xs](../gc\reference\graphics\xg_xs/xg_xs_members.md)  

  
  

