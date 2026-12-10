---
author: AlexYatskov
description: Sets the focus policy for a game's input devices (removed in v4).
edited: 10/21/2026
kindex: IGameInput::SetFocusPolicy
ms.author: alyatsko
ms.date: 10/21/2026
ms.topic: reference
permissioned-type: public
title: IGameInput::SetFocusPolicy (Deprecated)
---

# IGameInput::SetFocusPolicy

> [!WARNING]
> **Deprecated.** This method was removed in GameInput v4 and is not available in the current API. Use [IGameInput::EnableBackgroundInput](../reference\input\gameinput\interfaces\igameinput\methods/igameinput_enablebackgroundinput.md) instead.

Sets the focus policy for a game's input devices.

## Syntax

```cpp
void SetFocusPolicy(
    GameInputFocusPolicy policy
);
```

### Parameters

*policy* &nbsp;&nbsp;\_In\_\
Type: [GameInputFocusPolicy](../../../enums/gameinputfocuspolicy.md)

The focus policy to be set.

### Return value

Type: void

No return.

## Remarks

The `IGameInput::SetFocusPolicy` method sets the focus policy for a game's input devices. The focus policy determines whether the input devices provide input based on the focus of the game. Focus refers to whether the game is selected as the main focus or if it is currently running in the background while another application has focus. For intermediate and advanced use-cases of the GameInput API, see [Advanced GameInput topics](../features\common\input\advanced/input-advanced-topics.md).

Focus policy only applies on Windows.

On PC, when the GameInput runtime is sideloaded with the application rather than installed on the system, only `GameInputDefaultFocusPolicy` and `GameInputEnableBackgroundInput` are accepted. Other values, including any combination of flags, are ignored. For more information, see [GameInput sideloading](../features\common\input\overviews/input-agility-redistributable.md).

## See also

[Deprecated GameInput API members](../reference\input\gameinput\deprecated/gameinput_deprecated_members.md)  
[IGameInput::EnableBackgroundInput](../reference\input\gameinput\interfaces\igameinput\methods/igameinput_enablebackgroundinput.md)  
[Overview of GameInput](../features\common\input\overviews/input-overview.md)  
[GameInputFocusPolicy](../../../enums/gameinputfocuspolicy.md)  
[IGameInput](../reference\input\gameinput\interfaces\igameinput/igameinput.md)

## Version History

| Version | Changes |
| --- | --- |
| **v4** | Removed. |
| **v0** | Introduced. |


