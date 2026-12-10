---
author: AlexYatskov
description: Indicates whether the input device is currently connected.
edited: 10/21/2026
kindex: IsConnected
ms.author: alyatsko
ms.date: 10/21/2026
ms.topic: reference
permissioned-type: public
title: IGameInputDevice::IsConnected
---

# IGameInputDevice::IsConnected

Indicates whether the input device is currently connected.

## Syntax

```cpp
bool IsConnected();
```

### Parameters

This method has no parameters.

### Return value

Type: bool

`true` if the device is currently connected; otherwise, `false`.

## Remarks

An `IGameInputDevice` object remains valid after the physical device disconnects, so your application can keep a reference to it. While the device is disconnected, `IsConnected` returns `false`, and the device doesn't produce new readings. If the device reconnects with the same device ID (see [IGameInputDevice::GetDeviceId](../reference\input\gameinput\interfaces\igameinputdevice/igameinputdevice.md)), GameInput reuses the same device object, and `IsConnected` returns `true` again.

To be notified when a device connects or disconnects instead of polling this method, register a device callback by calling [IGameInput::RegisterDeviceCallback](../../igameinput/methods/igameinput_registerdevicecallback.md). The callback receives the `GameInputDeviceEventConnected` and `GameInputDeviceEventDisconnected` values of [GameInputDeviceEvent](../../../enums/gameinputdeviceevent.md).

In GameInput v3 and earlier, you checked for the `GameInputDeviceConnected` flag in the value returned by [IGameInputDevice::GetDeviceStatus](../../../deprecated/interfaces/igameinputdevice/methods/igameinputdevice_getdevicestatus.md).

## Requirements

**Header:** GameInput.h

**Library:** gameinput.lib

**Supported platforms:** Windows, XBOX One family consoles and XBOX Series consoles

## See also

[Overview of GameInput](../features\common\input\overviews/input-overview.md)  
[IGameInputDevice](./igameinputdevice_getsupportedlightinggroups.md)  
[GameInputDeviceEvent](../../../enums/gameinputdeviceevent.md)  
[IGameInput::RegisterDeviceCallback](../../igameinput/methods/igameinput_registerdevicecallback.md)

## Version History

| Version | Changes |
| --- | --- |
| **v4** | Introduced. |



