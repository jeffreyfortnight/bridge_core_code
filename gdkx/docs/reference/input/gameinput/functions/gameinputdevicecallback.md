---
ms.author: alyatsko
author: AlexYatskov
description: Title-defined callback for device events, such as device connection and disconnection.
edited: 10/21/2026
kindex: GameInputDeviceCallback
ms.date: 10/21/2026
ms.topic: reference
permissioned-type: public
title: GameInputDeviceCallback
---

# GameInputDeviceCallback

Title-defined callback for device events, such as device connection and disconnection. This function is registered with [IGameInput::RegisterDeviceCallback](../interfaces/igameinput/methods/igameinput_registerdevicecallback.md). This function is triggered by the conditions set from the registration function.

## Syntax

```cpp
void GameInputDeviceCallback(
    GameInputCallbackToken callbackToken,
    void* context,
    GameInputDeviceEvent deviceEvent,
    IGameInputDevice* device
);
```

### Parameters

*callbackToken* &nbsp;&nbsp;\_In\_\
Type: GameInputCallbackToken

Callback token for the registered function. Token returned by [IGameInput::RegisterDeviceCallback](../interfaces/igameinput/methods/igameinput_registerdevicecallback.md).

*context* &nbsp;&nbsp;\_In\_\
Type: void*

The context passed to [IGameInput::RegisterDeviceCallback](../interfaces/igameinput/methods/igameinput_registerdevicecallback.md).

*deviceEvent* &nbsp;&nbsp;\_In\_\
Type: [GameInputDeviceEvent](../enums/gameinputdeviceevent.md)

The event that triggered the callback.

*device* &nbsp;&nbsp;\_In\_\
Type: [IGameInputDevice](../interfaces/igameinputdevice/igameinputdevice.md)*

Device which triggered the callback.

### Return value

This callback function doesn't return a value.

## Remarks

Handle each [GameInputDeviceEvent](../enums/gameinputdeviceevent.md) value explicitly. Don't treat every event other than `GameInputDeviceEventConnected` as a disconnection, because property update events such as `GameInputDeviceEventKeyboardLayoutUpdated` are also delivered for connected devices. Ignore event values that your application doesn't recognize.

To check whether a device is currently connected outside of a callback, call [IGameInputDevice::IsConnected](../interfaces/igameinputdevice/methods/igameinputdevice_isconnected.md).

For an example, see [IGameInput::RegisterDeviceCallback](../interfaces/igameinput/methods/igameinput_registerdevicecallback.md).

## Requirements

**Header:** GameInput.h

**Supported platforms:** Windows, XBOX One family consoles and XBOX Series consoles

## See also

[Input API Overview](../features\common\input\overviews/input-overview.md)  
[GameInput](../reference\input\gameinput/gameinput_members.md)  
[IGameInput::RegisterDeviceCallback](../interfaces/igameinput/methods/igameinput_registerdevicecallback.md)  

## Version History

| Version | Changes |
| --- | --- |
| **v4** | Replaced the `timestamp`, `currentStatus`, and `previousStatus` parameters with a single `deviceEvent` parameter. Reordered the `device` parameter to follow `deviceEvent`. |
| **v0** | Introduced. |

## Appendix: Previous versions

### v0, v1, v2, v3

```cpp
void GameInputDeviceCallback(
    GameInputCallbackToken callbackToken,
    void* context,
    IGameInputDevice* device,
    uint64_t timestamp,
    GameInputDeviceStatus currentStatus,
    GameInputDeviceStatus previousStatus
);
```

*timestamp* &nbsp;&nbsp;\_In\_\
Type: uint64_t

Microsecond timestamp denoting when the status change occurred.

*currentStatus* &nbsp;&nbsp;\_In\_\
Type: [GameInputDeviceStatus](../deprecated/enums/gameinputdevicestatus.md)

Current connection and input status of the device.

*previousStatus* &nbsp;&nbsp;\_In\_\
Type: [GameInputDeviceStatus](../deprecated/enums/gameinputdevicestatus.md)

Previous connection and input status of the device.



