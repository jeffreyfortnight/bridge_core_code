---
author: AlexYatskov
description: Enables or disables delivery of input to the application while it is in the background.
edited: 10/21/2026
kindex: IGameInput::EnableBackgroundInput
ms.author: alyatsko
ms.date: 10/21/2026
ms.topic: reference
permissioned-type: public
title: IGameInput::EnableBackgroundInput
---

# IGameInput::EnableBackgroundInput

Enables or disables delivery of input to the application while it is in the background.

## Syntax

```cpp
void EnableBackgroundInput(
    bool enable
);
```

### Parameters

*enable* &nbsp;&nbsp;\_In\_\
Type: bool

`true` to receive input while the application doesn't have focus; `false` to receive input only while the application has focus.

### Return value

Type: void

This method doesn't return a value.

## Remarks

By default, GameInput delivers input to an application only while it's in the foreground and has focus. Call `EnableBackgroundInput(true)` to also receive input while another application has focus. Background input applies to all input kinds at once, including the Guide and Share system buttons that are reported through [IGameInputReading::GetSystemButtonState](../../igameinputreading/methods/igameinputreading_getsystembuttonstate.md). Call `EnableBackgroundInput(false)` to return to the default behavior.

This setting is primarily relevant on Windows, where several applications can run side by side and the focus can move between them.

This method replaces the [IGameInput::SetFocusPolicy](../../../deprecated/interfaces/igameinput/methods/igameinput_setfocuspolicy.md) method and the [GameInputFocusPolicy](../../../deprecated/enums/gameinputfocuspolicy.md) enumeration from earlier versions of GameInput. The exclusive foreground policies, which prevented other processes from receiving input, aren't available in GameInput v4.

On PC, when the GameInput runtime is sideloaded with the application, rather than installed on the system, enabling background input is ignored. For more information, see [GameInput sideloading](../features\common\input\overviews/input-agility-redistributable.md).

> [!NOTE]
> Many users run overlay applications that use the Guide button for menus and the Share button for screenshots. Consider whether your application needs to process system buttons while it's in the background.

## Requirements

**Header:** GameInput.h

**Library:** gameinput.lib

**Supported platforms:** Windows, XBOX One family consoles and XBOX Series consoles

## See also

[Overview of GameInput](../features\common\input\overviews/input-overview.md)  
[GameInput fundamentals](../features\common\input\overviews/input-fundamentals.md)  
[GameInput sideloading](../features\common\input\overviews/input-agility-redistributable.md)  
[IGameInput](./igameinputdevice_getsupportedlightinggroups.md)  
[IGameInput::SetFocusPolicy (Deprecated)](../../../deprecated/interfaces/igameinput/methods/igameinput_setfocuspolicy.md)  

## Version History

| Version | Changes |
| --- | --- |
| **v4** | Introduced. |



