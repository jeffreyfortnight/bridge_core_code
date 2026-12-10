---
author: mstrgram
title: XG_SWIZZLE_PATTERN_INFO (Xbox Series consoles)
description: Describes the swizzle pattern of the hardware layout of a texture.
kindex: XG_SWIZZLE_PATTERN_INFO
ms.author: xgdev
ms.topic: reference
security: secret
edited: 00/00/0000
ms.date: 11/21/2023
---

# XG_SWIZZLE_PATTERN_INFO  

Describes the swizzle pattern of the hardware layout of a texture.

## Syntax  
  
```cpp
typedef struct XG_SWIZZLE_PATTERN_INFO {  
    UINT32 EquationIndex;
    UINT32 BlockWidth;
    UINT32 BlockHeight;
    UINT32 BlockSlices;
} XG_SWIZZLE_PATTERN_INFO  
```
  
### Members  
  
*EquationIndex*  
Type: UINT32

The index of the swizzle pattern equation (internal use only at this point).

*BlockWidth*  
Type: UINT32

The width (in elements) of the swizzle block.

*BlockHeight*  
Type: UINT32

The height (in elements) of the swizzle block.

*BlockSlices*  
Type: UINT32

The depth of the swizzle block.

## Remarks  
  
This structure is filled using the [GetSwizzlePatternInfo](../interfaces/XGTextureAddressComputer/methods/xgtextureaddresscomputer_getswizzlepatterninfo_xs.md) function.

The *EquationIndex* is an index into an internal data structure not currently
exposed in the API.

## Requirements  
  
**Header:** xg_xs.h   
**Supported Platforms**: {% term scarlett-family %}   
  
## See also  
[Texture layouts and tiling for Xbox Series X&#124;S](https://learn.microsoft.com/gaming/gdk/_content/gc/graphics/scarlett-tex-layouts)
[xg_xs](../gc\reference\graphics\xg_xs/xg_xs_members.md)  


