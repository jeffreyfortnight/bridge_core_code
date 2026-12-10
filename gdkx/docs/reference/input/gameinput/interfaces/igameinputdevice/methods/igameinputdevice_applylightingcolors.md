---
author: AlexYatskov
description: Sends all staged lighting colors to the input device in a single update.
edited: 10/21/2026
kindex: ApplyLightingColors
ms.author: alyatsko
ms.date: 10/21/2026
ms.topic: reference
permissioned-type: public
title: IGameInputDevice::ApplyLightingColors
---

# IGameInputDevice::ApplyLightingColors

Sends all staged lighting colors to the input device in a single update.

## Syntax

```cpp
void ApplyLightingColors();
```

### Parameters

This method has no parameters.

### Return value

Type: void

## Remarks

Colors that you set by calling [IGameInputDevice::SetLightingColor](../reference\input\gameinput\interfaces\igameinputdevice/igameinputdevice.md) are only staged; they don't change the lamps until you call `ApplyLightingColors`. This method sends the staged colors of every lamp to the device in a single write, so changes to several groups or lamps take effect at the same time.

Only lamps that have a staged color are updated. If no colors are staged, the call has no effect.

Staged colors remain in effect after they're applied. To change one group later, stage the new color for that group and call `ApplyLightingColors` again; the colors of the other lamps are preserved. To discard all staged colors and return the lamps to their default behavior, call [IGameInputDevice::ApplyLightingSystemDefault](../reference\input\gameinput\interfaces\igameinputdevice/igameinputdevice.md).

When the device disconnects, its staged colors are discarded. Calls on a disconnected device have no effect.

The following example sets the face buttons of a controller to red and its center light to blue, and then applies both colors in a single update.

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

> [!NOTE]
> Lighting support depends on the device and the platform. Currently, GameInput supports lighting on Windows Dynamic Lighting (LampArray) devices and on the lightbar of DualSense controllers.

## Requirements

**Header:** GameInput.h

**Library:** gameinput.lib

**Supported platforms:** Windows, XBOX One family consoles and XBOX Series consoles

## See also

[Overview of GameInput](../features\common\input\overviews/input-overview.md)  
[IGameInputDevice](./igameinputdevice_getsupportedlightinggroups.md)  
[IGameInputDevice::SetLightingColor](../reference\input\gameinput\interfaces\igameinputdevice/igameinputdevice.md)  
[IGameInputDevice::ApplyLightingSystemDefault](../reference\input\gameinput\interfaces\igameinputdevice/igameinputdevice.md)  
[IGameInputDevice::GetSupportedLightingGroups](./igameinputdevice_getsupportedlightinggroups.md)  
[GameInputColor](../../../structs/gameinputcolor.md)  
[GameInputLightingGroups](../../../enums/gameinputlightinggroups.md)

## Version History

| Version | Changes |
| --- | --- |
| **v4** | Introduced. |



