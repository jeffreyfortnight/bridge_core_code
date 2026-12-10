---
author: AlexYatskov
description: Gets the HID usage that describes the primary purpose of the input device.
edited: 10/21/2026
kindex: GetUsage
ms.author: alyatsko
ms.date: 10/21/2026
ms.topic: reference
permissioned-type: public
title: IGameInputDevice::GetUsage
---

# IGameInputDevice::GetUsage

Gets the HID usage that describes the primary purpose of the input device.

## Syntax

```cpp
void GetUsage(
    GameInputUsage* usage
);
```

### Parameters

*usage* &nbsp;&nbsp;\_Out\_\
Type: [GameInputUsage](../../../structs/gameinputusage.md)*

Receives the HID usage page and usage ID of the device.

### Return value

Type: void

## Remarks

The usage is a two-part HID index, made up of a usage page and a usage ID, that describes what the device is. For example, a gamepad typically reports the Generic Desktop usage page (0x01) with the Gamepad usage ID (0x05). If the device doesn't report a usage, both members of *usage* are set to 0.

The usage doesn't change for the lifetime of the device object. To determine which kinds of input GameInput can read from the device, use [IGameInputDevice::GetSupportedInput](../reference\input\gameinput\interfaces\igameinputdevice/igameinputdevice.md) instead.

In GameInput v3 and earlier, this information was available from the `usage` member of the [GameInputDeviceInfo](../../../deprecated/structs/gameinputdeviceinfo.md) structure returned by [IGameInputDevice::GetDeviceInfo](../../../deprecated/interfaces/igameinputdevice/methods/igameinputdevice_getdeviceinfo.md).

## Requirements

**Header:** GameInput.h

**Library:** gameinput.lib

**Supported platforms:** Windows, XBOX One family consoles and XBOX Series consoles

## See also

[Overview of GameInput](../features\common\input\overviews/input-overview.md)  
[IGameInputDevice](./igameinputdevice_getsupportedlightinggroups.md)  
[GameInputUsage](../../../structs/gameinputusage.md)  
[IGameInputDevice::GetSupportedInput](../reference\input\gameinput\interfaces\igameinputdevice/igameinputdevice.md)

## Version History

| Version | Changes |
| --- | --- |
| **v4** | Introduced. |



