---
author: sdgmiller
title: "XGLeaveExclusiveLock (Xbox One family)"
description: "Leaves an exclusive lock used to synchronize calls to XGSetHardwareVersion with the creation of the XG texture computer."
ms.assetid: M:Windows.Xbox.NativeReference.XGLeaveExclusiveLock
kindex: XGLeaveExclusiveLock
ms.author: mattlee
ms.topic: reference
edited: 06/25/2019
quality: good
ms.date: '08/01/2022'
permissioned-type: secret
---

# XGLeaveExclusiveLock (Xbox One family)  
  
Leaves an exclusive lock used to synchronize calls to XGSetHardwareVersion with the creation of the XG texture computer.  
  
<a id="syntaxSection"></a>
  
## Syntax  
  
```cpp
void XGLeaveExclusiveLock()  
```
  
<a id="ID4EG"></a>
  
### Return value  
None.  
  
<a id="remarks"></a>
  
## Remarks  
  
Use the [XGEnterExclusiveLock](./xgenterexclusivelock.md) and **LeaveExclusiveLock** APIs to manually acquire and release the XG-critical section. If exclusive locking is disabled, these APIs have no effect and **XGEnterExclusiveLock** returns **false**.   
  
<a id="requirements"></a>
  
## Requirements  
  
**Header:** xg.h  
  
**Library:** xg_x.lib  
  
**Supported platforms:** Xbox One family  
  
## See also  
[XG reference](../gc\reference\graphics\xg__NR/xg_members.md)  
[XGEnableExclusiveLocking](./xgenableexclusivelocking.md)  


