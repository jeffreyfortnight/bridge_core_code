---
author: sdgmiller
title: "XGTextureAddressComputer::GetTexelElementOffsetBytes (Xbox Series consoles)"
description: "Computes the offset (in bytes) of the specified texel element, from the base address of the resource."
kindex: XGTextureAddressComputer::GetTexelElementOffsetBytes
ms.author: xgdev
ms.topic: reference
edited: 00/00/0000
ms.date: '08/01/2022'
permissioned-type: secret
---

# XGTextureAddressComputer::GetTexelElementOffsetBytes (Xbox Series consoles)  

Computes the offset (in bytes) of the specified texel element, from the base address of the resource.    

## Syntax  
  
```cpp
UINT64 GetTexelElementOffsetBytes(  
         UINT32 Plane,  
         UINT32 MipLevel,  
         UINT64 X,  
         UINT32 Y,  
         UINT32 ZOrSlice,  
         UINT32 Sample,  
         UINT32* pBitPosition  
)  
```  
  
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
  
The Z OR slice coordinate of the texel element. 
  
*Sample* &nbsp;&nbsp;\_In\_  
Type: UINT32  
  
The index, usually zero, of the sample to start copying from. This function returns an error if this parameter is greater than or equal to the sample count.   
  
*pBitPosition* &nbsp;&nbsp;\_Out\_opt\_  
Type: UINT32*  
  
The bit position of the output texel address, in the case of a sub-byte offset.   
  
### Return value  
Type: UINT64
  
If the call is successful, the return value is the offset (in bytes) of the specified texel element, from the base address of the resource.  
  
Any one of the following cases will cause an error and the value of -1 (0xffffffffffffffff, the max value of UINT64) to be returned:  
  
  * The plane parameter is greater than or equal to the plane count computed by the texture computer.  
  * The sample count is greater than or equal to the number of samples computed by the texture computer.   
  
## Requirements  
  
**Header:** xg_xs.h  
  
**Library:** xg_xs.lib  
**Supported Platforms**: Xbox Series consoles   
  
## See also  
[XGTextureAddressComputer](../gc\reference\graphics\xg_xs\interfaces\XGTextureAddressComputer/xgtextureaddresscomputer_xs.md)

  
  

