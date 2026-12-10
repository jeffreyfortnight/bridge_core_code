---
author: sdgmiller
title: "XGTextureAddressComputer::GetMipLevelOffsetBytes (Xbox One family)"
description: "Computes the offset (in bytes) of the specified mip level on the specified plane, from the base address of the resource."
ms.assetid: M:Windows.Xbox.NativeReference.XGTextureAddressComputer.GetMipLevelOffsetBytes(UINT32,UINT32)
kindex:
- GetMipLevelOffsetBytes method
- XGTextureAddressComputer--GetMipLevelOffsetBytes method
ms.author: mattlee
ms.topic: reference
edited: 07/06/2019
ms.date: '08/01/2022'
permissioned-type: secret
---

# XGTextureAddressComputer::GetMipLevelOffsetBytes (Xbox One family)  
  
Computes the offset (in bytes) of the specified mip level on the specified plane, from the base address of the resource.  
  
<a id="syntaxSection"></a>
  
## Syntax  
  
```cpp
UINT64 GetMipLevelOffsetBytes(
         UINT32 Plane,
         UINT32 MipLevel
)  
```
  
<a id="ID4EU"></a>
  
### Parameters  
  
*Plane* &nbsp;&nbsp;\_In\_  
Type: UINT32  

The plane.  
  
*MipLevel* &nbsp;&nbsp;\_In\_  
Type: UINT32  

The mip level.  
  
<a id="ID4E4"></a>
  
### Return value  
Type: UINT64  

The offset (in bytes) of the specified mip level on the specified plane.  
  
<a id="requirements"></a>
  
## Requirements  
  
**Header:** xg.h  
  
**Library:** xg_x.lib  
  
**Supported platforms:** Xbox One family  
  
<a id="ID4ETB"></a>
  
## See also  
[XGTextureAddressComputer](./xgtextureaddresscomputer_copyfromsubresource.md)  
[XG reference](../gc\reference\graphics\xg__NR/xg_members.md)  


