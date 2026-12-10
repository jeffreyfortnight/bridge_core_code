---
author: sdgmiller
title: "XGTextureAddressComputer::GetTexelElementOffsetBytes (Xbox One family)"
description: "Computes the offset (in bytes) of the specified texel element, from the base address of the resource."
ms.assetid: M:Windows.Xbox.NativeReference.XGTextureAddressComputer.GetTexelElementOffsetBytes(UINT32,UINT32,UINT64,UINT32,UINT32,UINT32)
kindex:
- GetTexelElementOffsetBytes method
- XGTextureAddressComputer--GetTexelElementOffsetBytes method
ms.author: mattlee
ms.topic: reference
edited: 07/06/2019
ms.date: '08/01/2022'
permissioned-type: secret
---

# XGTextureAddressComputer::GetTexelElementOffsetBytes (Xbox One family)  
  
Computes the offset (in bytes) of the specified texel element, from the base address of the resource.  
  
<a id="syntaxSection"></a>
  
## Syntax  
  
```cpp
UINT64 GetTexelElementOffsetBytes(
         UINT32 Plane,
         UINT32 MipLevel,
         UINT64 X,
         UINT32 Y,
         UINT32 ZOrSlice,
         UINT32 Sample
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
  
*X* &nbsp;&nbsp;\_In\_  
Type: UINT64  

The x-coordinate of the texel element.  
  
*Y* &nbsp;&nbsp;\_In\_  
Type: UINT32  

The y-coordinate of the texel element.  
  
*ZOrSlice* &nbsp;&nbsp;\_In\_  
Type: UINT32  

The Z OR slice.  
  
*Sample* &nbsp;&nbsp;\_In\_  
Type: UINT32  

The index, usually zero, of the sample to start copying from. This function returns an error if this parameter is greater than or equal to the sample count.  
  
<a id="ID4E4"></a>
  
### Return value  
Type: UINT64  
  
If the call is successful, the return value is the offset (in bytes) of the specified texel element, from the base address of the resource.  
  
Any one of the following cases will cause an error and the value of -1 (0xffffffffffffffff, the max value of UINT64) to be returned:  
  
  * The plane parameter is greater than or equal to the plane count computed by the texture computer.  
  * The sample count is greater than or equal to the number of samples computed by the texture computer.   
  * The plane usage flag computed by the texture computer is XG_PLANE_USAGE_COLOR_MASK, XG_PLANE_USAGE_FRAGMENT_MASK, XG_PLANE_USAGE_HTILE, or XG_PLANE_USAGE_UNUSED.  
  
<a id="requirements"></a>
  
## Requirements  
  
**Header:** xg.h  
  
**Library:** xg_x.lib  
  
**Supported platforms:** Xbox One family  
  
<a id="ID4EVC"></a>
  
## See also  
[XGTextureAddressComputer](./xgtextureaddresscomputer_copyfromsubresource.md)  
[XG reference](../gc\reference\graphics\xg__NR/xg_members.md)  


