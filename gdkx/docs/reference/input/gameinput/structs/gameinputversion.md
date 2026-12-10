---
ms.author: alyatsko
author: AlexYatskov
description: Describes a four-part version number.
edited: 05/27/2025
kindex: GameInputVersion
ms.date: 10/21/2026
ms.topic: reference
permissioned-type: public
title: GameInputVersion
---

# GameInputVersion

Describes a four-part version number.  

<a id="syntaxSection"></a>

## Syntax  
  
```cpp
struct GameInputVersion
{  
    uint16_t major;  
    uint16_t minor;  
    uint16_t build;  
    uint16_t revision;  
};
```
  
<a id="membersSection"></a>

### Members  
  
*major*<br>
Type: uint16_t
  
Major version number.  
  
*minor*<br>
Type: uint16_t
  
Minor version number.  
  
*build*<br>
Type: uint16_t
  
Build number.  
  
*revision*<br>
Type: uint16_t
  
Revision number.  

<a id="remarksSection"></a>

## Remarks

This structure is returned by the [IGameInputDevice::GetHardwareVersion](../interfaces/igameinputdevice/methods/igameinputdevice_gethardwareversion.md) and [IGameInputDevice::GetFirmwareVersion](../interfaces/igameinputdevice/methods/igameinputdevice_getfirmwareversion.md) methods. In GameInput v3 and earlier, it was a member of the [GameInputDeviceInfo](../deprecated/structs/gameinputdeviceinfo.md) structure returned by [IGameInputDevice::GetDeviceInfo](../deprecated/interfaces/igameinputdevice/methods/igameinputdevice_getdeviceinfo.md).

The structure can support versioning of hardware, firmware, or software. 
  
<a id="requirementsSection"></a>

## Requirements  
  
**Header:** GameInput.h
  
**Supported platforms:** Windows, XBOX One family consoles and XBOX Series consoles
  
<a id="seealsoSection"></a>

## See also  

[Overview of GameInput](../features\common\input\overviews/input-overview.md)  
[GameInput](../reference\input\gameinput/gameinput_members.md)

## Version History

| Version | Changes |
| --- | --- |
| **v2** | **Re-introduced** with same layout as v0: `major`, `minor`, `build`, `revision`. |
| **v1** | **Not present** (removed from v0). |
| **v0** | Introduced. |


