---
author: sdgmiller
title: "XGTextureAddressComputer::CopyFromSubresource (Xbox Series consoles)"
description: "Copies the 2D or 3D data from the specified subresource (mip + slice) of the resource to a linear destination."
kindex: XGTextureAddressComputer::CopyFromSubresource
ms.author: xgdev
ms.topic: reference
edited: 00/00/0000
ms.date: '08/01/2022'
permissioned-type: secret
---

# XGTextureAddressComputer::CopyFromSubresource (Xbox Series consoles)  

Copies the 2D or 3D data from the specified subresource (mip + slice) of the resource to a linear destination. 

## Syntax  
  
```cpp
HRESULT CopyFromSubresource(  
         VOID* pLinearData,  
         UINT32 Plane,  
         UINT32 Subresource,  
         UINT32 Sample,  
         const VOID* pTiledResourceBaseAddress,  
         UINT32 RowPitchBytes,  
         UINT32 SlicePitchBytes  
)  
```  
  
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
  
*Sample* &nbsp;&nbsp;\_In\_  
Type: UINT32  
  
The sample index to copy from.   
  
*pTiledResourceBaseAddress* &nbsp;&nbsp;\_In\_  
Type: VOID*  
  
The base address of the tiled resource to copy from, as a pointer to VOID. For offline texture preparation, *pTiledResourceBaseAddress* does not need to be aligned properly.     
  
*RowPitchBytes* &nbsp;&nbsp;\_In\_  
Type: UINT32  
  
The destination linear row pitch, in bytes.     
  
*SlicePitchBytes* &nbsp;&nbsp;\_In\_  
Type: UINT32  
  
The destination linear slice pitch, in bytes.     
  
  
### Return value  
Type: HRESULT
  
Returns S_OK if successful; otherwise, returns an error code. For a list of error codes, see [Direct3D 12 return codes](https://learn.microsoft.com/windows/win32/direct3d12/d3d12-graphics-reference-returnvalues).    
  
## Remarks  

This method copies the 2D or 3D linear input data from the specified subresource (mip + slice) of the resource by using *pTiledResourceBaseAddress* as the resource's base address. For offline texture preparation, *pTiledResourceBaseAddress* does not need to be aligned properly.  
<a id="requirements"></a>
  
## Requirements  
  
**Header:** xg_xs.h  
  
**Library:** xg_xs.lib  
**Supported Platforms**: Xbox Series consoles  
  
## See also  
[XGTextureAddressComputer](../gc\reference\graphics\xg_xs\interfaces\XGTextureAddressComputer/xgtextureaddresscomputer_xs.md)

  
  

