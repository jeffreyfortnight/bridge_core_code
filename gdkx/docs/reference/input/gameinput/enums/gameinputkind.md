---
ms.author: alyatsko
author: AlexYatskov
description: Enumeration of valid GameInput device types.
edited: 10/21/2026
kindex: GameInputKind
ms.date: 10/21/2026
ms.topic: reference
permissioned-type: public
title: GameInputKind
---

# GameInputKind

Enumeration of valid GameInput device types.

## Syntax

```cpp
enum GameInputKind
{
    GameInputKindUnknown          = 0x00000000,
    GameInputKindRawDeviceReport  = 0x00000001,
    GameInputKindControllerAxis   = 0x00000002,
    GameInputKindControllerButton = 0x00000004,
    GameInputKindControllerSwitch = 0x00000008,
    GameInputKindController       = 0x0000000E,
    GameInputKindKeyboard         = 0x00000010,
    GameInputKindMouse            = 0x00000020,
    GameInputKindSensors          = 0x00000040,
    GameInputKindArcadeStick      = 0x00010000,
    GameInputKindFlightStick      = 0x00020000,
    GameInputKindGamepad          = 0x00040000,
    GameInputKindRacingWheel      = 0x00080000,
    GameInputKindLighting         = 0x00100000,
    GameInputKindSystemButton     = 0x00200000,
    GameInputKindTouch            = 0x00400000,
};
```

## Constants

| Constant                      | Description                                                 |
| ---                           | ---                                                         |
| GameInputKindUnknown          | Indicates an unknown input type.                            |
| GameInputKindRawDeviceReport  | Indicates raw device report input. Use [IGameInputReading::GetRawReport](../interfaces/igameinputreading/methods/igameinputreading_getrawreport.md) to get the raw report. |
| GameInputKindControllerAxis   | Indicates controller input from sticks.                     |
| GameInputKindControllerButton | Indicates controller input from buttons.                    |
| GameInputKindControllerSwitch | Indicates controller input from switches.                   |
| GameInputKindController       | Indicates a combination of axis, button, and switch inputs. |
| GameInputKindKeyboard         | Indicates keyboard input.                                   |
| GameInputKindMouse            | Indicates mouse input.                                      |
| GameInputKindSensors          | Indicates sensor input.                                     |
| GameInputKindArcadeStick      | Indicates arcade stick input.                               |
| GameInputKindFlightStick      | Indicates flight stick input.                               |
| GameInputKindGamepad          | Indicates gamepad input.                                    |
| GameInputKindRacingWheel      | Indicates racing wheel input.                               |
| GameInputKindLighting         | Indicates that the device has controllable lighting. This kind is output-only and never appears in readings. See [IGameInputDevice::SetLightingColor](../interfaces/igameinputdevice/methods/igameinputdevice_setlightingcolor.md). |
| GameInputKindSystemButton     | Indicates system button input, such as the Guide and Share buttons. See [IGameInputReading::GetSystemButtonState](../interfaces/igameinputreading/methods/igameinputreading_getsystembuttonstate.md). |
| GameInputKindTouch            | Indicates touch input. See [IGameInputReading::GetTouchSurfaceState](../interfaces/igameinputreading/methods/igameinputreading_gettouchsurfacestate.md). |

## Remarks

GameInputKind are flag values and can be combined to filter on multiple devices.
Parameter for [IGameInput_GetCurrentReading](../interfaces/igameinput/methods/igameinput_getcurrentreading.md).
Returned by [IGameInputReading_GetInputKind](../interfaces/igameinputreading/methods/igameinputreading_getinputkind.md).
Returned by [IGameInputDevice::GetSupportedInput](../interfaces/igameinputdevice/methods/igameinputdevice_getsupportedinput.md).

## Requirements

**Header:** GameInput.h

[Input API Overview](../features\common\input\overviews/input-overview.md)  
[GameInput](../reference\input\gameinput/gameinput_members.md)  
[IGameInput_GetCurrentReading](../interfaces/igameinput/methods/igameinput_getcurrentreading.md)  
[IGameInputReading_GetInputKind](../interfaces/igameinputreading/methods/igameinputreading_getinputkind.md)  
[IGameInputDevice::GetSupportedInput](../interfaces/igameinputdevice/methods/igameinputdevice_getsupportedinput.md)  

## Version History

| Version | Changes |
| --- | --- |
| **v4** | **Added** `GameInputKindLighting` (0x00100000), `GameInputKindSystemButton` (0x00200000), and `GameInputKindTouch` (0x00400000). |
| **v3** | **Removed** `GameInputKindUiNavigation` (0x01000000). **Re-introduced** `GameInputKindRawDeviceReport` (0x00000001). |
| **v2** | **Added** `GameInputKindSensors` (0x00000040). |
| **v1** | **Removed** `GameInputKindRawDeviceReport` (0x00000001), `GameInputKindTouch` (0x00000100), and `GameInputKindMotion` (0x00001000). |
| **v0** | Introduced. |

## Appendix: Previous versions

### v0

```cpp
enum GameInputKind
{
    GameInputKindUnknown          = 0x00000000,
    GameInputKindRawDeviceReport  = 0x00000001,
    GameInputKindControllerAxis   = 0x00000002,
    GameInputKindControllerButton = 0x00000004,
    GameInputKindControllerSwitch = 0x00000008,
    GameInputKindController       = 0x0000000E,
    GameInputKindKeyboard         = 0x00000010,
    GameInputKindMouse            = 0x00000020,
    GameInputKindTouch            = 0x00000100,
    GameInputKindMotion           = 0x00001000,
    GameInputKindArcadeStick      = 0x00010000,
    GameInputKindFlightStick      = 0x00020000,
    GameInputKindGamepad          = 0x00040000,
    GameInputKindRacingWheel      = 0x00080000,
    GameInputKindUiNavigation     = 0x01000000,
};
```

### v1

```cpp
enum GameInputKind
{
    GameInputKindUnknown          = 0x00000000,
    GameInputKindControllerAxis   = 0x00000002,
    GameInputKindControllerButton = 0x00000004,
    GameInputKindControllerSwitch = 0x00000008,
    GameInputKindController       = 0x0000000E,
    GameInputKindKeyboard         = 0x00000010,
    GameInputKindMouse            = 0x00000020,
    GameInputKindArcadeStick      = 0x00010000,
    GameInputKindFlightStick      = 0x00020000,
    GameInputKindGamepad          = 0x00040000,
    GameInputKindRacingWheel      = 0x00080000,
    GameInputKindUiNavigation     = 0x01000000,
};
```

### v2

```cpp
enum GameInputKind
{
    GameInputKindUnknown          = 0x00000000,
    GameInputKindControllerAxis   = 0x00000002,
    GameInputKindControllerButton = 0x00000004,
    GameInputKindControllerSwitch = 0x00000008,
    GameInputKindController       = 0x0000000E,
    GameInputKindKeyboard         = 0x00000010,
    GameInputKindMouse            = 0x00000020,
    GameInputKindSensors          = 0x00000040,
    GameInputKindArcadeStick      = 0x00010000,
    GameInputKindFlightStick      = 0x00020000,
    GameInputKindGamepad          = 0x00040000,
    GameInputKindRacingWheel      = 0x00080000,
    GameInputKindUiNavigation     = 0x01000000,
};
```

### v3

```cpp
enum GameInputKind
{
    GameInputKindUnknown          = 0x00000000,
    GameInputKindRawDeviceReport  = 0x00000001,
    GameInputKindControllerAxis   = 0x00000002,
    GameInputKindControllerButton = 0x00000004,
    GameInputKindControllerSwitch = 0x00000008,
    GameInputKindController       = 0x0000000E,
    GameInputKindKeyboard         = 0x00000010,
    GameInputKindMouse            = 0x00000020,
    GameInputKindSensors          = 0x00000040,
    GameInputKindArcadeStick      = 0x00010000,
    GameInputKindFlightStick      = 0x00020000,
    GameInputKindGamepad          = 0x00040000,
    GameInputKindRacingWheel      = 0x00080000,
};
```



