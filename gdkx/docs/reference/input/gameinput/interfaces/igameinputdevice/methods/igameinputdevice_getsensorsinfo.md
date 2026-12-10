---
author: AlexYatskov
description: Retrieves the sensor properties of the device, such as which motion and orientation sensors it has.
edited: 10/21/2026
kindex: GetSensorsInfo
ms.author: alyatsko
ms.date: 10/21/2026
ms.topic: reference
permissioned-type: public
title: IGameInputDevice::GetSensorsInfo
---

# IGameInputDevice::GetSensorsInfo

Retrieves the sensor properties of the device, such as which motion and orientation sensors it has.

## Syntax

```cpp
bool GetSensorsInfo(
    GameInputSensorsInfo* info
);
```

### Parameters

*info* &nbsp;&nbsp;\_Out\_\
Type: [GameInputSensorsInfo](../../../structs/gameinputsensorsinfo.md)*

Pointer to a `GameInputSensorsInfo` structure that receives the sensor properties of the device. If the device doesn't support sensor input, every member of the structure is set to zero.

### Return value

Type: bool

`true` if the device supports sensor input and *info* was filled in; otherwise, `false`.

## Remarks

The `GetSensorsInfo` method copies the sensor properties of the device into the caller-provided structure. A device supports sensor input when the value returned by [GetSupportedInput](../reference\input\gameinput\interfaces\igameinputdevice/igameinputdevice.md) includes `GameInputKindSensors`. If the device doesn't support sensor input, `GetSensorsInfo` zero-initializes *info* and returns `false`.

The `supportedSensors` member is a combination of [GameInputSensorsKind](../../../enums/gameinputsensorskind.md) flags that identifies the sensors on the device. Sensor state is read from readings by using [IGameInputReading::GetSensorsState](../../igameinputreading/methods/igameinputreading_getsensorsstate.md).

The properties returned by this method are fixed for the lifetime of the device, so you can query them once (for example, when the device connects) and cache the result.

The following example shows how to query the sensor properties of a device.

```cpp
GameInputSensorsInfo info;
if (device->GetSensorsInfo(&info))
{
    if (info.supportedSensors & GameInputSensorsGyrometer)
    {
        // Enable gyro aiming.
    }
}
```

In GameInput v3 and earlier, this information was available from the `sensorsInfo` member of the [GameInputDeviceInfo](../../../deprecated/structs/gameinputdeviceinfo.md) structure returned by [IGameInputDevice::GetDeviceInfo](../../../deprecated/interfaces/igameinputdevice/methods/igameinputdevice_getdeviceinfo.md).

## Requirements

**Header:** GameInput.h

**Library:** gameinput.lib

**Supported platforms:** Windows, XBOX One family consoles and XBOX Series consoles

## See also

[Overview of GameInput](../features\common\input\overviews/input-overview.md)  
[GameInputSensorsInfo](../../../structs/gameinputsensorsinfo.md)  
[GetSupportedInput](../reference\input\gameinput\interfaces\igameinputdevice/igameinputdevice.md)  
[GameInputKind](../../../enums/gameinputkind.md)  
[GameInputSensorsKind](../../../enums/gameinputsensorskind.md)  
[IGameInputReading::GetSensorsState](../../igameinputreading/methods/igameinputreading_getsensorsstate.md)  
[IGameInputDevice](./igameinputdevice_getsupportedlightinggroups.md)  

## Version History

| Version | Changes |
| --- | --- |
| **v4** | Introduced. |



