---
author: sdgmiller
title: "XG_HARDWARE_VERSION (Xbox One family)"
description: "Represents the different hardware versions in the Xbox One family of devices."
ms.assetid: T:Windows.Xbox.NativeReference.XG_HARDWARE_VERSION
kindex: XG_HARDWARE_VERSION enumeration
ms.author: mattlee
ms.topic: reference
edited: 06/29/2019
ms.date: '08/01/2022'
permissioned-type: secret
---

# XG_HARDWARE_VERSION (Xbox One family)  
  
Represents the different hardware versions in the Xbox One family of devices.  
  
<a id="syntaxSection"></a>
  
## Syntax
  
```cpp
typedef enum XG_HARDWARE_VERSION
{
    XG_HARDWARE_VERSION_XBOX_ONE = 0,
    XG_HARDWARE_VERSION_XBOX_ONE_S = 1,
    XG_HARDWARE_VERSION_XBOX_ONE_X = 2,
    XG_HARDWARE_VERSION_XBOX_ONE_X_DEVKIT = 3,
    XG_HARDWARE_VERSION_SCORPIO = XG_HARDWARE_VERSION_XBOX_ONE_X,
    XG_HARDWARE_VERSION_SCORPIO_DEVKIT = XG_HARDWARE_VERSION_XBOX_ONE_X_DEVKIT,  
} XG_HARDWARE_VERSION  
```
  
<a id="constantsSection"></a>
  
## Constants  
  
| Constant | Description |  
| --- | --- |  
| XG_HARDWARE_VERSION_XBOX_ONE | The original Xbox One hardware version. |  
| XG_HARDWARE_VERSION_XBOX_ONE_S | The Xbox One S hardware version. |  
| XG_HARDWARE_VERSION_XBOX_ONE_X | The Xbox One X retail hardware version. |  
| XG_HARDWARE_VERSION_XBOX_ONE_X_DEVKIT | The Xbox One X dev kit hardware version. |  
| XG_HARDWARE_VERSION_SCORPIO | Used for backward compatibility with previous versions. We recommend using XG_HARDWARE_VERSION_XBOX_ONE_X. |  
| XG_HARDWARE_VERSION_SCORPIO_DEVKIT | Used for backward compatibility with previous versions. We recommend using XG_HARDWARE_VERSION_XBOX_ONE_X_DEVKIT. |  
  
<a id="remarksSection"></a>
  
## Remarks
  
This enumeration is used by the [XGSetHardwareVersion](../functions/xgsethardwareversion.md) function to identify the hardware version used by other functions in the Xbox Graphics (XG) library. You must first call the `XGSetHardwareVersion` function before invoking other XG functions.  
  
The `XG_HARDWARE_VERSION_SCORPIO` and `XG_HARDWARE_VERSION.XG_HARDWARE_VERSION_SCORPIO_DEVKIT` constants may be removed from future versions of the Microsoft Game Development Kit (GDK). We recommend using the `XG_HARDWARE_VERSION_XBOX_ONE_X` and `XG_HARDWARE_VERSION_XBOX_ONE_X_DEVKIT` constants, respectively, instead.  
  
<a id="requirementsSection"></a>
  
## Requirements
  
**Header:** xg.h  
  
**Supported platforms:** Xbox One family  
  
<a id="seealsoSection"></a>
  
## See also
  
[Native resource management for Xbox One](https://learn.microsoft.com/gaming/gdk/_content/gc/graphics/directx/native-resource-management)  
[XG reference](../gc\reference\graphics\xg__NR/xg_members.md)  
  

