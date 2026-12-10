---
author: AlexYatskov
description: Retrieves the racing wheel properties of the device, such as its control labels, pedals, shifter, and maximum wheel angle.
edited: 10/21/2026
kindex: GetRacingWheelInfo
ms.author: alyatsko
ms.date: 10/21/2026
ms.topic: reference
permissioned-type: public
title: IGameInputDevice::GetRacingWheelInfo
---

# IGameInputDevice::GetRacingWheelInfo

Retrieves the racing wheel properties of the device, such as its control labels, pedals, shifter, and maximum wheel angle.

## Syntax

```cpp
bool GetRacingWheelInfo(
    GameInputRacingWheelInfo* info
);
```

### Parameters

*info* &nbsp;&nbsp;\_Out\_\
Type: [GameInputRacingWheelInfo](../../../structs/gameinputracingwheelinfo.md)*

Pointer to a `GameInputRacingWheelInfo` structure that receives the racing wheel properties of the device. If the device doesn't support racing wheel input, every member of the structure is set to zero.

### Return value

Type: bool

`true` if the device supports racing wheel input and *info* was filled in; otherwise, `false`.

## Remarks

The `GetRacingWheelInfo` method copies the racing wheel properties of the device into the caller-provided structure. A device supports racing wheel input when the value returned by [GetSupportedInput](../reference\input\gameinput\interfaces\igameinputdevice/igameinputdevice.md) includes `GameInputKindRacingWheel`. If the device doesn't support racing wheel input, `GetRacingWheelInfo` zero-initializes *info* and returns `false`.

The `hasClutch`, `hasHandbrake`, and `hasPatternShifter` members report which optional controls are present, `minPatternShifterGear` and `maxPatternShifterGear` give the gear range of the pattern shifter, and `maxWheelAngle` gives the maximum rotation of the wheel. The label members describe the markings printed on the corresponding controls, as [GameInputLabel](../../../enums/gameinputlabel.md) values, so you can show matching prompts in your UI. The `extraButtonCount` and `extraAxisCount` members report how many controller buttons and axes the device has beyond the standard racing wheel mapping; use [GetExtraButtonIndexes](../reference\input\gameinput\interfaces\igameinputdevice/igameinputdevice.md) and [GetExtraAxisIndexes](../reference\input\gameinput\interfaces\igameinputdevice/igameinputdevice.md) to locate them in the controller state of a reading. Racing wheel state is read from readings by using [IGameInputReading::GetRacingWheelState](../../igameinputreading/methods/igameinputreading_getracingwheelstate.md).

The properties returned by this method are fixed for the lifetime of the device, so you can query them once (for example, when the device connects) and cache the result.

The following example shows how to query the racing wheel properties of a device.

```cpp
GameInputRacingWheelInfo info;
if (device->GetRacingWheelInfo(&info))
{
    if (info.hasClutch)
    {
        // Enable manual clutch controls.
    }
}
```

In GameInput v3 and earlier, this information was available from the `racingWheelInfo` member of the [GameInputDeviceInfo](../../../deprecated/structs/gameinputdeviceinfo.md) structure returned by [IGameInputDevice::GetDeviceInfo](../../../deprecated/interfaces/igameinputdevice/methods/igameinputdevice_getdeviceinfo.md).

## Requirements

**Header:** GameInput.h

**Library:** gameinput.lib

**Supported platforms:** Windows, XBOX One family consoles and XBOX Series consoles

## See also

[Overview of GameInput](../features\common\input\overviews/input-overview.md)  
[GameInputRacingWheelInfo](../../../structs/gameinputracingwheelinfo.md)  
[GetSupportedInput](../reference\input\gameinput\interfaces\igameinputdevice/igameinputdevice.md)  
[GameInputKind](../../../enums/gameinputkind.md)  
[GameInputLabel](../../../enums/gameinputlabel.md)  
[IGameInputReading::GetRacingWheelState](../../igameinputreading/methods/igameinputreading_getracingwheelstate.md)  
[IGameInputDevice](./igameinputdevice_getsupportedlightinggroups.md)  

## Version History

| Version | Changes |
| --- | --- |
| **v4** | Introduced. |



