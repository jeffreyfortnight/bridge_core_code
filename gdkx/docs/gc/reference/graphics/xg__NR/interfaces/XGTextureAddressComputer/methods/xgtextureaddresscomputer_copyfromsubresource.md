---
author: sdgmiller
title: "XGTextureAddressComputer::CopyFromSubresource (Xbox One family)"
description: "Copies the 2D or 3D data from the specified subresource (mip + slice) of the resource to a linear destination."
ms.assetid: M:Windows.Xbox.NativeReference.XGTextureAddressComputer.CopyFromSubresource(VOID@,UINT32,UINT32,VOID,UINT32,UINT32)
kindex:
- CopyFromSubresource method
- XGTextureAddressComputer--CopyFromSubresource method
ms.author: mattlee
ms.topic: reference
edited: 06/25/2019
ms.date: '08/01/2022'
permissioned-type: secret
---

# XGTextureAddressComputer::CopyFromSubresource (Xbox One family)  
  
Copies the 2D or 3D data from the specified subresource (mip + slice) of the resource to a linear destination. 
  
<a id="syntaxSection"></a>
  
## Syntax  
  
```cpp
HRESULT CopyFromSubresource(
         VOID *pLinearData,
         UINT32 Plane,
         UINT32 Subresource,
         const VOID *pTiledResourceBaseAddress,
         UINT32 RowPitchBytes,
         UINT32 SlicePitchBytes
)  
```
  
<a id="ID4EG"></a>
  
### Parameters  
  
*pLinearData* &nbsp;&nbsp;\_Inout\_  
Type: VOID*  

The location to copy the data into.  
  
*Plane* &nbsp;&nbsp;\_In\_  
Type: UINT32  

The plane.  
  
*Subresource* &nbsp;&nbsp;\_In\_  
Type: UINT32  

The subresource to copy from.  
  
*pTiledResourceBaseAddress* &nbsp;&nbsp;\_In\_  
Type: VOID*  

The base address of the tiled resource to copy from, as a pointer to VOID. For offline texture preparation, *pTiledResourceBaseAddress* does not need to be aligned properly.  
  
*RowPitchBytes* &nbsp;&nbsp;\_In\_  
Type: UINT32  

The row pitch, in bytes.  
  
*SlicePitchBytes* &nbsp;&nbsp;\_In\_  
Type: UINT32  

The slice pitch, in bytes.  
  
<a id="ID4EP"></a>
  
### Return value  
Type: [HRESULT](https://learn.microsoft.com/openspecs/windows_protocols/ms-erref/0642cb2f-2075-4469-918c-4441e69c548a)  
  
Returns **S_OK** if successful; otherwise, returns an error code. For a list of error codes, see [Error Codes](https://learn.microsoft.com/gaming/gdk/_content/gc/reference/errorcodes).  
  
<a id="remarks"></a>
  
## Remarks  
This method copies the 2D or 3D linear input data from the specified subresource (mip + slice) of the resource by using *pTiledResourceBaseAddress* as the resource's base address. For offline texture preparation, *pTiledResourceBaseAddress* does not need to be aligned properly.  
<a id="requirements"></a>
  
## Requirements  
  
**Header:** xg.h  
  
**Library:** xg_x.lib  
  
**Supported platforms:** Xbox One family  
  
<a id="ID4EHC"></a>
  
## See also  
[XGTextureAddressComputer](./xgtextureaddresscomputer_copyfromsubresource.md)  
[XG reference](../gc\reference\graphics\xg__NR/xg_members.md)  


