---
author: mattlee
title: "XG_SUGGEST_SWIZZLE_MODE_FLAGS (Xbox Series consoles)"
description: "Flags that affect the selection of swizzle modes."
kindex: XG_SUGGEST_SWIZZLE_MODE_FLAGS
ms.author: xgdev
ms.topic: reference
edited: 00/00/0000
ms.date: '08/01/2022'
permissioned-type: secret
---

# XG_SUGGEST_SWIZZLE_MODE_FLAGS (Xbox Series consoles)  

Flags that affect the selection of swizzle modes.

## Syntax  
  
```cpp
typedef enum XG_SUGGEST_SWIZZLE_MODE_FLAGS
{
    XG_SUGGEST_SWIZZLE_MODE_FLAG_NONE = 0,
    XG_SUGGEST_SWIZZLE_MODE_FLAG_OPTIMIZE_FOR_PERFORMANCE = 1,
    XG_SUGGEST_SWIZZLE_MODE_FLAG_OPTIMIZE_FOR_MEMORY_FOOTPRINT = 2,
} XG_SUGGEST_SWIZZLE_MODE_FLAGS;
```  
  
## Constants  
  
| Constant | Description |
| --- | --- |
| XG_SUGGEST_SWIZZLE_MODE_FLAG_NONE | No flags; use driver defaults. |  
| XG_SUGGEST_SWIZZLE_MODE_FLAG_OPTIMIZE_FOR_PERFORMANCE | Select a swizzle mode that is optimized for highest GPU performance.  Typically this means that the 64KB_R_X swizzle mode is selected, which aligns texture sizes to a relatively large 64KB block size.   |  
| XG_SUGGEST_SWIZZLE_MODE_FLAG_OPTIMIZE_FOR_MEMORY_FOOTPRINT | Select a swizzle mode that is optimized for smaller memory footprints, potentially at the cost of lower GPU performance.  Typically this means that a swizzle mode with 4KB block size will be selected.  |  
  
## Remarks  

The XG_SUGGEST_SWIZZLE_MODE_FLAG_OPTIMIZE_FOR_PERFORMANCE and XG_SUGGEST_SWIZZLE_MODE_FLAG_OPTIMIZE_FOR_MEMORY_FOOTPRINT flags are mutually exclusive and can not be used at the same time.

## Requirements  
  
**Header:** xg_xs.h  
**Supported Platforms**: Xbox Series consoles  
  
## See also  
[Texture layouts and tiling for Xbox Series X&#124;S](https://learn.microsoft.com/gaming/gdk/_content/gc/graphics/scarlett-tex-layouts)

[xg_xs](../gc\reference\graphics\xg_xs/xg_xs_members.md)  

  
  

