---
author: AlexYatskov
description: Registers a callback function when a keyboard layout is changed (removed in v4).
edited: 10/21/2026
kindex: IGameInput::RegisterKeyboardLayoutCallback
ms.author: alyatsko
ms.date: 10/21/2026
ms.topic: reference
permissioned-type: public
title: IGameInput::RegisterKeyboardLayoutCallback (Deprecated)
---

# IGameInput::RegisterKeyboardLayoutCallback

> [!WARNING]
> **Deprecated.** This method was removed in GameInput v4 and is not available in the current API. Handle the `GameInputDeviceEventKeyboardLayoutUpdated` [device event](../reference\input\gameinput\enums/gameinputdeviceevent.md) and call [IGameInputDevice::GetKeyboardInfo](../reference\input\gameinput\interfaces\igameinputdevice\methods/igameinputdevice_getkeyboardinfo.md) to get the new layout instead.

Registers a callback function when a keyboard layout is changed.


## Syntax

```cpp
HRESULT RegisterKeyboardLayoutCallback(
    IGameInputDevice* device,
    void* context,
    GameInputKeyboardLayoutCallback callbackFunc,
    GameInputCallbackToken* callbackToken
);
```

### Parameters

*device* &nbsp;&nbsp;\_In\_opt\_\
Type: IGameInputDevice*

Optionally limits registered callback to trigger a specific device.

*context* &nbsp;&nbsp;\_In\_opt\_\
Type: void*

An object that provides relevant information for the callback function. Typically, it is the calling object.

*callbackFunc* &nbsp;&nbsp;\_In\_\
Type: [GameInputKeyboardLayoutCallback](../../../functions/gameinputkeyboardlayoutcallback.md)

Title-defined callback function that is called when the keyboard layout is changed.

*callbackToken* &nbsp;&nbsp;\_Result\_zeroonfailure\_\
Type: GameInputCallbackToken*

Token identifying the registered callback function. This token is used to identify the registered function if you need to cancel or unregister the callback function.

### Return value

Type: HRESULT

Function result.

## Remarks

The `RegisterKeyboardLayoutCallback` method registers a callback function when a keyboard layout is changed. For related information, see the [IGameInput::UnregisterCallback](../reference\input\gameinput\interfaces\igameinput\methods/igameinput_unregistercallback.md) and [IGameInput::StopCallback](./igameinput_stopcallback.md) methods. For intermediate and advanced use-cases of the GameInput API, see [Advanced GameInput topics](../features\common\input\advanced/input-advanced-topics.md).

## Requirements

The `RegisterKeyboardLayoutCallback` method registers a callback function when a keyboard layout is changed. For related information, see the [IGameInput::UnregisterCallback](../reference\input\gameinput\interfaces\igameinput\methods/igameinput_unregistercallback.md) and [IGameInput::StopCallback](./igameinput_stopcallback.md) methods. For intermediate and advanced use-cases of the GameInput API, see [Advanced GameInput topics](../features\common\input\advanced/input-advanced-topics.md).

**Header:** GameInput.h

## See also

[Deprecated GameInput API members](../reference\input\gameinput\deprecated/gameinput_deprecated_members.md)  
[GameInputDeviceEvent](../reference\input\gameinput\enums/gameinputdeviceevent.md)  
[IGameInputDevice::GetKeyboardInfo](../reference\input\gameinput\interfaces\igameinputdevice\methods/igameinputdevice_getkeyboardinfo.md)  
[Overview of GameInput](../features\common\input\overviews/input-overview.md)  
[IGameInput](../reference\input\gameinput\interfaces\igameinput/igameinput.md)

## Version History

| Version | Changes |
| --- | --- |
| **v4** | Removed. |
| **v0** | Introduced. |


