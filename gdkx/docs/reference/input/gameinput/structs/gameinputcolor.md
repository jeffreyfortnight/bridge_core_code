---
author: AlexYatskov
description: Describes a color used to light the lamps on an input device.
edited: 10/21/2026
kindex: GameInputColor
ms.author: alyatsko
ms.date: 10/21/2026
ms.topic: reference
permissioned-type: public
title: GameInputColor
---

# GameInputColor

Describes a color used to light the lamps on an input device.

## Syntax

```cpp
struct GameInputColor
{
    uint8_t r;
    uint8_t g;
    uint8_t b;
};
```

### Members

*r*\
Type: uint8_t

Intensity of the red component, from 0 (off) to 255 (full intensity).

*g*\
Type: uint8_t

Intensity of the green component, from 0 (off) to 255 (full intensity).

*b*\
Type: uint8_t

Intensity of the blue component, from 0 (off) to 255 (full intensity).

## Remarks

This structure is passed to [IGameInputDevice::SetLightingColor](../interfaces/igameinputdevice/methods/igameinputdevice_setlightingcolor.md) to stage a color for a selection of lamps. Staged colors are sent to the device when [IGameInputDevice::ApplyLightingColors](../interfaces/igameinputdevice/methods/igameinputdevice_applylightingcolors.md) is called. A color of `{ 0, 0, 0 }` turns the selected lamps off.

The way a color is displayed depends on the device. Some lamps can't reproduce every color, and a device might approximate the requested color.

## Requirements

**Header:** GameInput.h

**Supported platforms:** Windows, XBOX One family consoles and XBOX Series consoles

## See also

[Overview of GameInput](../features\common\input\overviews/input-overview.md)  
[GameInput](../reference\input\gameinput/gameinput_members.md)  
[GameInputLightingGroups](../enums/gameinputlightinggroups.md)  
[IGameInputDevice::SetLightingColor](../interfaces/igameinputdevice/methods/igameinputdevice_setlightingcolor.md)  
[IGameInputDevice::ApplyLightingColors](../interfaces/igameinputdevice/methods/igameinputdevice_applylightingcolors.md)  

## Version History

| Version | Changes |
| --- | --- |
| **v4** | Introduced. |



