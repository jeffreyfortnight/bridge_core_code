---
author: mattlee
title: "XGConvertExtensionTextureLayoutToSwizzleMode (Xbox Series consoles)"
description: "Converts an Xbox extension XG_TEXTURE_LAYOUT value to the equivalent XG_SWIZZLE_MODE value."
kindex: XGConvertExtensionTextureLayoutToSwizzleMode
ms.author: xgdev
ms.topic: reference
edited: 00/00/0000
ms.date: '08/01/2022'
permissioned-type: secret
---

# XGConvertExtensionTextureLayoutToSwizzleMode (Xbox Series consoles)  

Converts an Xbox extension XG_TEXTURE_LAYOUT value to the equivalent XG_SWIZZLE_MODE value.

## Syntax  
  
```cpp
bool XGConvertExtensionTextureLayoutToSwizzleMode(
    XG_TEXTURE_LAYOUT TextureLayout, 
    XG_SWIZZLE_MODE* pSwizzleMode
)
```  
  
### Parameters  
  
*TextureLayout* &nbsp;&nbsp;\_In\_  
Type: [XG_TEXTURE_LAYOUT](../../xg__NR/enums/xg_texture_layout.md)*
  
The swizzle mode, in XG_TEXTURE_LAYOUT form.
This must always be one of the Xbox extension values (XG_TEXTURE_LAYOUT_SWIZZLE_MODE_*) that directly specifies a hardware swizzle mode.
  
*pSwizzleMode* &nbsp;&nbsp;\_Out\_  
Type: const [XG_SWIZZLE_MODE](../enums/xg_swizzle_mode.md)*
  
The output swizzle mode value.
  
### Return value

Type: bool
  
Returns true if successful; otherwise, returns false if the TextureLayout input value is not one of the Xbox extension texture layout values.
 
## Requirements  
  
**Header:** xg_xs.h (inline method)
  
**Supported Platforms**: Xbox Series consoles  
  
## See also  
[xg_xs](../gc\reference\graphics\xg_xs/xg_xs_members.md)  

  
  

