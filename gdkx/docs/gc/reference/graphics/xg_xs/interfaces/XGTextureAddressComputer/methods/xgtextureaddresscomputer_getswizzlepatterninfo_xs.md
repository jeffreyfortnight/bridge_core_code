---
author: mstrgram
title: XGTextureAddressComputer::GetSwizzlePatternInfo (Xbox Series consoles)
description: Obtains swizzle pattern information for a hardware texture layout.
kindex: XGTextureAddressComputer::GetSwizzlePatternInfo
ms.author: xgdev
ms.topic: reference
edited: 00/00/0000
ms.date: 11/21/2023
permissioned-type: secret
---

# XGTextureAddressComputer::GetSwizzlePatternInfo

Obtains swizzle pattern information for a hardware texture layout.

## Syntax  
  
```cpp
HRESULT GetSwizzlePatternInfo(  
         UINT32 PlaneIndex,  
         XG_SWIZZLE_PATTERN_INFO* pInfo
)  
```  
  
### Parameters  

*PlaneIndex* &nbsp;&nbsp;\_In\_  
Type: UINT32  
  
The index of the plane to obtain information for.  
  
*pInfo* &nbsp;&nbsp;\_Out\_  
Type: [XG_SWIZZLE_PATTERN_INFO](../../../structs/xg_swizzle_pattern_info.md)*
  
Pointer to struct to return information in.
  
### Return value  
Type: HRESULT
  
Returns S_OK if successful; otherwise, returns an error code.
  
## Remarks  

It is currently only possible to obtain swizzle pattern information for
non-metadata surfaces.

<a id="requirements"></a>
  
## Requirements  
  
**Header:** xg_xs.h  
  
**Library:** xg_xs.lib  
**Supported Platforms**: {% term scarlett-family %}  
  
## See also  
[XGTextureAddressComputer](../gc\reference\graphics\xg_xs\interfaces\XGTextureAddressComputer/xgtextureaddresscomputer_xs.md)


