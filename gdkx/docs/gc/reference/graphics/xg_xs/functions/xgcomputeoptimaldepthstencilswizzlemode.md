---
author: sdgmiller
title: "XGComputeOptimalDepthStencilSwizzleMode (Xbox Series consoles)"
description: "Computes the correct swizzle mode for the specified depth stencil configuration."
kindex: XGComputeOptimalDepthStencilSwizzleMode
ms.author: xgdev
ms.topic: reference
edited: 00/00/0000
ms.date: '08/01/2022'
permissioned-type: secret
---

# XGComputeOptimalDepthStencilSwizzleMode (Xbox Series consoles)  

Computes the correct swizzle mode for the specified depth stencil configuration. 

This API is deprecated; please use [XGSuggestSwizzleMode](./xgsuggestswizzlemode.md) instead.

## Syntax  
  
```cpp
VOID XGComputeOptimalDepthStencilSwizzleMode(  
         XG_FORMAT Format,  
         UINT32 Width,  
         UINT32 Height,  
         UINT32 DepthOrArraySize,  
         UINT32 SampleCount,  
         BOOL Compressed,  
         BOOL TiledResource,  
         BOOL TextureCompatible,  
         XG_SWIZZLE_MODE* pDepthSwizzleMode  
)  
```  
  
### Parameters  
  
*Format* &nbsp;&nbsp;\_In\_  
Type: [XG_FORMAT](../../xg__NR/enums/xg_format.md)  
  
The format as an [XG_FORMAT](../../xg__NR/enums/xg_format.md) enumeration constant.  
  
*Width* &nbsp;&nbsp;\_In\_  
Type: UINT32  
  
Width in pixels.
  
*Height* &nbsp;&nbsp;\_In\_  
Type: UINT32  
  
Height in pixels.
  
*DepthOrArraySize* &nbsp;&nbsp;\_In\_  
Type: UINT32  
  
The depth or array size.  
  
*SampleCount* &nbsp;&nbsp;\_In\_  
Type: UINT32  
  
The number of samples to use.  

*Compressed* &nbsp;&nbsp;\_In\_  
Type: BOOL  
  
Parameter is unused; pass `TRUE` in all cases.  
  
*TiledResource* &nbsp;&nbsp;\_In\_  
Type: BOOL  
  
`TRUE` if a depth texture with this tile mode will be used with Direct3D Tiled Resources functionality, also known as partially resident textures. If this parameter is `TRUE`, stencil is not supported.  
  
*TextureCompatible* &nbsp;&nbsp;\_In\_  
Type: BOOL  
  
`TRUE` if a depth texture with this swizzle mode will be sampled as a texture in a compressed state. If this parameter is `TRUE`, stencil is not supported.  
  
*pDepthSwizzleMode* &nbsp;&nbsp;\_Out\_  
Type: [XG_SWIZZLE_MODE](../enums/xg_swizzle_mode.md)  
  
The output depth swizzle mode as a pointer to an [XG_SWIZZLE_MODE](../enums/xg_swizzle_mode.md) enumeration constant.  
  
  
### Return value

None.
  
## Remarks  
  
This function will always output XG_SWIZZLE_MODE_64KB_Z_X, as that is the only supported depth swizzle mode on Xbox Series X&#124;S hardware.
  
## Requirements  
  
**Header:** xg_xs.h  
  
**Library:** xg_xs.lib  
**Supported Platforms**: Xbox Series consoles  
  
## See also  
[xg_xs](../gc\reference\graphics\xg_xs/xg_xs_members.md)  

  
  


