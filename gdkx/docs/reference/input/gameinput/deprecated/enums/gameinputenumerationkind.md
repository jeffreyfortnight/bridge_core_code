---
author: AlexYatskov
description: Enumerates types of behavior for enumerating input devices (removed in v4).
edited: 10/21/2026
kindex: GameInputEnumerationKind
ms.author: alyatsko
ms.date: 10/21/2026
ms.topic: reference
permissioned-type: public
title: GameInputEnumerationKind (Deprecated)
---

# GameInputEnumerationKind

> [!WARNING]
> **Deprecated.** This enumeration was removed in GameInput v4 and is not available in the current API. There is no replacement: in v4, [IGameInput::RegisterDeviceCallback](../../interfaces/igameinput/methods/igameinput_registerdevicecallback.md) always enumerates the connected devices asynchronously.

Enumerates types of behavior for enumerating input devices.

<a id="syntaxSection"></a>

## Syntax

```cpp
enum GameInputEnumerationKind
{
    GameInputNoEnumeration       = 0,
    GameInputAsyncEnumeration    = 1,
    GameInputBlockingEnumeration = 2
};
```

<a id="constantsSection"></a>

## Constants

| Constant                     | Description                              |
| --                           | ---                                      |
| GameInputNoEnumeration       | Disables enumeration of input devices.   |
| GameInputAsyncEnumeration    | Enumerates input devices asynchronously. |
| GameInputBlockingEnumeration | Enumerates input devices synchronously.  |

<a id="remarksSection"></a>

## Remarks

This enumeration is used by the [IGameInput::RegisterDeviceCallback](../../interfaces/igameinput/methods/igameinput_registerdevicecallback.md) method. Both `GameInputAsyncEnumeration` and `GameInputBlockingEnumeration` cause an initial round of callbacks to be generated. `GameInputBlockingEnumeration` causes `RegisterDeviceCallback` to block until all initial callbacks are called.

For more information, see [GameInput callbacks](../features\common\input\advanced/input-callbacks.md).

<a id="requirementsSection"></a>

## Requirements

**Header:** GameInput.h

**Supported platforms:** Windows, XBOX One family consoles and XBOX Series consoles

<a id="seealsoSection"></a>

## See also

[Deprecated GameInput API members](../reference\input\gameinput\deprecated/gameinput_deprecated_members.md)  
[IGameInput::RegisterDeviceCallback](../../interfaces/igameinput/methods/igameinput_registerdevicecallback.md)  
[Overview of GameInput](../features\common\input\overviews/input-overview.md)  
[GameInput](../reference\input\gameinput/gameinput_members.md)

## Version History

| Version | Changes |
| --- | --- |
| **v4** | Removed. |
| **v0** | Introduced. |


