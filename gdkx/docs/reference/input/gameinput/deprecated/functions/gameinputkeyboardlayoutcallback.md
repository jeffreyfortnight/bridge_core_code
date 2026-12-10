---
author: AlexYatskov
description: Title-defined callback for keyboard layout change events (removed in v4).
edited: 10/21/2026
kindex: GameInputKeyboardLayoutCallback
ms.author: alyatsko
ms.date: 10/21/2026
ms.topic: reference
permissioned-type: public
title: GameInputKeyboardLayoutCallback (Deprecated)
---

# GameInputKeyboardLayoutCallback

> [!WARNING]
> **Deprecated.** This callback function was removed in GameInput v4 and is not available in the current API. Handle the `GameInputDeviceEventKeyboardLayoutUpdated` [device event](../../enums/gameinputdeviceevent.md) and call [IGameInputDevice::GetKeyboardInfo](../../interfaces/igameinputdevice/methods/igameinputdevice_getkeyboardinfo.md) to get the new layout instead.

Title-defined callback for the guide-button (pressed or released) event.

## Syntax

```cpp
void GameInputKeyboardLayoutCallback(
    GameInputCallbackToken callbackToken,
    void * context,
    IGameInputDevice * device,
    uint64_t timestamp,
    uint32_t currentLayout,
    uint32_t previousLayout
);
```

### Parameters

*callbackToken* &nbsp;&nbsp;\_In\_\
Type: GameInputCallbackToken

The callback token returned by [IGameInput::RegisterKeyboardLayoutCallback](../interfaces/igameinput/methods/igameinput_registerkeyboardlayoutcallback.md).

*context* &nbsp;&nbsp;\_In\_\
Type: void*

The title defined context passed to [IGameInput::RegisterKeyboardLayoutCallback](../interfaces/igameinput/methods/igameinput_registerkeyboardlayoutcallback.md).

*device* &nbsp;&nbsp;\_In\_\
Type: IGameInputDevice*

The device that triggered the event.

*timestamp* &nbsp;&nbsp;\_In\_\
Type: uint64_t

The microsecond timestamp associated with the event.

*currentLayout* &nbsp;&nbsp;\_In\_\
Type: uint32_t

The new/current keyboard layout.

*previousLayout* &nbsp;&nbsp;\_In\_\
Type: uint32_t

The previous keyboard layout.

### Return value

Type: void

## Remarks

The `GameInputKeyboardLayoutCallback` function is used by the title-defined callback when the keyboard layout changes. It is registered with the [IGameInput::RegisterKeyboardLayoutCallback](../interfaces/igameinput/methods/igameinput_registerkeyboardlayoutcallback.md) method. This function is triggered by the conditions set from the registration method. For more information, see [Advanced GameInput topics](../features\common\input\advanced/input-advanced-topics.md).

The `currentLayout` and `previousLayout` parameters contain the Keyboard Layout ID values that are identical to those provided by the [GetKeyboardLayoutName](/windows/win32/api/winuser/nf-winuser-getkeyboardlayoutnamea) function, but expressed as a 32-bit integer instead of a string.

## Requirements

**Header:** GameInput.h

**Library:** gameinput.lib

**Supported platforms:** Windows, XBOX One family consoles and XBOX Series consoles

## See also

[Deprecated GameInput API members](../reference\input\gameinput\deprecated/gameinput_deprecated_members.md)  
[GameInputDeviceEvent](../../enums/gameinputdeviceevent.md)  
[IGameInputDevice::GetKeyboardInfo](../../interfaces/igameinputdevice/methods/igameinputdevice_getkeyboardinfo.md)  
[Overview of GameInput](../features\common\input\overviews/input-overview.md)<br>
[GameInput](../reference\input\gameinput/gameinput_members.md)

## Version History

| Version | Changes |
| --- | --- |
| **v4** | Removed. |
| **v0** | Introduced. |


