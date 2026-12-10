---
author: sdgmiller
title: "XG_DESCRIPTOR_TEXTURE_VIEW (Xbox One family)"
description: "Represents a native binding descriptor for a texture."
ms.assetid: T:Windows.Xbox.NativeReference.XG_DESCRIPTOR_TEXTURE_VIEW
kindex: XG_DESCRIPTOR_TEXTURE_VIEW structure
ms.author: mattlee
ms.topic: reference
edited: 07/17/2019
ms.date: '08/01/2022'
permissioned-type: secret
---

# XG_DESCRIPTOR_TEXTURE_VIEW (Xbox One family)  
  
Represents a native binding descriptor for a texture.  
  
<a id="syntaxSection"></a>
  
## Syntax
  
```cpp
typedef struct XG_DESCRIPTOR_TEXTURE_VIEW {
    UINT32 Dword[8];
} XG_DESCRIPTOR_TEXTURE_VIEW  
```
  
<a id="membersSection"></a>
  
### Members
  
*Dword*  
Type: UINT32[8]  
  
The descriptor, as an array of 32-bit unsigned integers.  
  
<a id="remarksSection"></a>
  
## Remarks
  
This structure represents a native binding view descriptor for a texture. You can use the [XGTextureAddressComputer::GetTextureViewDescriptor](../interfaces/XGTextureAddressComputer/methods/xgtextureaddresscomputer_gettextureviewdescriptor.md) method to create a texture view descriptor from an existing texture computer instance, or you can create a new texture computer instance from a texture view descriptor by invoking the [XGCreateTextureComputerFromDescriptor](../functions/xgcreatetexturecomputerfromdescriptor.md) function. For more information about using texture computers, see [Texture layouts and tiling for Xbox Series X&#124;S](https://learn.microsoft.com/gaming/gdk/_content/gc/graphics/scarlett-tex-layouts).  
  
<a id="requirementsSection"></a>
  
## Requirements
  
**Header:** xg.h  
  
**Supported platforms:** Xbox One family  
  
<a id="seealsoSection"></a>
  
## See also
  
[Native resource management for Xbox One](https://learn.microsoft.com/gaming/gdk/_content/gc/graphics/directx/native-resource-management)  
[XG reference](../gc\reference\graphics\xg__NR/xg_members.md)  
  

