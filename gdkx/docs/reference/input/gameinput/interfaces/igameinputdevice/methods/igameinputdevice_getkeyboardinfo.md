---
author: AlexYatskov
description: Retrieves the keyboard properties of the device, such as its keyboard kind, layout, and key count.
edited: 10/21/2026
kindex: GetKeyboardInfo
ms.author: alyatsko
ms.date: 10/21/2026
ms.topic: reference
permissioned-type: public
title: IGameInputDevice::GetKeyboardInfo
---

# IGameInputDevice::GetKeyboardInfo

Retrieves the keyboard properties of the device, such as its keyboard kind, layout, and key count.

## Syntax

```cpp
bool GetKeyboardInfo(
    GameInputKeyboardInfo* info
);
```

### Parameters

*info* &nbsp;&nbsp;\_Out\_\
Type: [GameInputKeyboardInfo](../../../structs/gameinputkeyboardinfo.md)*

Pointer to a `GameInputKeyboardInfo` structure that receives the keyboard properties of the device. If the device doesn't support keyboard input, every member of the structure is set to zero.

### Return value

Type: bool

`true` if the device supports keyboard input and *info* was filled in; otherwise, `false`.

## Remarks

The `GetKeyboardInfo` method copies the keyboard properties of the device into the caller-provided structure. A device supports keyboard input when the value returned by [GetSupportedInput](../reference\input\gameinput\interfaces\igameinputdevice/igameinputdevice.md) includes `GameInputKindKeyboard`. If the device doesn't support keyboard input, `GetKeyboardInfo` zero-initializes *info* and returns `false`.

Most keyboard properties are fixed for the lifetime of the device. The exception is the `layout` member, which GameInput updates in place when the active keyboard layout changes (for example, when the user switches input languages). When the layout changes, GameInput raises the `GameInputDeviceEventKeyboardLayoutUpdated` [GameInputDeviceEvent](../../../enums/gameinputdeviceevent.md) to device callbacks registered with [IGameInput::RegisterDeviceCallback](../../igameinput/methods/igameinput_registerdevicecallback.md). Call `GetKeyboardInfo` again from that callback to read the new layout.

The following example shows how to query the keyboard properties of a device.

```cpp
GameInputKeyboardInfo info;
if (device->GetKeyboardInfo(&info))
{
    uint32_t keyboardLayout = info.layout;
    uint32_t keyCount = info.keyCount;
    // ...
}
```

In GameInput v3 and earlier, this information was available from the `keyboardInfo` member of the [GameInputDeviceInfo](../../../deprecated/structs/gameinputdeviceinfo.md) structure returned by [IGameInputDevice::GetDeviceInfo](../../../deprecated/interfaces/igameinputdevice/methods/igameinputdevice_getdeviceinfo.md).

## Requirements

**Header:** GameInput.h

**Library:** gameinput.lib

**Supported platforms:** Windows, XBOX One family consoles and XBOX Series consoles

## See also

[Overview of GameInput](../features\common\input\overviews/input-overview.md)  
[GameInputKeyboardInfo](../../../structs/gameinputkeyboardinfo.md)  
[GetSupportedInput](../reference\input\gameinput\interfaces\igameinputdevice/igameinputdevice.md)  
[GameInputKind](../../../enums/gameinputkind.md)  
[IGameInput::RegisterDeviceCallback](../../igameinput/methods/igameinput_registerdevicecallback.md)  
[GameInputDeviceEvent](../../../enums/gameinputdeviceevent.md)  
[IGameInputReading::GetKeyState](../../igameinputreading/methods/igameinputreading_getkeystate.md)  
[IGameInputDevice](./igameinputdevice_getsupportedlightinggroups.md)  

## Version History

| Version | Changes |
| --- | --- |
| **v4** | Introduced. |



