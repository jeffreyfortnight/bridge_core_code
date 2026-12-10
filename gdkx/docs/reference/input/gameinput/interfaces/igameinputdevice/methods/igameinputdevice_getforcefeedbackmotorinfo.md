---
author: AlexYatskov
description: Retrieves information about the force feedback motors on the device, such as their supported axes and effect types.
edited: 10/21/2026
kindex: GetForceFeedbackMotorInfo
ms.author: alyatsko
ms.date: 10/21/2026
ms.topic: reference
permissioned-type: public
title: IGameInputDevice::GetForceFeedbackMotorInfo
---

# IGameInputDevice::GetForceFeedbackMotorInfo

Retrieves information about the force feedback motors on the device, such as their supported axes and effect types.

## Syntax

```cpp
uint32_t GetForceFeedbackMotorInfo(
    uint32_t infoArrayCount,
    GameInputForceFeedbackMotorInfo* infoArray
);
```

### Parameters

*infoArrayCount* &nbsp;&nbsp;\_In\_\
Type: uint32_t

Number of elements in *infoArray*. To retrieve all force feedback motors, pass the value returned by [GetForceFeedbackMotorCount](../reference\input\gameinput\interfaces\igameinputdevice/igameinputdevice.md).

*infoArray* &nbsp;&nbsp;\_Out\_writes\_to\_opt\_(infoArrayCount, return)\
Type: [GameInputForceFeedbackMotorInfo](../../../structs/gameinputforcefeedbackmotorinfo.md)*

Pointer to an array that receives one structure per force feedback motor. Can be `nullptr`, in which case nothing is written and the method returns 0.

### Return value

Type: uint32_t

The number of elements written to *infoArray*. This is the smaller of *infoArrayCount* and the number of force feedback motors on the device, or 0 if *infoArray* is `nullptr` or the device has no force feedback motors.

## Remarks

Each element is a [GameInputForceFeedbackMotorInfo](../../../structs/gameinputforcefeedbackmotorinfo.md) structure that describes the axes the corresponding motor drives and the force feedback effect types it supports.

Call [GetForceFeedbackMotorCount](../reference\input\gameinput\interfaces\igameinputdevice/igameinputdevice.md) to get the number of force feedback motors, allocate an array of that size, and then call `GetForceFeedbackMotorInfo` to fill it. If *infoArrayCount* is smaller than the number of force feedback motors, only the first *infoArrayCount* elements are written. The force feedback motors of a device don't change while the device is connected, so you can query them once and cache the result.

Element *i* of the info array describes the motor that has motor index *i*. Use that index as the *motorIndex* parameter of [CreateForceFeedbackEffect](../reference\input\gameinput\interfaces\igameinputdevice/igameinputdevice.md), [IsForceFeedbackMotorPoweredOn](../reference\input\gameinput\interfaces\igameinputdevice/igameinputdevice.md), and [SetForceFeedbackMotorGain](../reference\input\gameinput\interfaces\igameinputdevice/igameinputdevice.md).

The following example shows how to retrieve the force feedback motors of a device.

```cpp
uint32_t motorCount = device->GetForceFeedbackMotorCount();
std::vector<GameInputForceFeedbackMotorInfo> motorInfo(motorCount);
motorInfo.resize(device->GetForceFeedbackMotorInfo(motorCount, motorInfo.data()));

for (uint32_t motorIndex = 0; motorIndex < motorInfo.size(); ++motorIndex)
{
    if (motorInfo[motorIndex].isConstantEffectSupported)
    {
        GameInputForceFeedbackParams params = {};
        params.kind = GameInputForceFeedbackConstant;
        // Fill in the remaining effect parameters...

        Microsoft::WRL::ComPtr<IGameInputForceFeedbackEffect> effect;
        device->CreateForceFeedbackEffect(motorIndex, &params, &effect);
    }
}
```

In GameInput v3 and earlier, this information was available from the `forceFeedbackMotorInfo` member of the [GameInputDeviceInfo](../../../deprecated/structs/gameinputdeviceinfo.md) structure returned by [IGameInputDevice::GetDeviceInfo](../../../deprecated/interfaces/igameinputdevice/methods/igameinputdevice_getdeviceinfo.md).

## Requirements

**Header:** GameInput.h

**Library:** gameinput.lib

**Supported platforms:** Windows, XBOX One family consoles and XBOX Series consoles

## See also

[Overview of GameInput](../features\common\input\overviews/input-overview.md)  
[GetForceFeedbackMotorCount](../reference\input\gameinput\interfaces\igameinputdevice/igameinputdevice.md)  
[GameInputForceFeedbackMotorInfo](../../../structs/gameinputforcefeedbackmotorinfo.md)  
[CreateForceFeedbackEffect](../reference\input\gameinput\interfaces\igameinputdevice/igameinputdevice.md)  
[IsForceFeedbackMotorPoweredOn](../reference\input\gameinput\interfaces\igameinputdevice/igameinputdevice.md)  
[SetForceFeedbackMotorGain](../reference\input\gameinput\interfaces\igameinputdevice/igameinputdevice.md)  
[Force feedback on GameInput](../features\common\input\advanced/input-forcefeedback.md)  
[IGameInputDevice](./igameinputdevice_getsupportedlightinggroups.md)  

## Version History

| Version | Changes |
| --- | --- |
| **v4** | Introduced. |



