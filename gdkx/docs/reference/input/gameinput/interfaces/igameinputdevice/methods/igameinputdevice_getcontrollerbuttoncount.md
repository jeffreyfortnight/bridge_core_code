---
author: AlexYatskov
description: Gets the number of generic controller buttons on the device.
edited: 10/21/2026
kindex: GetControllerButtonCount
ms.author: alyatsko
ms.date: 10/21/2026
ms.topic: reference
permissioned-type: public
title: IGameInputDevice::GetControllerButtonCount
---

# IGameInputDevice::GetControllerButtonCount

Gets the number of generic controller buttons on the device.

## Syntax

```cpp
uint32_t GetControllerButtonCount();
```

### Parameters

This method has no parameters.

### Return value

Type: uint32_t

The number of controller buttons on the device, or 0 if the device has no controller buttons.

## Remarks

Controller buttons are the raw, unmapped buttons of a device. A device has controller buttons when the value returned by [GetSupportedInput](../reference\input\gameinput\interfaces\igameinputdevice/igameinputdevice.md) includes `GameInputKindControllerButton`. Readings from the device that include `GameInputKindControllerButton` report the same number of buttons through [IGameInputReading::GetControllerButtonCount](../../igameinputreading/methods/igameinputreading_getcontrollerbuttoncount.md).

Use the returned value to size the array that you pass to [GetControllerButtonLabels](../reference\input\gameinput\interfaces\igameinputdevice/igameinputdevice.md) or to [IGameInputReading::GetControllerButtonState](../../igameinputreading/methods/igameinputreading_getcontrollerbuttonstate.md). The number of buttons doesn't change while the device is connected.

In GameInput v3 and earlier, this information was available from the `controllerButtonCount` member of the [GameInputControllerInfo](../../../deprecated/structs/gameinputcontrollerinfo.md) structure, which was referenced by the `controllerInfo` member of the [GameInputDeviceInfo](../../../deprecated/structs/gameinputdeviceinfo.md) structure returned by [IGameInputDevice::GetDeviceInfo](../../../deprecated/interfaces/igameinputdevice/methods/igameinputdevice_getdeviceinfo.md).

## Requirements

**Header:** GameInput.h

**Library:** gameinput.lib

**Supported platforms:** Windows, XBOX One family consoles and XBOX Series consoles

## See also

[Overview of GameInput](../features\common\input\overviews/input-overview.md)  
[GetControllerButtonLabels](../reference\input\gameinput\interfaces\igameinputdevice/igameinputdevice.md)  
[IGameInputReading::GetControllerButtonCount](../../igameinputreading/methods/igameinputreading_getcontrollerbuttoncount.md)  
[IGameInputReading::GetControllerButtonState](../../igameinputreading/methods/igameinputreading_getcontrollerbuttonstate.md)  
[IGameInputDevice](./igameinputdevice_getsupportedlightinggroups.md)  

## Version History

| Version | Changes |
| --- | --- |
| **v4** | Introduced. |



