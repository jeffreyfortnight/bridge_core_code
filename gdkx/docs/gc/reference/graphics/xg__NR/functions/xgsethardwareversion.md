---
author: sdgmiller
title: "XGSetHardwareVersion (Xbox One family)"
description: "Configures XG for the specified hardware version."
ms.assetid: M:Windows.Xbox.NativeReference.XGSetHardwareVersion(XG_HARDWARE_VERSION)
kindex: XGSetHardwareVersion
ms.author: mattlee
ms.topic: reference
edited: 06/25/2019
ms.date: '08/01/2022'
permissioned-type: secret
---

# XGSetHardwareVersion (Xbox One family)  
  
Configures XG for the specified hardware version.  
  
<a id="syntaxSection"></a>
  
## Syntax  
  
```cpp
void XGSetHardwareVersion(
         XG_HARDWARE_VERSION Version
)  
```
  
<a id="ID4EG"></a>
  
### Parameters  
  
*Version*  
Type: XG_HARDWARE_VERSION 

\[in\] The Xbox hardware's version.  
  
<a id="ID4EG"></a>
  
### Return value  
None.  
  
<a id="remarks"></a>
  
## Remarks  
  
To ensure that XG's behavior matches the specified hardware version, call **XGSetHardwareVersion** before calling other XG APIs.   

Note that for the Xbox Series X&#124;S XG_XS library, only the Xbox Series X&#124;S hardware versions apply. Using any of the XBOX_ONE hardware versions with **XGSetHardwareVersion** in XG_XS will result in the Xbox Series X&#124;S Anaconda hardware version being made active.

<a id="requirements"></a>
  
## Requirements  
  
**Header:** xg.h  
  
**Library:** xg_x.lib  
  
**Supported platforms:** Xbox One family  
  
## See also  
[XG reference](../gc\reference\graphics\xg__NR/xg_members.md)  

