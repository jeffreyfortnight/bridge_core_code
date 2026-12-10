---
author: sdgmiller
title: "XGEnableExclusiveLocking (Xbox One family)"
description: "Enable or disable exclusive locking of texture-address computation APIs."
ms.assetid: M:Windows.Xbox.NativeReference.XGEnableExclusiveLocking(BOOL)
kindex: XGEnableExclusiveLocking
ms.author: mattlee
ms.topic: reference
edited: 06/25/2019
quality: good
ms.date: '08/01/2022'
permissioned-type: secret
---

# XGEnableExclusiveLocking (Xbox One family)  
  
Enable or disable exclusive locking of texture-address computation APIs.  
  
<a id="syntaxSection"></a>
  
## Syntax  
  
```cpp
void XGEnableExclusiveLocking(
         BOOL LocksEnabled
)  
```
  
<a id="ID4EG"></a>
  
### Parameters  
  
*LocksEnabled*  
Type: BOOL 

\[in\] **true** to enable exclusive locking within APIs **XGCreateTexture*Computer** and **XGComputeTexture*Layout**; **false** to disable exclusive locking of these APIs.  
  
<a id="ID4EG"></a>
  
### Return value  
None.  
  
<a id="remarks"></a>
  
## Remarks  
  
If, to switch between hardware versions, you need to call the [XGSSetHardwareVersion](./xgsethardwareversion.md) function at runtime, then enable exclusive locking and use the [XGEnterExclusiveLock](./xgenterexclusivelock.md) and [XGLeaveExclusiveLock](./xgleaveexclusivelock.md) functions to synchronize the creation of XG texture computer objects.  
  
To enable exclusive locking, call **XGEnableExclusiveLocking** before the D3D device is created and before creating any texture computers. Exclusive locking is disabled by default. When enabled, XG will acquire a critical section within all **XGCreateTexture*Computer*** and **XGComputeTexture*Layout** APIs.  
  
<a id="requirements"></a>
  
## Requirements  
  
**Header:** xg.h  
  
**Library:** xg_x.lib  
  
**Supported platforms:** Xbox One family  
  
## See also  
[XG reference](../gc\reference\graphics\xg__NR/xg_members.md)  


