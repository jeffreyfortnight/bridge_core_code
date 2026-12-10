---
author: AlexYatskov
description: Gets the kinds of input that the input device supports.
edited: 10/21/2026
kindex: GetSupportedInput
ms.author: alyatsko
ms.date: 10/21/2026
ms.topic: reference
permissioned-type: public
title: IGameInputDevice::GetSupportedInput
---

# IGameInputDevice::GetSupportedInput

Gets the kinds of input that the input device supports.

## Syntax

```cpp
GameInputKind GetSupportedInput();
```

### Parameters

This method has no parameters.

### Return value

Type: [GameInputKind](../../../enums/gameinputkind.md)

A combination of `GameInputKind` flags that describes every kind of input the device supports. Returns `GameInputKindUnknown` if the device doesn't support any known kind of input.

## Remarks

The returned flags describe the device as a whole. An individual reading from the device contains only some of these kinds; use [IGameInputReading::GetInputKind](../../igameinputreading/methods/igameinputreading_getinputkind.md) to find out which kinds of input a specific reading contains.

A supported input kind usually means that the corresponding info method on the device returns data. For example, if the returned value includes `GameInputKindGamepad`, [IGameInputDevice::GetGamepadInfo](../reference\input\gameinput\interfaces\igameinputdevice/igameinputdevice.md) returns `true`. Similarly, `GameInputKindTouch` indicates that [IGameInputDevice::GetTouchSurfaceCount](../reference\input\gameinput\interfaces\igameinputdevice/igameinputdevice.md) returns a nonzero value.

`GameInputKindLighting` is an output-only kind. It indicates that the device has lamps that you can control by using [IGameInputDevice::SetLightingColor](../reference\input\gameinput\interfaces\igameinputdevice/igameinputdevice.md); readings never contain lighting data.

The following example checks whether a device can be used as a gamepad.

```cpp
bool IsGamepad(IGameInputDevice* device) noexcept
{
    return (device->GetSupportedInput() & GameInputKindGamepad) != 0;
}
```

The set of supported input kinds doesn't change for the lifetime of the device object.

In GameInput v3 and earlier, this information was available from the `supportedInput` member of the [GameInputDeviceInfo](../../../deprecated/structs/gameinputdeviceinfo.md) structure returned by [IGameInputDevice::GetDeviceInfo](../../../deprecated/interfaces/igameinputdevice/methods/igameinputdevice_getdeviceinfo.md).

## Requirements

**Header:** GameInput.h

**Library:** gameinput.lib

**Supported platforms:** Windows, XBOX One family consoles and XBOX Series consoles

## See also

[Overview of GameInput](../features\common\input\overviews/input-overview.md)  
[IGameInputDevice](./igameinputdevice_getsupportedlightinggroups.md)  
[GameInputKind](../../../enums/gameinputkind.md)  
[IGameInputReading::GetInputKind](../../igameinputreading/methods/igameinputreading_getinputkind.md)

## Version History

| Version | Changes |
| --- | --- |
| **v4** | Introduced. |



