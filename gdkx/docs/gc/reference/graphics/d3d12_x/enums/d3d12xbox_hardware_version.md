---
author: sdgmiller
title: "D3D12XBOX_HARDWARE_VERSION (Xbox One family)"
description: "Represents the hardware versions in the Xbox One family of devices."
kindex: D3D12XBOX_HARDWARE_VERSION
ms.author: mattbron
ms.topic: reference
edited: '08/08/2019'
ms.date: '08/01/2022'
permissioned-type: secret
---

# D3D12XBOX_HARDWARE_VERSION (Xbox One family)  

Identifies the hardware versions in the Xbox One family of devices.  

## Syntax  
  
```cpp
typedef enum D3D12XBOX_HARDWARE_VERSION
{  
    D3D12XBOX_HARDWARE_VERSION_XBOX_ONE = 0,  
    D3D12XBOX_HARDWARE_VERSION_XBOX_ONE_S = 1,  
    D3D12XBOX_HARDWARE_VERSION_XBOX_ONE_X = 2,  
    D3D12XBOX_HARDWARE_VERSION_XBOX_ONE_X_DEVKIT = 3,  
} D3D12XBOX_HARDWARE_VERSION  
```  
  
## Constants  
  
| Constant | Description |
| --- | --- |
| D3D12XBOX_HARDWARE_VERSION_XBOX_ONE | The original Xbox One hardware version. |  
| D3D12XBOX_HARDWARE_VERSION_XBOX_ONE_S | The Xbox One S hardware version. |  
| D3D12XBOX_HARDWARE_VERSION_XBOX_ONE_X | The Xbox One X retail hardware version. |  
| D3D12XBOX_HARDWARE_VERSION_XBOX_ONE_X_DEVKIT | The Xbox One X dev kit hardware version. |  
  
## Remarks  
  
`D3D12XBOX_HARDWARE_VERSION` identifies the hardware versions in the Xbox One family of devices. 
  
For backwards compatibility with previous Xbox One Software Development Kits, the following aliases are defined:  
  
* #define D3D12XBOX_HARDWARE_VERSION_SCORPIO D3D12XBOX_HARDWARE_VERSION_XBOX_ONE_X  
* #define D3D12XBOX_HARDWARE_VERSION_SCORPIO_DEVKIT D3D12XBOX_HARDWARE_VERSION_XBOX_ONE_X_DEVKIT  
  
These aliases might be removed from future GDKs. We recommend replacing instances of these aliases with the equivalent members from **D3D12XBOX_HARDWARE_VERSION**.  
  
  
## Requirements  
  
**Header:** d3d12_x.h  
  
**Supported platforms:** Xbox One family  
  
## See also  
  
[Intelligent Delivery: device specifiers](https://learn.microsoft.com/gaming/gdk/_content/gc/packaging/intelligentdelivery-device)  
[xbconfig.md](https://learn.microsoft.com/gaming/gdk/_content/gc/tools-console/xbox-tools-and-apis/commandlinetools/xbconfig)  
[d3d12_x](../gc\reference\graphics\d3d12_x/d3d12_x_members.md)  
  

