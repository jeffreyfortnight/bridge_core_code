---
author: AlexYatskov
description: Describes a single contact on a touch surface of an input device.
edited: 10/21/2026
kindex: GameInputTouchContact
ms.author: alyatsko
ms.date: 10/21/2026
ms.topic: reference
permissioned-type: public
title: GameInputTouchContact
---

# GameInputTouchContact

Describes a single contact, such as a finger, on a touch surface of an input device.

## Syntax

```cpp
struct GameInputTouchContact
{
    uint64_t contactId;
    int32_t screenX;
    int32_t screenY;
    uint32_t padX;
    uint32_t padY;
};
```

### Members

*contactId*\
Type: uint64_t

Identifier of the contact. The identifier stays the same in consecutive readings for as long as the contact remains on the surface, so it can be used to track a contact across readings.

*screenX*\
Type: int32_t

Horizontal position of the contact in screen coordinates. Only meaningful when the surface type is `GameInputTouchSurfaceTypeTouchscreen`; zero for other surface types.

*screenY*\
Type: int32_t

Vertical position of the contact in screen coordinates. Only meaningful when the surface type is `GameInputTouchSurfaceTypeTouchscreen`; zero for other surface types.

*padX*\
Type: uint32_t

Horizontal position of the contact on the touch surface, in the range 0 to `padWidth` - 1 of the surface's [GameInputTouchSurfaceInfo](./gameinputtouchsurfaceinfo.md).

*padY*\
Type: uint32_t

Vertical position of the contact on the touch surface, in the range 0 to `padHeight` - 1 of the surface's [GameInputTouchSurfaceInfo](./gameinputtouchsurfaceinfo.md).

## Remarks

This structure is filled by [IGameInputReading::GetTouchSurfaceState](../interfaces/igameinputreading/methods/igameinputreading_gettouchsurfacestate.md). Each element describes one contact on the touch surface that's identified by the *surfaceIndex* parameter of that method.

To get the dimensions and type of the surface, call [IGameInputDevice::GetTouchSurfaceInfo](../interfaces/igameinputdevice/methods/igameinputdevice_gettouchsurfaceinfo.md) with the same surface index. Divide `padX` and `padY` by the `padWidth` and `padHeight` members of [GameInputTouchSurfaceInfo](./gameinputtouchsurfaceinfo.md) to get positions that are independent of the surface resolution.

## Requirements

**Header:** GameInput.h

**Supported platforms:** Windows, XBOX One family consoles and XBOX Series consoles

## See also

[Overview of GameInput](../features\common\input\overviews/input-overview.md)  
[GameInput](../reference\input\gameinput/gameinput_members.md)  
[GameInputTouchSurfaceInfo](./gameinputtouchsurfaceinfo.md)  
[GameInputTouchSurfaceType](../enums/gameinputtouchsurfacetype.md)  
[IGameInputReading::GetTouchSurfaceState](../interfaces/igameinputreading/methods/igameinputreading_gettouchsurfacestate.md)  
[IGameInputReading::GetTouchContactCount](../interfaces/igameinputreading/methods/igameinputreading_gettouchcontactcount.md)  

## Version History

| Version | Changes |
| --- | --- |
| **v4** | Introduced. |



