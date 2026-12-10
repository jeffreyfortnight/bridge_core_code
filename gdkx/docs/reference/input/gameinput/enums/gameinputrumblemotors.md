---
author: AlexYatskov
description: Enumerates the API supported rumble motors for an input device.
edited: 10/21/2026
kindex: GameInputRumbleMotors
ms.author: alyatsko
ms.date: 10/21/2026
ms.topic: reference
permissioned-type: public
title: GameInputRumbleMotors
---

# GameInputRumbleMotors

Enumerates the API supported rumble motors for an input device.

## Syntax

```cpp
enum GameInputRumbleMotors
{
    GameInputRumbleNone          = 0x00000000,
    GameInputRumbleLowFrequency  = 0x00000001,
    GameInputRumbleHighFrequency = 0x00000002,
    GameInputRumbleLeftTrigger   = 0x00000004,
    GameInputRumbleRightTrigger  = 0x00000008
};
```

## Constants

| Constant                     | Description                        |
| ---                          | ---                                |
| GameInputRumbleNone          | No rumble motor.                   |
| GameInputRumbleLowFrequency  | Rumble motor with low frequency.   |
| GameInputRumbleHighFrequency | Rumble motor with high frequency.  |
| GameInputRumbleLeftTrigger   | Rumble motor in the left trigger.  |
| GameInputRumbleRightTrigger  | Rumble motor in the right trigger. |

## Remarks

Rumble enumeration is based on the XBOX gamepad, but other devices are supported. Call [IGameInputDevice::GetSupportedRumbleMotors](../interfaces/igameinputdevice/methods/igameinputdevice_getsupportedrumblemotors.md) to get the rumble motors that a device supports, and use [IGameInputDevice::SetRumbleState](../interfaces/igameinputdevice/methods/igameinputdevice_setrumblestate.md) with a [GameInputRumbleParams](../structs/gameinputrumbleparams.md) structure to drive them.

In GameInput v3 and earlier, the supported rumble motors are reported in the `supportedRumbleMotors` member of [GameInputDeviceInfo](../deprecated/structs/gameinputdeviceinfo.md).

## Requirements

**Header:** GameInput.h

**Supported platforms:** Windows, XBOX One family consoles and XBOX Series consoles

## See also

[Input API Overview](../features\common\input\overviews/input-overview.md)  
[GameInput](../reference\input\gameinput/gameinput_members.md)  
[IGameInputDevice::GetSupportedRumbleMotors](../interfaces/igameinputdevice/methods/igameinputdevice_getsupportedrumblemotors.md)  
[IGameInputDevice::SetRumbleState](../interfaces/igameinputdevice/methods/igameinputdevice_setrumblestate.md)  
[GameInputRumbleParams](../structs/gameinputrumbleparams.md)  

## Version History

| Version | Changes |
| --- | --- |
| **v0** | Introduced. |



