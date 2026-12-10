---
author: AlexYatskov
description: Gets the number of generic controller switches, such as hat switches and directional pads, on the device.
edited: 10/21/2026
kindex: GetControllerSwitchCount
ms.author: alyatsko
ms.date: 10/21/2026
ms.topic: reference
permissioned-type: public
title: IGameInputDevice::GetControllerSwitchCount
---

# IGameInputDevice::GetControllerSwitchCount

Gets the number of generic controller switches, such as hat switches and directional pads, on the device.

## Syntax

```cpp
uint32_t GetControllerSwitchCount();
```

### Parameters

This method has no parameters.

### Return value

Type: uint32_t

The number of controller switches on the device, or 0 if the device has no controller switches.

## Remarks

Controller switches are the raw, unmapped multi-position switches of a device, such as hat switches and directional pads. A device has controller switches when the value returned by [GetSupportedInput](../reference\input\gameinput\interfaces\igameinputdevice/igameinputdevice.md) includes `GameInputKindControllerSwitch`. Readings from the device that include `GameInputKindControllerSwitch` report the same number of switches through [IGameInputReading::GetControllerSwitchCount](../../igameinputreading/methods/igameinputreading_getcontrollerswitchcount.md).

Use the returned value to size the array that you pass to [GetControllerSwitchInfo](../reference\input\gameinput\interfaces\igameinputdevice/igameinputdevice.md) or to [IGameInputReading::GetControllerSwitchState](../../igameinputreading/methods/igameinputreading_getcontrollerswitchstate.md). The number of switches doesn't change while the device is connected.

In GameInput v3 and earlier, this information was available from the `controllerSwitchCount` member of the [GameInputControllerInfo](../../../deprecated/structs/gameinputcontrollerinfo.md) structure, which was referenced by the `controllerInfo` member of the [GameInputDeviceInfo](../../../deprecated/structs/gameinputdeviceinfo.md) structure returned by [IGameInputDevice::GetDeviceInfo](../../../deprecated/interfaces/igameinputdevice/methods/igameinputdevice_getdeviceinfo.md).

## Requirements

**Header:** GameInput.h

**Library:** gameinput.lib

**Supported platforms:** Windows, XBOX One family consoles and XBOX Series consoles

## See also

[Overview of GameInput](../features\common\input\overviews/input-overview.md)  
[GetControllerSwitchInfo](../reference\input\gameinput\interfaces\igameinputdevice/igameinputdevice.md)  
[IGameInputReading::GetControllerSwitchCount](../../igameinputreading/methods/igameinputreading_getcontrollerswitchcount.md)  
[IGameInputReading::GetControllerSwitchState](../../igameinputreading/methods/igameinputreading_getcontrollerswitchstate.md)  
[IGameInputDevice](./igameinputdevice_getsupportedlightinggroups.md)  

## Version History

| Version | Changes |
| --- | --- |
| **v4** | Introduced. |



