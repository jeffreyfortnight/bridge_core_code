---
author: AlexYatskov
description: Gets the family of input devices that the device belongs to.
edited: 10/21/2026
kindex: GetDeviceFamily
ms.author: alyatsko
ms.date: 10/21/2026
ms.topic: reference
permissioned-type: public
title: IGameInputDevice::GetDeviceFamily
---

# IGameInputDevice::GetDeviceFamily

Gets the family of input devices that the device belongs to.

## Syntax

```cpp
GameInputDeviceFamily GetDeviceFamily();
```

### Parameters

This method has no parameters.

### Return value

Type: [GameInputDeviceFamily](../../../enums/gameinputdevicefamily.md)

The family of the input device, such as `GameInputFamilyXboxOne`, `GameInputFamilyHid`, or `GameInputFamilyAggregate`. Returns `GameInputFamilyUnknown` if the family can't be determined.

## Remarks

The device family identifies the driver or protocol through which GameInput communicates with the device. It doesn't describe the kinds of input that the device provides. To determine that, use [IGameInputDevice::GetSupportedInput](../reference\input\gameinput\interfaces\igameinputdevice/igameinputdevice.md).

Aggregate devices created with [IGameInput::CreateAggregateDevice](../../igameinput/methods/igameinput_createaggregatedevice.md) report `GameInputFamilyAggregate`.

The device family doesn't change for the lifetime of the device object.

In GameInput v3 and earlier, this information was available from the `deviceFamily` member of the [GameInputDeviceInfo](../../../deprecated/structs/gameinputdeviceinfo.md) structure returned by [IGameInputDevice::GetDeviceInfo](../../../deprecated/interfaces/igameinputdevice/methods/igameinputdevice_getdeviceinfo.md).

## Requirements

**Header:** GameInput.h

**Library:** gameinput.lib

**Supported platforms:** Windows, XBOX One family consoles and XBOX Series consoles

## See also

[Overview of GameInput](../features\common\input\overviews/input-overview.md)  
[IGameInputDevice](./igameinputdevice_getsupportedlightinggroups.md)  
[GameInputDeviceFamily](../../../enums/gameinputdevicefamily.md)  
[IGameInputDevice::GetSupportedInput](../reference\input\gameinput\interfaces\igameinputdevice/igameinputdevice.md)

## Version History

| Version | Changes |
| --- | --- |
| **v4** | Introduced. |



