---
author: sdgmiller
title: "XGTextureAddressComputer (Xbox Series consoles)"
description: "Holds a computed texture layout for a specified texture resource. Also holds the additional state that allows the user to perform texture element swizzling."
kindex: XGTextureAddressComputer
ms.author: xgdev
ms.topic: reference
edited: 00/00/0000
ms.date: '08/01/2022'
permissioned-type: secret
---

# XGTextureAddressComputer (Xbox Series consoles)  

Holds a computed texture layout for a specified texture resource. Also holds the additional state that allows the user to perform texture element swizzling.    

## Syntax  
  
```cpp  
class XGTextureAddressComputer  
```  
  
  
## Methods  
  
| Method | Description |  
| --- | --- |  
| [XGTextureAddressComputer::CopyFromSubresource](./methods/xgtextureaddresscomputer_copyfromsubresource_xs.md) | Copies the 2D or 3D data from the specified subresource (mip + slice) of the resource to a linear destination. |  
| [XGTextureAddressComputer::GetTexelElementOffsetBytes](./methods/xgtextureaddresscomputer_gettexelelementoffsetbytes_xs.md) | Computes the offset (in bytes) of the specified texel element, from the base address of the resource. |  
  
  
## Remarks  
  
The class is reference-counted and will delete itself when its reference count reaches zero.  

## Requirements  
  
**Header:** xg_xs.h  
**Supported Platforms**: Xbox Series consoles  
  
## See also  
[Texture layouts and tiling for Xbox Series X&#124;S](https://learn.microsoft.com/gaming/gdk/_content/gc/graphics/scarlett-tex-layouts)

[xg_xs](../gc\reference\graphics\xg_xs/xg_xs_members.md)  

  
  
  


