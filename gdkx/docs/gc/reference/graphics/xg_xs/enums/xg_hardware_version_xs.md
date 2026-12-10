---
author: sdgmiller
title: "XG_HARDWARE_VERSION (Xbox Series consoles)"
description: "Represents the different hardware versions in the Xbox One family of devices."
kindex: XG_HARDWARE_VERSION
ms.author: xgdev
ms.topic: reference
edited: 00/00/0000
ms.date: '08/01/2022'
permissioned-type: secret
---

# XG_HARDWARE_VERSION (Xbox Series consoles)  

Represents the different hardware versions in the Xbox family of devices.

## Syntax  
  
```cpp
typedef enum XG_HARDWARE_VERSION    
{  
    XG_HARDWARE_VERSION_XBOX_ONE = 0,  
    XG_HARDWARE_VERSION_XBOX_ONE_S = 1,  
    XG_HARDWARE_VERSION_XBOX_ONE_X = 2,  
    XG_HARDWARE_VERSION_XBOX_ONE_X_DEVKIT = 3,  
    XG_HARDWARE_VERSION_XBOX_SCARLETT_LOCKHART = 4,  
    XG_HARDWARE_VERSION_XBOX_SCARLETT_ANACONDA = 5,  
    XG_HARDWARE_VERSION_XBOX_SCARLETT_DEVKIT = 6,  
} XG_HARDWARE_VERSION  
```  
  
## Constants  
  
| Constant | Description |
| --- | --- |
| XG_HARDWARE_VERSION_XBOX_ONE | The original Xbox One hardware version. |  
| XG_HARDWARE_VERSION_XBOX_ONE_S | The Xbox One S hardware version.  |  
| XG_HARDWARE_VERSION_XBOX_ONE_X | The Xbox One X retail hardware version.  |  
| XG_HARDWARE_VERSION_XBOX_ONE_X_DEVKIT | The Xbox One X dev kit hardware version.  |  
| XG_HARDWARE_VERSION_XBOX_SCARLETT_LOCKHART | The Xbox Lockhart retail hardware version. |  
| XG_HARDWARE_VERSION_XBOX_SCARLETT_ANACONDA | The Xbox Series X (Anaconda) retail hardware version.   |  
| XG_HARDWARE_VERSION_XBOX_SCARLETT_DEVKIT | The Xbox Series X (Anaconda) dev kit hardware version.  |  
  
## Remarks  
  
This enumeration is used by the [XGSetHardwareVersion](../../xg__NR/functions/xgsethardwareversion.md) function to identify the hardware version used by other functions in the Xbox Graphics (XG) library. You must first call the `XGSetHardwareVersion` function before invoking other XG functions.  

Note that for the Xbox Series X&#124;S XG_XS library, only the Xbox Series X&#124;S hardware versions apply. Using any of the XBOX_ONE hardware versions with XG_XS will result in the Xbox Series X&#124;S Anaconda hardware version being made active.
  
## Requirements  
  
**Header:** xg_xs.h  
**Supported Platforms**: Xbox Series consoles  
  
## See also  
[xg_xs](../gc\reference\graphics\xg_xs/xg_xs_members.md)  

  
  

