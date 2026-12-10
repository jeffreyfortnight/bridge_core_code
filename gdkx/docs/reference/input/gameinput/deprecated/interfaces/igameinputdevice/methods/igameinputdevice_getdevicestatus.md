---
author: AlexYatskov
description: Retrieves the current status of an input device (removed in v4).
edited: 10/21/2026
kindex: GetDeviceStatus
ms.author: alyatsko
ms.date: 10/21/2026
ms.topic: reference
permissioned-type: public
title: GetDeviceStatus (Deprecated)
---

# GetDeviceStatus

> [!WARNING]
> **Deprecated.** This method was removed in GameInput v4 and is not available in the current API. Use [IGameInputDevice::IsConnected](../reference\input\gameinput\interfaces\igameinputdevice\methods/igameinputdevice_isconnected.md) to check whether a device is connected, and handle [GameInputDeviceEvent](../reference\input\gameinput\enums/gameinputdeviceevent.md) values in the device callback to react to changes.

Retrieves the current status of an input device.

## Syntax

```cpp
GameInputDeviceStatus GetDeviceStatus();
```

### Parameters

This method has no parameters.

### Return value

Type: [GameInputDeviceStatus](../../../enums/gameinputdevicestatus.md)

The value returned is the enumeration type `GameInputDeviceStatus`. The value returned may be a combination of the enumerated flag values from [GameInputDeviceStatus](../../../enums/gameinputdevicestatus.md).

## Remarks

The returned [GameInputDeviceStatus](../../../enums/gameinputdevicestatus.md) enumeration defines whether the device is connected, and the types of input and output that may be transmitted between the game and the device. If the `GetDeviceStatus` method is called when the device has been disconnected from the system, the `GameInputDeviceNoStatus` value is returned. You can use the `GameInputDeviceStatus` enumeration as a filter for the [RegisterDeviceCallback](../reference\input\gameinput\interfaces\igameinput\methods/igameinput_registerdevicecallback.md) method to react to specific changes in a device's state.

## Requirements

**Header:** GameInput.h

## See also

[Deprecated GameInput API members](../reference\input\gameinput\deprecated/gameinput_deprecated_members.md)  
[IGameInputDevice::IsConnected](../reference\input\gameinput\interfaces\igameinputdevice\methods/igameinputdevice_isconnected.md)  
[GameInputDeviceEvent](../reference\input\gameinput\enums/gameinputdeviceevent.md)  
[Overview of GameInput](../features\common\input\overviews/input-overview.md)    
[GameInputDeviceStatus](../../../enums/gameinputdevicestatus.md)  
[RegisterDeviceCallback](../reference\input\gameinput\interfaces\igameinput\methods/igameinput_registerdevicecallback.md)    
[IGameInputDevice](../reference\input\gameinput\interfaces\igameinputdevice/igameinputdevice.md)

## Version History

| Version | Changes |
| --- | --- |
| **v4** | Removed. |
| **v0** | Introduced. |


