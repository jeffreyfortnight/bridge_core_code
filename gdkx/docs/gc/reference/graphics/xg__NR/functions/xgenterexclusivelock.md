---
author: sdgmiller
title: "XGEnterExclusiveLock (Xbox One family)"
description: "Enters an exclusive lock used to synchronize calls to XGSetHardwareVersion with the creation of the XG texture computer."
ms.assetid: M:Windows.Xbox.NativeReference.XGEnterExclusiveLock
kindex: XGEnterExclusiveLock
ms.author: mattlee
ms.topic: reference
edited: 06/25/2019
quality: good
ms.date: '08/01/2022'
permissioned-type: secret
---

# XGEnterExclusiveLock (Xbox One family)  
  
Enters an exclusive lock used to synchronize calls to XGSetHardwareVersion with the creation of the XG texture computer.  
  
<a id="syntaxSection"></a>
  
## Syntax  
  
```cpp
BOOL XGEnterExclusiveLock(  
)  
```
  
<a id="ID4EO"></a>
  
### Return value  
Type: BOOL

**true** if the lock is acquired; **false** if the lock is not acquired or if exclusive locking is disabled.  
  
<a id="remarks"></a>
  
## Remarks  
  
Use the **XGEnterExclusiveLock** and [XGLeaveExclusiveLock](./xgleaveexclusivelock.md) APIs to manually acquire and release the XG-critical section. If exclusive locking is disabled, these APIs have no effect and XGEnterExclusiveLock returns **false**.   
  
<a id="requirements"></a>
  
## Requirements  
  
**Header:** xg.h  
  
**Library:** xg_x.lib  
  
**Supported platforms:** Xbox One family  
  
## See also  
[XG reference](../gc\reference\graphics\xg__NR/xg_members.md)  
[XGEnableExclusiveLocking](./xgenableexclusivelocking.md)  


