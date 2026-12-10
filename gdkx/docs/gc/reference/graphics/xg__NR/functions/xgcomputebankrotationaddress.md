---
author: sdgmiller
title: "XGComputeBankRotationAddress (Xbox One family)"
description: "Computes a bank-rotated address for a 2D tiled surface."
ms.assetid: M:Windows.Xbox.NativeReference.XGComputeBankRotationAddress(XG_GPU_VIRTUAL_ADDRESS,XG_RESOURCE_LAYOUT*,UINT32,UINT32,UINT32,XG_GPU_VIRTUAL_ADDRESS*)
kindex:
- XGComputeBankRotationAddress
- Bank Rotation
ms.author: mattlee
ms.topic: reference
edited: 06/29/2019
ms.date: '08/01/2022'
permissioned-type: secret
---

# XGComputeBankRotationAddress (Xbox One family)  
  
Computes a bank-rotated address for a 2D tiled surface.  
  
<a id="syntaxSection"></a>
  
## Syntax  
  
```cpp
bool XGComputeBankRotationAddress(
         XG_GPU_VIRTUAL_ADDRESS BaseAddress,
         const XG_RESOURCE_LAYOUT* pLayout,
         UINT32 PlaneIndex,
         UINT32 MipLevelIndex,
         UINT32 BankRotationIndex,
         XG_GPU_VIRTUAL_ADDRESS* pBankRotatedBaseAddress
)  
```
  
<a id="ID4EG"></a>
  
### Parameters  
  
*BaseAddress* &nbsp;&nbsp;\_In\_  
Type: XG_GPU_VIRTUAL_ADDRESS  

The non-rotated base address of the 2D tiled texture to be rotated.  
  
*pLayout* &nbsp;&nbsp;\_In\_  
Type: [XG_RESOURCE_LAYOUT*](../structs/xg_resource_layout.md)  

The XG resource layout computed by the XG library by using functions such as [XGComputeTexture2DLayout](./xgcomputetexture2dlayout.md) and [XGTextureAddressComputer::GetResourceLayout](../interfaces/XGTextureAddressComputer/methods/xgtextureaddresscomputer_getresourcelayout.md).  
  
*PlaneIndex* &nbsp;&nbsp;\_In\_  
Type: UINT32  

The plane index of the surface to be rotated. This is typically the plane with the **XG_PLANE_USAGE_DEFAULT** plane usage.  
  
*MipLevelIndex* &nbsp;&nbsp;\_In\_  
Type: UINT32  

The mip level against which bank rotation is to be computed.  
  
*BankRotationIndex* &nbsp;&nbsp;\_In\_  
Type: UINT32  

A numeric value that specifies the amount of bank rotation to be applied. The bank rotation index can be an arbitrary value. The rotation offset will be clamped to the bank rotation address mask associated with the selected mip level.  
  
*pBankRotatedBaseAddress* &nbsp;&nbsp;\_Out\_  
Type: XG_GPU_VIRTUAL_ADDRESS *  

The computed bank-rotated base address of the texture. It consists of the input base address with the bank rotation bits added in.  
  
<a id="ID4EO"></a>
  
### Return value  
Type: bool  
  
Returns **true** if the function succeeds. Returns **false** if the input parameters are invalid or if bank rotation is not supported on the selected mip level.  
  
<a id="remarks"></a>
  
## Remarks  
  
The bank rotation index can be an arbitrary value. The rotation offset will be clamped to the bank rotation address mask associated with the selected mip level.  
  
The source code to this function is inline and can be found in xg.h.  
  
<a id="requirements"></a>
  
## Requirements  
  
**Header:** xg.h  
  
**Library:** xg_x.lib  
  
**Supported platforms:** Xbox One family  
  
## See also  
[XG reference](../gc\reference\graphics\xg__NR/xg_members.md)  


