---
author: sdgmiller
title: "XGComputeOptimalDepthStencilTileModes (Xbox One family)"
description: "Computes the correct tile modes for the specified depth stencil configuration."
ms.assetid: M:Windows.Xbox.NativeReference.XGComputeOptimalDepthStencilTileModes(XG_FORMAT,UINT32,UINT32,UINT32,UINT32,BOOL,BOOL,BOOL,XG_TILE_MODE@,XG_TILE_MODE@)
kindex: XGComputeOptimalDepthStencilTileModes
ms.author: mattlee
ms.topic: reference
edited: 07/04/2019
ms.date: '08/01/2022'
permissioned-type: secret
---

# XGComputeOptimalDepthStencilTileModes (Xbox One family)  
  
Computes the correct tile modes for the specified depth stencil configuration.  
  
<a id="syntaxSection"></a>
  
## Syntax  
  
```cpp
VOID XGComputeOptimalDepthStencilTileModes(  
         XG_FORMAT Format,
         UINT32 Width,
         UINT32 Height,
         UINT32 DepthOrArraySize,
         UINT32 SampleCount,
         BOOL Compressed,
         BOOL TiledResource,
         BOOL TextureCompatible,
         XG_TILE_MODE *pDepthTileMode,
         XG_TILE_MODE *pStencilTileMode
)  
```
  
<a id="ID4EG"></a>
  
### Parameters  
  
*Format* &nbsp;&nbsp;\_In\_  
Type: [XG_FORMAT](../enums/xg_format.md)  

The format as an [XG_FORMAT](../enums/xg_format.md) enumeration constant.  
  
*Width* &nbsp;&nbsp;\_In\_  
Type: UINT32  

Width  
  
*Height* &nbsp;&nbsp;\_In\_  
Type: UINT32  

Height  
  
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

`TRUE` if a depth texture with this tile mode will be sampled as a texture in a compressed state on Xbox One X hardware. If this parameter is `TRUE`, stencil is not supported.  
  
*pDepthTileMode* &nbsp;&nbsp;\_Out\_  
Type: [XG_TILE_MODE*](../enums/xg_tile_mode.md)  

The depth tile mode as a pointer to an [XG_TILE_MODE](../enums/xg_tile_mode.md) enumeration constant.  
  
*pStencilTileMode* &nbsp;&nbsp;\_Out\_  
Type: [XG_TILE_MODE*](../enums/xg_tile_mode.md)  

The stencil tile mode as a pointer to an [XG_TILE_MODE](../enums/xg_tile_mode.md) enumeration constant.  
  
<a id="ID4EG"></a>
  
### Return value  
None.  
  
<a id="requirements"></a>
  
## Requirements  
  
**Header:** xg.h  
  
**Library:** xg_x.lib  
  
**Supported platforms:** Xbox One family  
  
## See also  
[XG reference](../gc\reference\graphics\xg__NR/xg_members.md)  

