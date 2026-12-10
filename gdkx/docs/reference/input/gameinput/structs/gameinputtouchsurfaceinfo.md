---
author: AlexYatskov
description: Describes the properties of a touch surface on an input device.
edited: 10/21/2026
kindex: GameInputTouchSurfaceInfo
ms.author: alyatsko
ms.date: 10/21/2026
ms.topic: reference
permissioned-type: public
title: GameInputTouchSurfaceInfo
---

# GameInputTouchSurfaceInfo

Describes the properties of a touch surface on an input device.

## Syntax

```cpp
struct GameInputTouchSurfaceInfo
{
    uint32_t maxContactCount;
    uint32_t padWidth;
    uint32_t padHeight;
    GameInputTouchSurfaceType type;
};
```

### Members

*maxContactCount*\
Type: uint32_t

Maximum number of simultaneous contacts that the surface can report. Use this value to size the array passed to [IGameInputReading::GetTouchSurfaceState](../interfaces/igameinputreading/methods/igameinputreading_gettouchsurfacestate.md).

*padWidth*\
Type: uint32_t

Width of the surface in device units. The `padX` member of [GameInputTouchContact](./gameinputtouchcontact.md) is in the range 0 to `padWidth` - 1.

*padHeight*\
Type: uint32_t

Height of the surface in device units. The `padY` member of [GameInputTouchContact](./gameinputtouchcontact.md) is in the range 0 to `padHeight` - 1.

*type*\
Type: [GameInputTouchSurfaceType](../enums/gameinputtouchsurfacetype.md)

Type of the touch surface, such as a touchscreen or a touchpad.

## Remarks

This structure is filled by [IGameInputDevice::GetTouchSurfaceInfo](../interfaces/igameinputdevice/methods/igameinputdevice_gettouchsurfaceinfo.md). Call [IGameInputDevice::GetTouchSurfaceCount](../interfaces/igameinputdevice/methods/igameinputdevice_gettouchsurfacecount.md) to get the number of touch surfaces on a device. A surface index used with `GetTouchSurfaceInfo` identifies the same surface in [IGameInputReading::GetTouchContactCount](../interfaces/igameinputreading/methods/igameinputreading_gettouchcontactcount.md) and [IGameInputReading::GetTouchSurfaceState](../interfaces/igameinputreading/methods/igameinputreading_gettouchsurfacestate.md).

If a device doesn't report the resolution of a surface, `padWidth` and `padHeight` can be set to a large normalized range rather than physical units. Treat the pad dimensions as a coordinate space, not as a physical size.

## Requirements

**Header:** GameInput.h

**Supported platforms:** Windows, XBOX One family consoles and XBOX Series consoles

## See also

[Overview of GameInput](../features\common\input\overviews/input-overview.md)  
[GameInput](../reference\input\gameinput/gameinput_members.md)  
[GameInputTouchContact](./gameinputtouchcontact.md)  
[GameInputTouchSurfaceType](../enums/gameinputtouchsurfacetype.md)  
[IGameInputDevice::GetTouchSurfaceInfo](../interfaces/igameinputdevice/methods/igameinputdevice_gettouchsurfaceinfo.md)  

## Version History

| Version | Changes |
| --- | --- |
| **v4** | Introduced. |



