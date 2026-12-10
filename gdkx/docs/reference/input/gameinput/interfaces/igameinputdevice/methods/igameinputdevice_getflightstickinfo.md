---
author: AlexYatskov
description: Retrieves the flight stick properties of the device, such as the labels of its buttons, hat switch, and axes.
edited: 10/21/2026
kindex: GetFlightStickInfo
ms.author: alyatsko
ms.date: 10/21/2026
ms.topic: reference
permissioned-type: public
title: IGameInputDevice::GetFlightStickInfo
---

# IGameInputDevice::GetFlightStickInfo

Retrieves the flight stick properties of the device, such as the labels of its buttons, hat switch, and axes.

## Syntax

```cpp
bool GetFlightStickInfo(
    GameInputFlightStickInfo* info
);
```

### Parameters

*info* &nbsp;&nbsp;\_Out\_\
Type: [GameInputFlightStickInfo](../../../structs/gameinputflightstickinfo.md)*

Pointer to a `GameInputFlightStickInfo` structure that receives the flight stick properties of the device. If the device doesn't support flight stick input, every member of the structure is set to zero.

### Return value

Type: bool

`true` if the device supports flight stick input and *info* was filled in; otherwise, `false`.

## Remarks

The `GetFlightStickInfo` method copies the flight stick properties of the device into the caller-provided structure. A device supports flight stick input when the value returned by [GetSupportedInput](../reference\input\gameinput\interfaces\igameinputdevice/igameinputdevice.md) includes `GameInputKindFlightStick`. If the device doesn't support flight stick input, `GetFlightStickInfo` zero-initializes *info* and returns `false`.

The label members describe the markings printed on the corresponding controls, as [GameInputLabel](../../../enums/gameinputlabel.md) values, so you can show matching prompts in your UI. The `extraButtonCount` and `extraAxisCount` members report how many controller buttons and axes the device has beyond the standard flight stick mapping; use [GetExtraButtonIndexes](../reference\input\gameinput\interfaces\igameinputdevice/igameinputdevice.md) and [GetExtraAxisIndexes](../reference\input\gameinput\interfaces\igameinputdevice/igameinputdevice.md) to locate them in the controller state of a reading. Flight stick state is read from readings by using [IGameInputReading::GetFlightStickState](../../igameinputreading/methods/igameinputreading_getflightstickstate.md).

The properties returned by this method are fixed for the lifetime of the device, so you can query them once (for example, when the device connects) and cache the result.

The following example shows how to query the flight stick properties of a device.

```cpp
GameInputFlightStickInfo info;
if (device->GetFlightStickInfo(&info))
{
    GameInputLabel firePrimary = info.firePrimaryButtonLabel;
    // ...
}
```

In GameInput v3 and earlier, this information was available from the `flightStickInfo` member of the [GameInputDeviceInfo](../../../deprecated/structs/gameinputdeviceinfo.md) structure returned by [IGameInputDevice::GetDeviceInfo](../../../deprecated/interfaces/igameinputdevice/methods/igameinputdevice_getdeviceinfo.md).

## Requirements

**Header:** GameInput.h

**Library:** gameinput.lib

**Supported platforms:** Windows, XBOX One family consoles and XBOX Series consoles

## See also

[Overview of GameInput](../features\common\input\overviews/input-overview.md)  
[GameInputFlightStickInfo](../../../structs/gameinputflightstickinfo.md)  
[GetSupportedInput](../reference\input\gameinput\interfaces\igameinputdevice/igameinputdevice.md)  
[GameInputKind](../../../enums/gameinputkind.md)  
[GameInputLabel](../../../enums/gameinputlabel.md)  
[IGameInputReading::GetFlightStickState](../../igameinputreading/methods/igameinputreading_getflightstickstate.md)  
[IGameInputDevice](./igameinputdevice_getsupportedlightinggroups.md)  

## Version History

| Version | Changes |
| --- | --- |
| **v4** | Introduced. |



