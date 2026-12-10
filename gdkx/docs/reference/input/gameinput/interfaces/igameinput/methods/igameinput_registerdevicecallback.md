---
ms.author: alyatsko
author: AlexYatskov
description: IGameInput::RegisterDeviceCallback API reference.
edited: 10/21/2026
kindex: IGameInput::RegisterDeviceCallback
ms.date: 10/21/2026
ms.topic: reference
permissioned-type: public
title: IGameInput::RegisterDeviceCallback
---

# IGameInput::RegisterDeviceCallback

Registers a [GameInputDeviceCallback](../../../functions/gameinputdevicecallback.md) function to be called for device events, such as when a device is connected to or disconnected from the system, or when certain properties of a device change.

## Syntax

```cpp
HRESULT RegisterDeviceCallback(
    IGameInputDevice* device,
    GameInputKind inputKind,
    void* context,
    GameInputDeviceCallback callbackFunc,
    GameInputCallbackToken* callbackToken
);
```

### Parameters

*device* &nbsp;&nbsp;\_In\_opt\_\
Type: [IGameInputDevice](../../igameinputdevice/igameinputdevice.md)*

Limits registered callback to only trigger for a specific device. Pass `nullptr` to receive events for all devices.

*inputKind* &nbsp;&nbsp;\_In\_\
Type: [GameInputKind](../../../enums/gameinputkind.md)

Limits registered callback to only trigger for devices that support at least one of the specified types of input.

*context* &nbsp;&nbsp;\_In\_opt\_\
Type: void*

Some object which provides relevant information for the callback function. Typically the calling object.

*callbackFunc* &nbsp;&nbsp;\_In\_\
Type: [GameInputDeviceCallback](../../../functions/gameinputdevicecallback.md)

The title-defined callback to register for device events.

*callbackToken* &nbsp;&nbsp;\_Out\_opt\_ \_Result\_zeroonfailure\_\
Type: GameInputCallbackToken*

Token identifying the registered callback function. This token is used to identify the registered function when you need to unregister the callback function with [IGameInput::UnregisterCallback](./igameinput_unregistercallback.md).

### Return value

Type: HRESULT

Function result.

## Remarks

The function registered by **IGameInput::RegisterDeviceCallback** is called with a [GameInputDeviceEvent](../../../enums/gameinputdeviceevent.md) value that describes what happened to the device:

| Event | Meaning |
| --- | --- |
| `GameInputDeviceEventConnected` | The device was connected. Also reported once for every matching device that is already connected when the callback is registered. |
| `GameInputDeviceEventDisconnected` | The device was disconnected. |
| `GameInputDeviceEventKeyboardLayoutUpdated` | The keyboard layout of the device changed. Call [IGameInputDevice::GetKeyboardInfo](../../igameinputdevice/methods/igameinputdevice_getkeyboardinfo.md) to get the new layout. |
| `GameInputDeviceEventHapticInfoUpdated` | The haptic information of the device changed. Call [IGameInputDevice::GetHapticInfo](../../igameinputdevice/methods/igameinputdevice_gethapticinfo.md) to get the new information. |
| `GameInputDeviceEventXInputIndexUpdated` | The XInput user index of the device changed. Call [IGameInputDevice::GetXInputDeviceIndex](../../igameinputdevice/methods/igameinputdevice_getxinputdeviceindex.md) to get the new index. |

Handle each event explicitly. Don't treat every event other than `GameInputDeviceEventConnected` as a disconnection, because property update events are also delivered for connected devices.

Device enumeration is always asynchronous. After the callback is registered, the callback is called with `GameInputDeviceEventConnected` for each matching device that's already connected, followed by subsequent events as they occur. Combining device enumeration with subsequent events into a single registration avoids race conditions between enumeration and connection changes.

To stop receiving events, call [IGameInput::UnregisterCallback](./igameinput_unregistercallback.md). After **UnregisterCallback** returns from a thread other than the dispatcher thread, the callback is not running and will not be called again, and the *context* is safe to free.

The following C++ sample demonstrates how to track connected gamepads and keyboards.

```cpp
Microsoft::WRL::ComPtr<IGameInput> gameInput;
GameInputCallbackToken deviceCallbackToken = 0;

void CALLBACK OnDeviceEvent(
    _In_ GameInputCallbackToken callbackToken,
    _In_ void* context,
    _In_ GameInputDeviceEvent deviceEvent,
    _In_ IGameInputDevice* device) noexcept
{
    switch (deviceEvent)
    {
    case GameInputDeviceEventConnected:
        // Application-specific code to handle the device connection
        break;

    case GameInputDeviceEventDisconnected:
        // Application-specific code to handle the device disconnection
        break;

    case GameInputDeviceEventKeyboardLayoutUpdated:
        // Refresh any cached keyboard layout information
        break;

    default:
        // Ignore other events
        break;
    }
}

HRESULT StartMonitoringDevices() noexcept
{
    return gameInput->RegisterDeviceCallback(
        nullptr,                                      // Don't filter to events from a specific device
        GameInputKindGamepad | GameInputKindKeyboard, // Listen for gamepad and keyboard events
        nullptr,                                      // No callback context parameter
        OnDeviceEvent,                                // Callback function
        &deviceCallbackToken);                        // Generated token
}

void StopMonitoringDevices() noexcept
{
    if (deviceCallbackToken != 0)
    {
        gameInput->UnregisterCallback(deviceCallbackToken);
        deviceCallbackToken = 0;
    }
}
```

## Requirements

**Header:** GameInput.h

**Library:** gameinput.lib

**Supported platforms:** Windows, XBOX One family consoles and XBOX Series consoles

## See also

[Input API Overview](../features\common\input\overviews/input-overview.md)  
[IGameInput](./igameinputdevice_getsupportedlightinggroups.md)  
[IGameInput::UnregisterCallback](./igameinput_unregistercallback.md)  
[GameInputDeviceEvent](../../../enums/gameinputdeviceevent.md)  

## Version History

| Version | Changes |
| --- | --- |
| **v4** | Removed the `statusFilter` and `enumerationKind` parameters. Device enumeration is always asynchronous. The callback receives a `GameInputDeviceEvent` instead of device status values. |
| **v0** | Introduced. |

## Appendix: Previous versions

### v0, v1, v2, v3

```cpp
HRESULT RegisterDeviceCallback(
    IGameInputDevice* device,
    GameInputKind inputKind,
    GameInputDeviceStatus statusFilter,
    GameInputEnumerationKind enumerationKind,
    void* context,
    GameInputDeviceCallback callbackFunc,
    GameInputCallbackToken* callbackToken
);
```

*statusFilter* &nbsp;&nbsp;\_In\_\
Type: [GameInputDeviceStatus](../../../deprecated/enums/gameinputdevicestatus.md)

Limits registered callback to only trigger for specific types of device status changes.

*enumerationKind* &nbsp;&nbsp;\_In\_\
Type: [GameInputEnumerationKind](../../../deprecated/enums/gameinputenumerationkind.md)

Determines whether devices will be enumerated and if the function will wait for enumeration to complete. A blocking enumeration calls all initial callbacks before **RegisterDeviceCallback** returns.

The callback function had a different signature in these versions. For details, see [GameInputDeviceCallback](gameinputdevicecallback.md#appendix-previous-versions).



