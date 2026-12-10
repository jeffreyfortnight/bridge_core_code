---
author: sdgmiller
title: "XGComputeOptimalSwizzleMode (Xbox Series consoles)"
description: "Computes the bandwidth-optimal swizzle mode for the specified texture configuration."
kindex: XGComputeOptimalSwizzleMode
ms.author: xgdev
ms.topic: reference
edited: 00/00/0000
ms.date: '08/01/2022'
permissioned-type: secret
---

# XGComputeOptimalSwizzleMode (Xbox Series consoles)  

Computes the bandwidth-optimal swizzle mode for the specified texture configuration.   

This API is deprecated; please use [XGSuggestSwizzleMode](./xgsuggestswizzlemode.md) instead.

## Syntax  
  
```cpp
XG_SWIZZLE_MODE XGComputeOptimalSwizzleMode(  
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
  
### Parameters  
  
*ResourceDimension* &nbsp;&nbsp;\_In\_  
Type: [XG_RESOURCE_DIMENSION](../../xg__NR/enums/xg_resource_dimension.md)  
  
The dimension of the resource, such as XG_RESOURCE_DIMENSION_TEXTURE2D.

  
*Format* &nbsp;&nbsp;\_In\_  
Type: [XG_FORMAT](../../xg__NR/enums/xg_format.md)  
  
The resource data format.  
  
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
  
Flags that indicate how the buffer will be bound to the pipeline. A logically OR'd combination of [XG_BIND_FLAG](../../xg__NR/enums/xg_bind_flag.md) enumeration constants. 
  
*MiscFlags* &nbsp;&nbsp;\_In\_  
Type: UINT  
  
Miscellaneous flags for controlling this operation. A bitwise-OR'd combination of [XG_RESOURCE_MISC_FLAG](../../xg__NR/enums/xg_resource_misc_flag.md) enumeration constants, or 0 if unused.    
  
  
### Return value
Type: XG_SWIZZLE_MODE
  
The bandwidth-optimal swizzle mode.
  
## Requirements  
  
**Header:** xg_xs.h  
  
**Library:** xg_xs.lib  
**Supported Platforms**: Xbox Series consoles  
  
## See also  
[xg_xs](../gc\reference\graphics\xg_xs/xg_xs_members.md)  

  
  


