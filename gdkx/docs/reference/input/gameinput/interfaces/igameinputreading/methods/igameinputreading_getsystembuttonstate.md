---
author: AlexYatskov
description: Retrieves the state of the system buttons, such as the Guide and Share buttons, from an input reading.
edited: 10/21/2026
kindex: GetSystemButtonState
ms.author: alyatsko
ms.date: 10/21/2026
ms.topic: reference
permissioned-type: public
title: IGameInputReading::GetSystemButtonState
---

# IGameInputReading::GetSystemButtonState

Retrieves the state of the system buttons, such as the Guide and Share buttons, from an input reading.

## Syntax

```cpp
bool GetSystemButtonState(
    GameInputSystemButtons* buttons
);
```

### Parameters

*buttons* &nbsp;&nbsp;\_Out\_\
Type: [GameInputSystemButtons](../../../enums/gameinputsystembuttons.md)*

Receives the set of system buttons that are pressed in this reading.

### Return value

Type: bool

Returns `true` if the reading contains system button state. Returns `false` if it doesn't, in which case *buttons* is set to `GameInputSystemButtonNone`.

## Remarks

In GameInput v4, system buttons are an ordinary input kind, `GameInputKindSystemButton`. Every reading from a device that has system buttons includes `GameInputKindSystemButton` in [IGameInputReading::GetInputKind](./igameinputreading_getinputkind.md), and `GetSystemButtonState` returns the current state of those buttons in the same way that [IGameInputReading::GetGamepadState](./igameinputreading_getgamepadstate.md) returns the state of the gamepad buttons. To find out which system buttons a device has, call [IGameInputDevice::GetSupportedSystemButtons](../../igameinputdevice/methods/igameinputdevice_getsupportedsystembuttons.md).

The reading reports which buttons are pressed, not press or release events. To detect a press or a release, compare the state with the state from the previous reading.

This method replaces the [IGameInput::RegisterSystemButtonCallback](../../../deprecated/interfaces/igameinput/methods/igameinput_registersystembuttoncallback.md) method from earlier versions of GameInput. Use [IGameInput::RegisterReadingCallback](../../igameinput/methods/igameinput_registerreadingcallback.md) with `GameInputKindSystemButton`, or poll with [IGameInput::GetCurrentReading](../../igameinput/methods/igameinput_getcurrentreading.md), to receive system button input.

System button input is delivered only while the application has focus, unless background input is enabled with [IGameInput::EnableBackgroundInput](../../igameinput/methods/igameinput_enablebackgroundinput.md).

The following example shows how to detect a new press of the Guide button.

```cpp
Microsoft::WRL::ComPtr<IGameInput> gameInput;
GameInputSystemButtons previousButtons = GameInputSystemButtonNone;

void PollGuideButton() noexcept
{
    Microsoft::WRL::ComPtr<IGameInputReading> reading;
    if (SUCCEEDED(gameInput->GetCurrentReading(GameInputKindSystemButton, nullptr, &reading)))
    {
        GameInputSystemButtons buttons = GameInputSystemButtonNone;
        if (reading->GetSystemButtonState(&buttons))
        {
            const bool guidePressed = (buttons & GameInputSystemButtonGuide) != 0;
            const bool guidePreviouslyPressed = (previousButtons & GameInputSystemButtonGuide) != 0;
            if (guidePressed && !guidePreviouslyPressed)
            {
                // Handle new Guide button press
            }

            previousButtons = buttons;
        }
    }
}
```

## Requirements

**Header:** GameInput.h

**Library:** gameinput.lib

**Supported platforms:** Windows, XBOX One family consoles and XBOX Series consoles

## See also

[Overview of GameInput](../features\common\input\overviews/input-overview.md)  
[IGameInputReading](./igameinputreading_getarcadestickstate.md)  
[GameInputSystemButtons](../../../enums/gameinputsystembuttons.md)  
[GameInputKind](../../../enums/gameinputkind.md)  
[IGameInput::EnableBackgroundInput](../../igameinput/methods/igameinput_enablebackgroundinput.md)  
[IGameInputDevice::GetSupportedSystemButtons](../../igameinputdevice/methods/igameinputdevice_getsupportedsystembuttons.md)  

## Version History

| Version | Changes |
| --- | --- |
| **v4** | Introduced. |



