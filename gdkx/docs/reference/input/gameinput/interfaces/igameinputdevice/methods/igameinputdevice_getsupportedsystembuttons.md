---
author: AlexYatskov
description: Gets the system buttons that are available on the input device.
edited: 10/21/2026
kindex: GetSupportedSystemButtons
ms.author: alyatsko
ms.date: 10/21/2026
ms.topic: reference
permissioned-type: public
title: IGameInputDevice::GetSupportedSystemButtons
---

# IGameInputDevice::GetSupportedSystemButtons

Gets the system buttons that are available on the input device.

## Syntax

```cpp
GameInputSystemButtons GetSupportedSystemButtons();
```

### Parameters

This method has no parameters.

### Return value

Type: [GameInputSystemButtons](../../../enums/gameinputsystembuttons.md)

A combination of `GameInputSystemButtons` flags that describes the system buttons on the device, such as `GameInputSystemButtonGuide` and `GameInputSystemButtonShare`. Returns `GameInputSystemButtonNone` if the device has no system buttons.

## Remarks

System buttons are buttons that are often used for controlling the system rather than the game, such as the Guide button on an XBOX controller. In GameInput v4, system buttons are an ordinary kind of input (`GameInputKindSystemButton`). Readings from a device that has system buttons include their state, which you can retrieve by calling [IGameInputReading::GetSystemButtonState](../../igameinputreading/methods/igameinputreading_getsystembuttonstate.md).

The set of supported system buttons doesn't change for the lifetime of the device object.

In GameInput v3 and earlier, this information was available from the `supportedSystemButtons` member of the [GameInputDeviceInfo](../../../deprecated/structs/gameinputdeviceinfo.md) structure returned by [IGameInputDevice::GetDeviceInfo](../../../deprecated/interfaces/igameinputdevice/methods/igameinputdevice_getdeviceinfo.md).

## Requirements

**Header:** GameInput.h

**Library:** gameinput.lib

**Supported platforms:** Windows, XBOX One family consoles and XBOX Series consoles

## See also

[Overview of GameInput](../features\common\input\overviews/input-overview.md)  
[IGameInputDevice](./igameinputdevice_getsupportedlightinggroups.md)  
[GameInputSystemButtons](../../../enums/gameinputsystembuttons.md)  
[IGameInputReading::GetSystemButtonState](../../igameinputreading/methods/igameinputreading_getsystembuttonstate.md)

## Version History

| Version | Changes |
| --- | --- |
| **v4** | Introduced. |



