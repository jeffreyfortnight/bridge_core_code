---
author: AlexYatskov
description: Enumerates the types of touch surfaces on an input device.
edited: 10/21/2026
kindex: GameInputTouchSurfaceType
ms.author: alyatsko
ms.date: 10/21/2026
ms.topic: reference
permissioned-type: public
title: GameInputTouchSurfaceType
---

# GameInputTouchSurfaceType

Enumerates the types of touch surfaces on an input device.

## Syntax

```cpp
enum GameInputTouchSurfaceType
{
    GameInputTouchSurfaceTypeUnknown     = 0,
    GameInputTouchSurfaceTypeTouchscreen = 1,
    GameInputTouchSurfaceTypeTouchpad    = 2,
};
```

## Constants

| Constant | Description |
| --- | --- |
| GameInputTouchSurfaceTypeUnknown | The type of the touch surface is unknown. |
| GameInputTouchSurfaceTypeTouchscreen | The touch surface is a touchscreen, where touches correspond to locations on a display. |
| GameInputTouchSurfaceTypeTouchpad | The touch surface is a touchpad, such as the touchpad on a DualSense or DualShock 4 controller. |

## Remarks

This enumeration is used in the `type` member of the [GameInputTouchSurfaceInfo](../structs/gameinputtouchsurfaceinfo.md) structure, which is returned by [IGameInputDevice::GetTouchSurfaceInfo](../interfaces/igameinputdevice/methods/igameinputdevice_gettouchsurfaceinfo.md).

The surface type determines how to interpret the coordinates in a [GameInputTouchContact](../structs/gameinputtouchcontact.md) structure. The `screenX` and `screenY` members are only meaningful for a `GameInputTouchSurfaceTypeTouchscreen` surface. For other surface types they're set to zero, and only the `padX` and `padY` members are meaningful.

## Requirements

**Header:** GameInput.h

**Supported platforms:** Windows, XBOX One family consoles and XBOX Series consoles

## See also

[Overview of GameInput](../features\common\input\overviews/input-overview.md)  
[GameInput](../reference\input\gameinput/gameinput_members.md)  
[GameInputTouchSurfaceInfo](../structs/gameinputtouchsurfaceinfo.md)  
[GameInputTouchContact](../structs/gameinputtouchcontact.md)  
[IGameInputDevice::GetTouchSurfaceInfo](../interfaces/igameinputdevice/methods/igameinputdevice_gettouchsurfaceinfo.md)  

## Version History

| Version | Changes |
| --- | --- |
| **v4** | Introduced. |



