---
author: AlexYatskov
description: Gets the lighting groups in which the input device has controllable lamps.
edited: 10/21/2026
kindex: GetSupportedLightingGroups
ms.author: alyatsko
ms.date: 10/21/2026
ms.topic: reference
permissioned-type: public
title: IGameInputDevice::GetSupportedLightingGroups
---

# IGameInputDevice::GetSupportedLightingGroups

Gets the lighting groups in which the input device has controllable lamps.

## Syntax

```cpp
GameInputLightingGroups GetSupportedLightingGroups();
```

### Parameters

This method has no parameters.

### Return value

Type: [GameInputLightingGroups](../../../enums/gameinputlightinggroups.md)

A combination of `GameInputLightingGroups` flags for every named lighting group that contains at least one lamp on the device. Returns `GameInputLightingGroupUnknown` (0) if the device has no lamps in any named group.

## Remarks

Each flag in the returned value identifies a named group of lamps, such as `GameInputLightingGroupFaceButtons` or `GameInputLightingGroupCenterLight`, that you can address with [IGameInputDevice::SetLightingColor](../reference\input\gameinput\interfaces\igameinputdevice/igameinputdevice.md). The method never reports `GameInputLightingGroupUnknown` as a group, because its value is 0.

A device can have lamps that don't belong to any named group. A return value of 0 therefore doesn't always mean that the device has no lamps. To determine whether a device supports lighting at all, check whether [IGameInputDevice::GetSupportedInput](../reference\input\gameinput\interfaces\igameinputdevice/igameinputdevice.md) includes `GameInputKindLighting`, or call [IGameInputDevice::GetSupportedLightingGroupSize](./igameinputdevice_getsupportedlightinggroups.md) with `GameInputLightingGroupAll`. To count lamps that aren't in a named group, call `GetSupportedLightingGroupSize` with `GameInputLightingGroupUnknown`.

The following example sets the face buttons to red and the center light to blue on devices that have those groups, and then applies the colors in a single update.

```cpp
void SetControllerLighting(IGameInputDevice* device) noexcept
{
    const GameInputLightingGroups groups = device->GetSupportedLightingGroups();

    if ((groups & GameInputLightingGroupFaceButtons) != 0)
    {
        device->SetLightingColor({ 255, 0, 0 }, GameInputLightingGroupFaceButtons);
    }

    if ((groups & GameInputLightingGroupCenterLight) != 0)
    {
        device->SetLightingColor({ 0, 0, 255 }, GameInputLightingGroupCenterLight);
    }

    device->ApplyLightingColors();
}
```

The set of supported lighting groups doesn't change for the lifetime of the device object.

> [!NOTE]
> Lighting support depends on the device and the platform. Currently, GameInput supports lighting on Windows Dynamic Lighting (LampArray) devices and on the lightbar of DualSense controllers.

## Requirements

**Header:** GameInput.h

**Library:** gameinput.lib

**Supported platforms:** Windows, XBOX One family consoles and XBOX Series consoles

## See also

[Overview of GameInput](../features\common\input\overviews/input-overview.md)  
[IGameInputDevice](./igameinputdevice_getsupportedlightinggroups.md)  
[GameInputLightingGroups](../../../enums/gameinputlightinggroups.md)  
[IGameInputDevice::GetSupportedLightingGroupSize](./igameinputdevice_getsupportedlightinggroups.md)  
[IGameInputDevice::SetLightingColor](../reference\input\gameinput\interfaces\igameinputdevice/igameinputdevice.md)  
[IGameInputDevice::ApplyLightingColors](../reference\input\gameinput\interfaces\igameinputdevice/igameinputdevice.md)  
[IGameInputDevice::ApplyLightingSystemDefault](../reference\input\gameinput\interfaces\igameinputdevice/igameinputdevice.md)

## Version History

| Version | Changes |
| --- | --- |
| **v4** | Introduced. |



