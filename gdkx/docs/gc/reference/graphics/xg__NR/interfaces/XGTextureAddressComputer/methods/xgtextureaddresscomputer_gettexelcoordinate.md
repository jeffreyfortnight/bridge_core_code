---
author: sdgmiller
title: "XGTextureAddressComputer::GetTexelCoordinate (Xbox One family)"
description: "Computes the texel element coordinate of the specified offset to the base address of the resource."
ms.assetid: M:Windows.Xbox.NativeReference.XGTextureAddressComputer.GetTexelCoordinate(UINT64,UINT32@,UINT32@,UINT64@,UINT32@,UINT32@,UINT32@)
kindex:
- GetTexelCoordinate method
- XGTextureAddressComputer--GetTexelCoordinate method
ms.author: mattlee
ms.topic: reference
edited: 07/06/2019
ms.date: '08/01/2022'
permissioned-type: secret
---

# XGTextureAddressComputer::GetTexelCoordinate (Xbox One family)  
  
Computes the texel element coordinate of the specified offset to the base address of the resource.  
  
<a id="syntaxSection"></a>
  
## Syntax  
  
```cpp
HRESULT GetTexelCoordinate(
         UINT64 Offset,
         UINT32 *Plane,
         UINT32 *MipLevel,
         UINT64 *X,
         UINT32 *Y,
         UINT32 *ZOrSlice,
         UINT32 *Sample
)  
```
  
<a id="ID4EG"></a>
  
### Parameters  
  
*Offset* &nbsp;&nbsp;\_In\_  
Type: UINT64  

The offset of the texel from the base address.  
  
*Plane* &nbsp;&nbsp;\_Out\_opt\_  
Type: UINT32*  

The plane of the texel.  
  
*MipLevel* &nbsp;&nbsp;\_Out\_opt\_  
Type: UINT32*  

The mip level of the texel.  
  
*X* &nbsp;&nbsp;\_Out\_opt\_  
Type: UINT64*  

The x-coordinate of the texel.  
  
*Y* &nbsp;&nbsp;\_Out\_opt\_  
Type: UINT32*  

The y-coordinate of the texel.  
  
*ZOrSlice* &nbsp;&nbsp;\_Out\_opt\_  
Type: UINT32*  

The Z or slice of the texel.  
  
*Sample* &nbsp;&nbsp;\_Out\_opt\_  
Type: UINT32*  

The sample index of the texel.  
  
<a id="ID4EP"></a>
  
### Return value  
Type: [HRESULT](https://learn.microsoft.com/openspecs/windows_protocols/ms-erref/0642cb2f-2075-4469-918c-4441e69c548a)  
  
Returns **S_OK** if successful; otherwise, returns an error code. For a list of error codes, see [Error Codes](https://learn.microsoft.com/gaming/gdk/_content/gc/reference/errorcodes). If the function fails because the offset is not within the memory range of the resource, the return value is set to **E_INVALIDARG**.  
  
<a id="requirements"></a>
  
## Requirements  
  
**Header:** xg.h  
  
**Library:** xg_x.lib  
  
**Supported platforms:** Xbox One family  
  
<a id="ID4EKC"></a>
  
## See also  
[XGTextureAddressComputer](./xgtextureaddresscomputer_copyfromsubresource.md)  
[XG reference](../gc\reference\graphics\xg__NR/xg_members.md)  


