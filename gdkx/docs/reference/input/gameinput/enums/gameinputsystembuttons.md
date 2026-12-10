---
author: AlexYatskov
description: Enumerates buttons used for controlling the system.
edited: 03/03/2025
kindex: GameInputSystemButtons
ms.author: alyatsko
ms.date: 10/21/2026
ms.topic: reference
permissioned-type: public
title: GameInputSystemButtons
---

# GameInputSystemButtons

Enumerates buttons used for controlling the system, often outside of a game.

<a id="syntaxSection"></a>

## Syntax

```cpp
enum GameInputSystemButtons
{
    GameInputSystemButtonNone  = 0x00000000,
    GameInputSystemButtonGuide = 0x00000001,
    GameInputSystemButtonShare = 0x00000002
};
```

<a id="constantsSection"></a>

## Constants

| Constant                   | Description        |
| ---                        | ---                |
| GameInputSystemButtonNone  | No system buttons. |
| GameInputSystemButtonGuide | Guide button.      |
| GameInputSystemButtonShare | Share button.      |

<a id="remarksSection"></a>

## Remarks

This enumeration is used to identify system buttons. Values may be combined.

Use [IGameInputDevice::GetSupportedSystemButtons](../interfaces/igameinputdevice/methods/igameinputdevice_getsupportedsystembuttons.md) to determine which system buttons a device has, and [IGameInputReading::GetSystemButtonState](../interfaces/igameinputreading/methods/igameinputreading_getsystembuttonstate.md) to read their state from readings of kind `GameInputKindSystemButton`. In GameInput v3 and earlier, system button events were delivered through [IGameInput::RegisterSystemButtonCallback](../deprecated/interfaces/igameinput/methods/igameinput_registersystembuttoncallback.md), which was removed in v4.

<a id="requirementsSection"></a>

## Requirements

**Header:** GameInput.h

**Supported platforms:** Windows, XBOX One family consoles and XBOX Series consoles

<a id="seealsoSection"></a>

## See also

[Overview of GameInput](../features\common\input\overviews/input-overview.md)  
[GameInput](../reference\input\gameinput/gameinput_members.md)  
[IGameInputReading::GetSystemButtonState](../interfaces/igameinputreading/methods/igameinputreading_getsystembuttonstate.md)  
[IGameInputDevice::GetSupportedSystemButtons](../interfaces/igameinputdevice/methods/igameinputdevice_getsupportedsystembuttons.md)

## Version History

| Version | Changes |
| --- | --- |
| **v0** | Introduced. |


