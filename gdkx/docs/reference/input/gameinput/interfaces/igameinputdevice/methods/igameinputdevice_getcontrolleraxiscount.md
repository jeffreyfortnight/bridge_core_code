---
author: AlexYatskov
description: Gets the number of generic controller axes on the device.
edited: 10/21/2026
kindex: GetControllerAxisCount
ms.author: alyatsko
ms.date: 10/21/2026
ms.topic: reference
permissioned-type: public
title: IGameInputDevice::GetControllerAxisCount
---

# IGameInputDevice::GetControllerAxisCount

Gets the number of generic controller axes on the device.

## Syntax

```cpp
uint32_t GetControllerAxisCount();
```

### Parameters

This method has no parameters.

### Return value

Type: uint32_t

The number of controller axes on the device, or 0 if the device has no controller axes.

## Remarks

Controller axes are the raw, unmapped axes of a device. A device has controller axes when the value returned by [GetSupportedInput](../reference\input\gameinput\interfaces\igameinputdevice/igameinputdevice.md) includes `GameInputKindControllerAxis`. Readings from the device that include `GameInputKindControllerAxis` report the same number of axes through [IGameInputReading::GetControllerAxisCount](../../igameinputreading/methods/igameinputreading_getcontrolleraxiscount.md).

Use the returned value to size the array that you pass to [GetControllerAxisLabels](../reference\input\gameinput\interfaces\igameinputdevice/igameinputdevice.md) or to [IGameInputReading::GetControllerAxisState](../../igameinputreading/methods/igameinputreading_getcontrolleraxisstate.md). The number of axes doesn't change while the device is connected.

In GameInput v3 and earlier, this information was available from the `controllerAxisCount` member of the [GameInputControllerInfo](../../../deprecated/structs/gameinputcontrollerinfo.md) structure, which was referenced by the `controllerInfo` member of the [GameInputDeviceInfo](../../../deprecated/structs/gameinputdeviceinfo.md) structure returned by [IGameInputDevice::GetDeviceInfo](../../../deprecated/interfaces/igameinputdevice/methods/igameinputdevice_getdeviceinfo.md).

## Requirements

**Header:** GameInput.h

**Library:** gameinput.lib

**Supported platforms:** Windows, XBOX One family consoles and XBOX Series consoles

## See also

[Overview of GameInput](../features\common\input\overviews/input-overview.md)  
[GetControllerAxisLabels](../reference\input\gameinput\interfaces\igameinputdevice/igameinputdevice.md)  
[IGameInputReading::GetControllerAxisCount](../../igameinputreading/methods/igameinputreading_getcontrolleraxiscount.md)  
[IGameInputReading::GetControllerAxisState](../../igameinputreading/methods/igameinputreading_getcontrolleraxisstate.md)  
[IGameInputDevice](./igameinputdevice_getsupportedlightinggroups.md)  

## Version History

| Version | Changes |
| --- | --- |
| **v4** | Introduced. |



