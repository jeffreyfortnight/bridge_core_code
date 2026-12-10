---
author: sdgmiller
title: "XGValidateDepthStencilTileMode (Xbox One family)"
description: "Checks whether the specified tile mode is valid for the depth stencil format and sample count."
kindex: XGValidateDepthStencilTileMode
ms.author: mattlee
ms.topic: reference
edited: 06/25/2019
ms.date: '08/01/2022'
permissioned-type: secret
---

# XGValidateDepthStencilTileMode (Xbox One family)  
  
Checks whether the specified tile mode is valid for the depth stencil format and sample count.  
  
## Syntax  
  
```cpp
HRESULT XGValidateDepthStencilTileMode(  
         XG_FORMAT Format,  
         UINT32 SampleCount,  
         XG_TILE_MODE TileMode  
)  
```  
  
### Parameters  
  
*Format* &nbsp;&nbsp;\_In\_  
Type: [XG_FORMAT](../enums/xg_format.md)  
  
The depth stencil format against which the tile mode is to be checked.  
  
*SampleCount* &nbsp;&nbsp;\_In\_  
Type: UINT32  
  
The sample count against which the tile mode is to be checked.  
  
*TileMode* &nbsp;&nbsp;\_In\_  
Type: [XG_TILE_MODE](../enums/xg_tile_mode.md)  
  
The tile mode to verify.  
  
### Return value  
Type: [HRESULT](https://learn.microsoft.com/openspecs/windows_protocols/ms-erref/0642cb2f-2075-4469-918c-4441e69c548a)  
  
Returns **S_OK** if the specified tile mode is valid for the depth stencil format and sample count; otherwise, returns an error code. For a list of error codes, see [Error Codes](https://learn.microsoft.com/gaming/gdk/_content/gc/reference/errorcodes). Possible error code values include the following.  
  
| Return code | Description |  
| ----- | ----- |  
| **E_FAIL** | The specified tile mode is not valid for the specified depth stencil format and sample count. |  
| **E_INVALIDARG** | The depth stencil format is not set to a valid depth format, or the specified tile mode is not appropriate for use as a depth buffer in any circumstances. |  
  
<a id="requirements"></a>
  
## Requirements  
  
**Header:** xg.h  
  
**Library:** xg_x.lib  
  
**Supported platforms:** Xbox One family  
  
## See also  
[XG reference](../gc\reference\graphics\xg__NR/xg_members.md)  

