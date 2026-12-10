---
author: AlexYatskov
description: Gets the number of force feedback motors on the device.
edited: 10/21/2026
kindex: GetForceFeedbackMotorCount
ms.author: alyatsko
ms.date: 10/21/2026
ms.topic: reference
permissioned-type: public
title: IGameInputDevice::GetForceFeedbackMotorCount
---

# IGameInputDevice::GetForceFeedbackMotorCount

Gets the number of force feedback motors on the device.

## Syntax

```cpp
uint32_t GetForceFeedbackMotorCount();
```

### Parameters

This method has no parameters.

### Return value

Type: uint32_t

The number of force feedback motors on the device, or 0 if the device doesn't support force feedback.

## Remarks

Force feedback motors are addressed by a zero-based motor index that must be less than the value returned by `GetForceFeedbackMotorCount`. Pass the motor index to [CreateForceFeedbackEffect](../reference\input\gameinput\interfaces\igameinputdevice/igameinputdevice.md), [IsForceFeedbackMotorPoweredOn](../reference\input\gameinput\interfaces\igameinputdevice/igameinputdevice.md), and [SetForceFeedbackMotorGain](../reference\input\gameinput\interfaces\igameinputdevice/igameinputdevice.md). Use [GetForceFeedbackMotorInfo](../reference\input\gameinput\interfaces\igameinputdevice/igameinputdevice.md) to find out which axes and effect types each motor supports. The number of motors doesn't change while the device is connected.

In GameInput v3 and earlier, this information was available from the `forceFeedbackMotorCount` member of the [GameInputDeviceInfo](../../../deprecated/structs/gameinputdeviceinfo.md) structure returned by [IGameInputDevice::GetDeviceInfo](../../../deprecated/interfaces/igameinputdevice/methods/igameinputdevice_getdeviceinfo.md).

## Requirements

**Header:** GameInput.h

**Library:** gameinput.lib

**Supported platforms:** Windows, XBOX One family consoles and XBOX Series consoles

## See also

[Overview of GameInput](../features\common\input\overviews/input-overview.md)  
[GetForceFeedbackMotorInfo](../reference\input\gameinput\interfaces\igameinputdevice/igameinputdevice.md)  
[CreateForceFeedbackEffect](../reference\input\gameinput\interfaces\igameinputdevice/igameinputdevice.md)  
[IsForceFeedbackMotorPoweredOn](../reference\input\gameinput\interfaces\igameinputdevice/igameinputdevice.md)  
[SetForceFeedbackMotorGain](../reference\input\gameinput\interfaces\igameinputdevice/igameinputdevice.md)  
[Force feedback on GameInput](../features\common\input\advanced/input-forcefeedback.md)  
[IGameInputDevice](./igameinputdevice_getsupportedlightinggroups.md)  

## Version History

| Version | Changes |
| --- | --- |
| **v4** | Introduced. |



