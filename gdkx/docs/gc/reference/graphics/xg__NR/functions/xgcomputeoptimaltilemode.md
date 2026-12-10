---
author: sdgmiller
title: "XGComputeOptimalTileMode (Xbox One family)"
description: "Computes the bandwidth-optimal tile mode for the specified texture configuration."
ms.assetid: M:Windows.Xbox.NativeReference.XGComputeOptimalTileMode(XG_RESOURCE_DIMENSION,XG_FORMAT,UINT32,UINT32,UINT32,UINT32,UINT,UINT)
kindex: XGComputeOptimalTileMode
ms.author: mattlee
ms.topic: reference
edited: 07/04/2019
ms.date: '08/01/2022'
permissioned-type: secret
---

# XGComputeOptimalTileMode (Xbox One family)  
  
Computes the bandwidth-optimal tile mode for the specified texture configuration.  
  
<a id="syntaxSection"></a>
  
## Syntax  
  
```cpp
XG_TILE_MODE XGComputeOptimalTileMode(
         XG_RESOURCE_DIMENSION ResourceDimension,
         XG_FORMAT Format,
         UINT32 Width,
         UINT32 Height,
         UINT32 DepthOrArraySize,
         UINT32 SampleCount,
         UINT BindFlags,
         UINT MiscFlags= 0  
)  
```
  
<a id="ID4EU"></a>
  
### Parameters  
  
*ResourceDimension* &nbsp;&nbsp;\_In\_  
Type: [XG_RESOURCE_DIMENSION](../enums/xg_resource_dimension.md)  

The dimension of the resource, such as XG_RESOURCE_DIMENSION_TEXTURE2D, as a pointer to an [XG_RESOURCE_DIMENSION](../enums/xg_resource_dimension.md) enumeration.  
  
*Format* &nbsp;&nbsp;\_In\_  
Type: [XG_FORMAT](../enums/xg_format.md)  

The resource data format as a pointer to an [XG_FORMAT](../enums/xg_format.md) enumeration.  
  
*Width* &nbsp;&nbsp;\_In\_  
Type: UINT32  

The width of the texture, in pixels.
  
*Height* &nbsp;&nbsp;\_In\_  
Type: UINT32  

The height of the texture, in pixels.
  
*DepthOrArraySize* &nbsp;&nbsp;\_In\_  
Type: UINT32  

The depth or array size.  
  
*SampleCount* &nbsp;&nbsp;\_In\_  
Type: UINT32  

The number of samples.  
  
*BindFlags* &nbsp;&nbsp;\_In\_  
Type: UINT  

Flags that indicate how the buffer will be bound to the pipeline. A logically OR'd combination of [XG_BIND_FLAG](../enums/xg_bind_flag.md) enumeration constants.  
  
*MiscFlags* &nbsp;&nbsp;\_In\_  
Type: UINT  

Miscellaneous flags for controlling this operation. A bitwise-OR'd combination of [XG_RESOURCE_MISC_FLAG](../enums/xg_resource_misc_flag.md) enumeration constants, or 0 if unused.  
  
<a id="ID4E3"></a>
  
### Return value  
Type: XG_TILE_MODE  

The bandwidth-optimal tile mode as a pointer to an [XG_TILE_MODE](../enums/xg_tile_mode.md) enumeration.  
  
<a id="requirements"></a>
  
## Requirements  
  
**Header:** xg.h  
  
**Library:** xg_x.lib  
  
**Supported platforms:** Xbox One family  
  
## See also  
[XG reference](../gc\reference\graphics\xg__NR/xg_members.md)  

