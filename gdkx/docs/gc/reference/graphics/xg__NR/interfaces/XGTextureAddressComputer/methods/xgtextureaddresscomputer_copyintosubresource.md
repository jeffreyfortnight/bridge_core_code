---
author: sdgmiller
title: "XGTextureAddressComputer::CopyIntoSubresource (Xbox One family)"
description: "Copies the 2D or 3D linear input data into the specified subresource (mip + slice) of the resource by using **pTiledResourceBaseAddress** as the resource's base address."
ms.assetid: M:Windows.Xbox.NativeReference.XGTextureAddressComputer.CopyIntoSubresource(VOID@,UINT32,UINT32,VOID,UINT32,UINT32)
kindex:
- CopyIntoSubresource method
- XGTextureAddressComputer--CopyIntoSubresource method
ms.author: mattlee
ms.topic: reference
edited: 06/25/2019
ms.date: '08/01/2022'
permissioned-type: secret
---

# XGTextureAddressComputer::CopyIntoSubresource (Xbox One family)  
  
Copies the 2D or 3D linear input data into the specified subresource (mip + slice) of the resource by using *pTiledResourceBaseAddress* as the resource's base address.  
  
<a id="syntaxSection"></a>
  
## Syntax  
  
```cpp
HRESULT CopyIntoSubresource(
         VOID *pTiledResourceBaseAddress,
         UINT32 Plane,
         UINT32 Subresource,
         const VOID *pLinearData,
         UINT32 RowPitchBytes,
         UINT32 SlicePitchBytes
)  
```
  
<a id="ID4EX"></a>
  
### Parameters  
  
*pTiledResourceBaseAddress* &nbsp;&nbsp;\_Inout\_  
Type: VOID*  

The base address of the tiled resource, as a pointer to VOID. After this method returns, this location will contain a copy of the input data. For offline texture preparation, *pTiledResourceBaseAddress* does not need to be aligned properly.  
  
*Plane* &nbsp;&nbsp;\_In\_  
Type: UINT32  

The plane.  
  
*Subresource* &nbsp;&nbsp;\_In\_  
Type: UINT32  

The subresource.  
  
*pLinearData* &nbsp;&nbsp;\_In\_  
Type: VOID*  

The linear data to copy.  
  
*RowPitchBytes* &nbsp;&nbsp;\_In\_  
Type: UINT32  

The row pitch, in bytes.  
  
*SlicePitchBytes* &nbsp;&nbsp;\_In\_  
Type: UINT32  

The slice pitch, in bytes.  
  
<a id="ID4EAB"></a>
  
### Return value  
Type: [HRESULT](https://learn.microsoft.com/openspecs/windows_protocols/ms-erref/0642cb2f-2075-4469-918c-4441e69c548a)  
  
Returns **S_OK** if successful; otherwise, returns an error code. For a list of error codes, see [Error Codes](https://learn.microsoft.com/gaming/gdk/_content/gc/reference/errorcodes).  
  
<a id="requirements"></a>
  
## Requirements  
  
**Header:** xg.h  
  
**Library:** xg_x.lib  
  
**Supported platforms:** Xbox One family  
  
<a id="ID4ERC"></a>
  
## See also  
[XGTextureAddressComputer](./xgtextureaddresscomputer_copyfromsubresource.md)  
[XG reference](../gc\reference\graphics\xg__NR/xg_members.md)  


