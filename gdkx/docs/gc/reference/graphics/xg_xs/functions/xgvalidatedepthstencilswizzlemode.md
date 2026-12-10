---
author: sdgmiller
title: "XGValidateDepthStencilSwizzleMode (Xbox Series consoles)"
description: "Checks whether the specified swizzle mode is valid for the depth stencil format and sample count."
kindex: XGValidateDepthStencilSwizzleMode
ms.author: xgdev
ms.topic: reference
edited: 00/00/0000
ms.date: '08/01/2022'
permissioned-type: secret
---

# XGValidateDepthStencilSwizzleMode (Xbox Series consoles)  

Checks whether the specified swizzle mode is valid for the depth stencil format and sample count. 

## Syntax  
  
```cpp
HRESULT XGValidateDepthStencilSwizzleMode(  
         XG_FORMAT Format,  
         UINT32 SampleCount,  
         XG_SWIZZLE_MODE SwizzleMode  
)  
```  
  
### Parameters  
  
*Format* &nbsp;&nbsp;\_In\_  
Type: [XG_FORMAT](../../xg__NR/enums/xg_format.md)  
  
The depth stencil format against which the tile mode is to be checked.     
  
*SampleCount* &nbsp;&nbsp;\_In\_  
Type: UINT32  
  
The sample count against which the tile mode is to be checked.    
  
*SwizzleMode* &nbsp;&nbsp;\_In\_  
Type: [XG_SWIZZLE_MODE](../enums/xg_swizzle_mode.md)  
  
The swizzle mode to verify.     
  
  
### Return value
Type: HRESULT
  
Returns **S_OK** if the specified tile mode is valid for the depth stencil format and sample count; otherwise, returns an error code. For a list of error codes, see [Error Codes](https://learn.microsoft.com/gaming/gdk/_content/gc/reference/errorcodes). Possible error code values include the following.  
  
| Return code | Description |  
| ----- | ----- |  
| **E_FAIL** | The specified tile mode is not valid for the specified depth stencil format and sample count. |  
| **E_INVALIDARG** | The depth stencil format is not set to a valid depth format, or the specified tile mode is not appropriate for use as a depth buffer in any circumstances. |     
  
## Requirements  
  
**Header:** xg_xs.h  
  
**Library:** xg_xs.lib  
**Supported Platforms**: Xbox Series consoles  
  
## See also  
[xg_xs](../gc\reference\graphics\xg_xs/xg_xs_members.md)  

  
  

