---
author: AlexYatskov
description: Retrieves the number of contacts on a touch surface in an input reading.
edited: 10/21/2026
kindex: GetTouchContactCount
ms.author: alyatsko
ms.date: 10/21/2026
ms.topic: reference
permissioned-type: public
title: IGameInputReading::GetTouchContactCount
---

# IGameInputReading::GetTouchContactCount

Retrieves the number of contacts on a touch surface in an input reading.

## Syntax

```cpp
uint32_t GetTouchContactCount(
    uint32_t surfaceIndex
);
```

### Parameters

*surfaceIndex* &nbsp;&nbsp;\_In\_\
Type: uint32_t

Index of the touch surface. Must be less than the value returned by [IGameInputDevice::GetTouchSurfaceCount](../../igameinputdevice/methods/igameinputdevice_gettouchsurfacecount.md).

### Return value

Type: uint32_t

The number of contacts on the touch surface in this reading. Returns 0 if the reading doesn't contain touch data or if *surfaceIndex* isn't a valid surface index.

## Remarks

Use this method to size the array that's passed to [IGameInputReading::GetTouchSurfaceState](./igameinputreading_gettouchsurfacestate.md). Calling `GetTouchSurfaceState` with a null contact array also returns the number of contacts. To allocate an array that's large enough for any reading, use the `maxContactCount` member of [GameInputTouchSurfaceInfo](../../../structs/gameinputtouchsurfaceinfo.md).

Readings that contain touch data include `GameInputKindTouch` in [IGameInputReading::GetInputKind](./igameinputreading_getinputkind.md).

> [!NOTE]
> Touch support depends on the device and the platform.

## Requirements

**Header:** GameInput.h

**Library:** gameinput.lib

**Supported platforms:** Windows, XBOX One family consoles and XBOX Series consoles

## See also

[Overview of GameInput](../features\common\input\overviews/input-overview.md)  
[IGameInputReading](./igameinputreading_getarcadestickstate.md)  
[IGameInputReading::GetTouchSurfaceState](./igameinputreading_gettouchsurfacestate.md)  
[IGameInputDevice::GetTouchSurfaceInfo](../../igameinputdevice/methods/igameinputdevice_gettouchsurfaceinfo.md)  
[GameInputTouchContact](../../../structs/gameinputtouchcontact.md)  

## Version History

| Version | Changes |
| --- | --- |
| **v4** | Introduced. |



