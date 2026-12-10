---
author: AlexYatskov
description: Retrieves the mouse properties of the device, such as its supported buttons, sample rate, and scroll wheels.
edited: 10/21/2026
kindex: GetMouseInfo
ms.author: alyatsko
ms.date: 10/21/2026
ms.topic: reference
permissioned-type: public
title: IGameInputDevice::GetMouseInfo
---

# IGameInputDevice::GetMouseInfo

Retrieves the mouse properties of the device, such as its supported buttons, sample rate, and scroll wheels.

## Syntax

```cpp
bool GetMouseInfo(
    GameInputMouseInfo* info
);
```

### Parameters

*info* &nbsp;&nbsp;\_Out\_\
Type: [GameInputMouseInfo](../../../structs/gameinputmouseinfo.md)*

Pointer to a `GameInputMouseInfo` structure that receives the mouse properties of the device. If the device doesn't support mouse input, every member of the structure is set to zero.

### Return value

Type: bool

`true` if the device supports mouse input and *info* was filled in; otherwise, `false`.

## Remarks

The `GetMouseInfo` method copies the mouse properties of the device into the caller-provided structure. A device supports mouse input when the value returned by [GetSupportedInput](../reference\input\gameinput\interfaces\igameinputdevice/igameinputdevice.md) includes `GameInputKindMouse`. If the device doesn't support mouse input, `GetMouseInfo` zero-initializes *info* and returns `false`.

The `supportedButtons` member reports which [GameInputMouseButtons](../../../enums/gameinputmousebuttons.md) the mouse has, and the `hasWheelX` and `hasWheelY` members report whether the mouse has horizontal and vertical scroll wheels. Mouse state is read from readings by using [IGameInputReading::GetMouseState](../../igameinputreading/methods/igameinputreading_getmousestate.md).

The properties returned by this method are fixed for the lifetime of the device, so you can query them once (for example, when the device connects) and cache the result.

The following example shows how to query the mouse properties of a device.

```cpp
GameInputMouseInfo info;
if (device->GetMouseInfo(&info))
{
    if (info.hasWheelY)
    {
        // Enable scroll-wheel controls.
    }
}
```

In GameInput v3 and earlier, this information was available from the `mouseInfo` member of the [GameInputDeviceInfo](../../../deprecated/structs/gameinputdeviceinfo.md) structure returned by [IGameInputDevice::GetDeviceInfo](../../../deprecated/interfaces/igameinputdevice/methods/igameinputdevice_getdeviceinfo.md).

## Requirements

**Header:** GameInput.h

**Library:** gameinput.lib

**Supported platforms:** Windows, XBOX One family consoles and XBOX Series consoles

## See also

[Overview of GameInput](../features\common\input\overviews/input-overview.md)  
[GameInputMouseInfo](../../../structs/gameinputmouseinfo.md)  
[GetSupportedInput](../reference\input\gameinput\interfaces\igameinputdevice/igameinputdevice.md)  
[GameInputKind](../../../enums/gameinputkind.md)  
[GameInputMouseButtons](../../../enums/gameinputmousebuttons.md)  
[IGameInputReading::GetMouseState](../../igameinputreading/methods/igameinputreading_getmousestate.md)  
[IGameInputDevice](./igameinputdevice_getsupportedlightinggroups.md)  

## Version History

| Version | Changes |
| --- | --- |
| **v4** | Introduced. |



