---
author: pablo-msft
description: Describes the properties of sensors.
edited: 05/27/2025
kindex: GameInputSensorsInfo
ms.author: pablo
ms.date: 10/21/2026
ms.topic: reference
permissioned-type: public
title: GameInputSensorsInfo
---

# GameInputSensorsInfo

Describes the properties of sensors.

<a id="syntaxSection"></a>

## Syntax

```cpp
struct GameInputSensorsInfo
{
    GameInputSensorsKind supportedSensors;
};
```

<a id="membersSection"></a>

### Members

*supportedSensors*<br>
Type: [GameInputSensorsKind](../enums/gameinputsensorskind.md)

Sensors supported by the device.

<a id="remarksSection"></a>

## Remarks

This structure is returned by the [IGameInputDevice::GetSensorsInfo](../interfaces/igameinputdevice/methods/igameinputdevice_getsensorsinfo.md) method. In GameInput v3 and earlier, it was a member of the [GameInputDeviceInfo](../deprecated/structs/gameinputdeviceinfo.md) structure returned by [IGameInputDevice::GetDeviceInfo](../deprecated/interfaces/igameinputdevice/methods/igameinputdevice_getdeviceinfo.md).

For more information, see [GameInput devices](../features\common\input\overviews/input-devices.md).

<a id="requirementsSection"></a>

## Requirements

**Header:** GameInput.h

**Supported platforms:** Windows, XBOX One family consoles and XBOX Series consoles

<a id="seealsoSection"></a>

## Conceptual documentation

- [GameInput sensors creation](../features\common\input\hardware/input-hardware-sensors.md)

## See also

[Overview of GameInput](../features\common\input\overviews/input-overview.md)<br>
[GameInput](../reference\input\gameinput/gameinput_members.md)
## Version History

| Version | Changes |
| --- | --- |
| **v2** | **New struct** introduced in v2 with `supportedSensors` (GameInputSensorsKind). |
| **v1** | Not present. |
| **v0** | Not present. |


