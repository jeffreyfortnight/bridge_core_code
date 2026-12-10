---
author: AlexYatskov
description: Retrieves the gamepad properties of the device, such as its supported button layout and the labels of its controls.
edited: 10/21/2026
kindex: GetGamepadInfo
ms.author: alyatsko
ms.date: 10/21/2026
ms.topic: reference
permissioned-type: public
title: IGameInputDevice::GetGamepadInfo
---

# IGameInputDevice::GetGamepadInfo

Retrieves the gamepad properties of the device, such as its supported button layout and the labels of its controls.

## Syntax

```cpp
bool GetGamepadInfo(
    GameInputGamepadInfo* info
);
```

### Parameters

*info* &nbsp;&nbsp;\_Out\_\
Type: [GameInputGamepadInfo](../../../structs/gameinputgamepadinfo.md)*

Pointer to a `GameInputGamepadInfo` structure that receives the gamepad properties of the device. If the device doesn't support gamepad input, every member of the structure is set to zero.

### Return value

Type: bool

`true` if the device supports gamepad input and *info* was filled in; otherwise, `false`.

## Remarks

The `GetGamepadInfo` method copies the gamepad properties of the device into the caller-provided structure. A device supports gamepad input when the value returned by [GetSupportedInput](../reference\input\gameinput\interfaces\igameinputdevice/igameinputdevice.md) includes `GameInputKindGamepad`. If the device doesn't support gamepad input, `GetGamepadInfo` zero-initializes *info* and returns `false`.

The `supportedLayout` member is a combination of [GameInputGamepadButtons](../../../enums/gameinputgamepadbuttons.md) flags that identifies which standard gamepad buttons the device has. The label members describe the markings printed on the corresponding controls, as [GameInputLabel](../../../enums/gameinputlabel.md) values, so you can show matching prompts in your UI. The `extraButtonCount` and `extraAxisCount` members report how many controller buttons and axes the device has beyond the standard gamepad mapping; use [GetExtraButtonIndexes](../reference\input\gameinput\interfaces\igameinputdevice/igameinputdevice.md) and [GetExtraAxisIndexes](../reference\input\gameinput\interfaces\igameinputdevice/igameinputdevice.md) to locate them in the controller state of a reading. Gamepad state is read from readings by using [IGameInputReading::GetGamepadState](../../igameinputreading/methods/igameinputreading_getgamepadstate.md).

The properties returned by this method are fixed for the lifetime of the device, so you can query them once (for example, when the device connects) and cache the result.

The following example shows how to query the gamepad properties of a device.

```cpp
GameInputGamepadInfo info;
if (device->GetGamepadInfo(&info))
{
    if (info.aButtonLabel == GameInputLabelXboxA)
    {
        // Show XBOX-style button prompts.
    }
}
```

In GameInput v3 and earlier, this information was available from the `gamepadInfo` member of the [GameInputDeviceInfo](../../../deprecated/structs/gameinputdeviceinfo.md) structure returned by [IGameInputDevice::GetDeviceInfo](../../../deprecated/interfaces/igameinputdevice/methods/igameinputdevice_getdeviceinfo.md).

## Requirements

**Header:** GameInput.h

**Library:** gameinput.lib

**Supported platforms:** Windows, XBOX One family consoles and XBOX Series consoles

## See also

[Overview of GameInput](../features\common\input\overviews/input-overview.md)  
[GameInputGamepadInfo](../../../structs/gameinputgamepadinfo.md)  
[GetSupportedInput](../reference\input\gameinput\interfaces\igameinputdevice/igameinputdevice.md)  
[GameInputKind](../../../enums/gameinputkind.md)  
[GameInputGamepadButtons](../../../enums/gameinputgamepadbuttons.md)  
[GameInputLabel](../../../enums/gameinputlabel.md)  
[IGameInputReading::GetGamepadState](../../igameinputreading/methods/igameinputreading_getgamepadstate.md)  
[IGameInputDevice](./igameinputdevice_getsupportedlightinggroups.md)  

## Version History

| Version | Changes |
| --- | --- |
| **v4** | Introduced. |



