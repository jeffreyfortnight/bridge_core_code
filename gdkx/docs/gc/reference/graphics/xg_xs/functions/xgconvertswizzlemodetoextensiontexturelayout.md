---
author: mattlee
title: "XGConvertSwizzleModeToExtensionTextureLayout (Xbox Series consoles)"
description: "Converts an XG_SWIZZLE_MODE value to the equivalent extension XG_TEXTURE_LAYOUT value."
kindex: XGConvertSwizzleModeToExtensionTextureLayout
ms.author: xgdev
ms.topic: reference
edited: 00/00/0000
ms.date: '08/01/2022'
permissioned-type: secret
---

# XGConvertSwizzleModeToExtensionTextureLayout (Xbox Series consoles)  

Converts an XG_SWIZZLE_MODE value to the equivalent extension XG_TEXTURE_LAYOUT value.

## Syntax  
  
```cpp
bool XGConvertSwizzleModeToExtensionTextureLayout(
    XG_SWIZZLE_MODE SwizzleMode, 
    XG_TEXTURE_LAYOUT* pTextureLayout
)
```  
  
### Parameters  
  
*SwizzleMode* &nbsp;&nbsp;\_In\_  
Type: const [XG_SWIZZLE_MODE](../enums/xg_swizzle_mode.md)*
  
A swizzle mode value.  XG_SWIZZLE_MODE_INVALID is not a valid input to this function.
  
*pTextureLayout* &nbsp;&nbsp;\_Out\_  
Type: [XG_TEXTURE_LAYOUT](../../xg__NR/enums/xg_texture_layout.md)*
  
The output swizzle mode, in XG_TEXTURE_LAYOUT form.
This will always be one of the Xbox extension values (XG_TEXTURE_LAYOUT_SWIZZLE_MODE_*) that directly specifies a hardware swizzle mode.
  
### Return value

Type: bool
  
Returns true if successful; otherwise, returns false if the SwizzleMode input value is not valid.
 
## Requirements  
  
**Header:** xg_xs.h (inline method)
  
**Supported Platforms**: Xbox Series consoles  
  
## See also  
[xg_xs](../gc\reference\graphics\xg_xs/xg_xs_members.md)  

  
  

