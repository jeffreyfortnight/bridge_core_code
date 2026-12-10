---
author: AlexYatskov
description: Gets the number of touch surfaces on the input device.
edited: 10/21/2026
kindex: GetTouchSurfaceCount
ms.author: alyatsko
ms.date: 10/21/2026
ms.topic: reference
permissioned-type: public
title: IGameInputDevice::GetTouchSurfaceCount
---

# IGameInputDevice::GetTouchSurfaceCount

Gets the number of touch surfaces on the input device.

## Syntax

```cpp
uint32_t GetTouchSurfaceCount();
```

### Parameters

This method has no parameters.

### Return value

Type: uint32_t

The number of touch surfaces on the device, or 0 if the device has no touch surfaces.

## Remarks

A touch surface is an area of the device that reports touch contacts, such as the touchpad on a DualSense or DualShock 4 controller. Devices with at least one touch surface include `GameInputKindTouch` in the value returned by [IGameInputDevice::GetSupportedInput](../reference\input\gameinput\interfaces\igameinputdevice/igameinputdevice.md).

Touch surfaces are identified by a zero-based index that's less than the value returned by this method. Use the index to get a description of the surface by calling [IGameInputDevice::GetTouchSurfaceInfo](../reference\input\gameinput\interfaces\igameinputdevice/igameinputdevice.md), and to read the contacts on the surface from a reading by calling [IGameInputReading::GetTouchSurfaceState](../../igameinputreading/methods/igameinputreading_gettouchsurfacestate.md).

The number of touch surfaces doesn't change for the lifetime of the device object.

> [!NOTE]
> Touch support depends on the device and the platform.

## Requirements

**Header:** GameInput.h

**Library:** gameinput.lib

**Supported platforms:** Windows, XBOX One family consoles and XBOX Series consoles

## See also

[Overview of GameInput](../features\common\input\overviews/input-overview.md)  
[IGameInputDevice](./igameinputdevice_getsupportedlightinggroups.md)  
[IGameInputDevice::GetTouchSurfaceInfo](../reference\input\gameinput\interfaces\igameinputdevice/igameinputdevice.md)  
[GameInputTouchSurfaceInfo](../../../structs/gameinputtouchsurfaceinfo.md)  
[IGameInputReading::GetTouchSurfaceState](../../igameinputreading/methods/igameinputreading_gettouchsurfacestate.md)

## Version History

| Version | Changes |
| --- | --- |
| **v4** | Introduced. |



