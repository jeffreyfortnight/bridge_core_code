---
author: AlexYatskov
description: Gets the rumble motors that are available on the input device.
edited: 10/21/2026
kindex: GetSupportedRumbleMotors
ms.author: alyatsko
ms.date: 10/21/2026
ms.topic: reference
permissioned-type: public
title: IGameInputDevice::GetSupportedRumbleMotors
---

# IGameInputDevice::GetSupportedRumbleMotors

Gets the rumble motors that are available on the input device.

## Syntax

```cpp
GameInputRumbleMotors GetSupportedRumbleMotors();
```

### Parameters

This method has no parameters.

### Return value

Type: [GameInputRumbleMotors](../../../enums/gameinputrumblemotors.md)

A combination of `GameInputRumbleMotors` flags that describes the rumble motors on the device. Returns `GameInputRumbleNone` if the device has no rumble motors.

## Remarks

Use [IGameInputDevice::SetRumbleState](../reference\input\gameinput\interfaces\igameinputdevice/igameinputdevice.md) to control the rumble motors. Applications aren't required to check which motors a device supports before calling `SetRumbleState`; if the device lacks a motor, GameInput attempts to emulate its effect by using the other motors. Use this method when you want to adapt your feedback design to the motors that are actually present, such as when you use impulse trigger motors.

The set of supported rumble motors doesn't change for the lifetime of the device object.

In GameInput v3 and earlier, this information was available from the `supportedRumbleMotors` member of the [GameInputDeviceInfo](../../../deprecated/structs/gameinputdeviceinfo.md) structure returned by [IGameInputDevice::GetDeviceInfo](../../../deprecated/interfaces/igameinputdevice/methods/igameinputdevice_getdeviceinfo.md).

## Requirements

**Header:** GameInput.h

**Library:** gameinput.lib

**Supported platforms:** Windows, XBOX One family consoles and XBOX Series consoles

## See also

[Overview of GameInput](../features\common\input\overviews/input-overview.md)  
[IGameInputDevice](./igameinputdevice_getsupportedlightinggroups.md)  
[GameInputRumbleMotors](../../../enums/gameinputrumblemotors.md)  
[IGameInputDevice::SetRumbleState](../reference\input\gameinput\interfaces\igameinputdevice/igameinputdevice.md)

## Version History

| Version | Changes |
| --- | --- |
| **v4** | Introduced. |



