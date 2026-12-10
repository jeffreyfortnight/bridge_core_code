---
author: AlexYatskov
description: Discards all staged lighting colors and returns the lamps on the input device to their default behavior.
edited: 10/21/2026
kindex: ApplyLightingSystemDefault
ms.author: alyatsko
ms.date: 10/21/2026
ms.topic: reference
permissioned-type: public
title: IGameInputDevice::ApplyLightingSystemDefault
---

# IGameInputDevice::ApplyLightingSystemDefault

Discards all staged lighting colors and returns the lamps on the input device to their default behavior.

## Syntax

```cpp
void ApplyLightingSystemDefault();
```

### Parameters

This method has no parameters.

### Return value

Type: void

## Remarks

Call this method when your application no longer needs to control the lighting of a device, for example when the player leaves a game mode that uses custom lighting. It discards every color that was staged by calling [IGameInputDevice::SetLightingColor](../reference\input\gameinput\interfaces\igameinputdevice/igameinputdevice.md) and releases control of the lamps, so that they return to the behavior that the system or the device provides by default. For devices whose protocol has no way to resume the default behavior, the lamps are turned off.

After calling this method, you can take control of the lamps again by staging new colors and calling [IGameInputDevice::ApplyLightingColors](../reference\input\gameinput\interfaces\igameinputdevice/igameinputdevice.md).

The following example restores the default lighting of a device.

```cpp
void RestoreDefaultLighting(IGameInputDevice* device) noexcept
{
    if ((device->GetSupportedInput() & GameInputKindLighting) != 0)
    {
        device->ApplyLightingSystemDefault();
    }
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
[IGameInputDevice::ApplyLightingColors](../reference\input\gameinput\interfaces\igameinputdevice/igameinputdevice.md)  
[GameInputLightingGroups](../../../enums/gameinputlightinggroups.md)

## Version History

| Version | Changes |
| --- | --- |
| **v4** | Introduced. |



