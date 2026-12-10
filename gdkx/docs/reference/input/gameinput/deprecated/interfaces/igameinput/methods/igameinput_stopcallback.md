---
author: AlexYatskov
description: IGameInput::StopCallback API (removed in v4).
edited: 10/21/2026
kindex: StopCallback
ms.author: alyatsko
ms.date: 10/21/2026
ms.topic: reference
permissioned-type: public
title: IGameInput::StopCallback (Deprecated)
---

# IGameInput::StopCallback

> [!WARNING]
> **Deprecated.** This method was removed in GameInput v4 and is not available in the current API. Use [IGameInput::UnregisterCallback](../reference\input\gameinput\interfaces\igameinput\methods/igameinput_unregistercallback.md) instead, which in v4 is safe to call from within a callback.

Stops a callback function from being triggered.

## Syntax

```cpp
void StopCallback(
    GameInputCallbackToken callbackToken
);
```

### Parameters

*callbackToken* &nbsp;&nbsp;\_In\_\
Type: GameInputCallbackToken

Token for the callback function to be stopped. Generated when the function was initially registered with [IGameInput::RegisterDeviceCallback](../reference\input\gameinput\interfaces\igameinput\methods/igameinput_registerdevicecallback.md).

### Return value

Type: void

No return value.

## Remarks

This function differs from the [IGameInput::UnregisterCallback](../reference\input\gameinput\interfaces\igameinput\methods/igameinput_unregistercallback.md) function in that it does not make it safe for you to remove resources from the callback function, it can however be called from the callback function.

The **StopCallback** method and [IGameInput::UnregisterCallback](../reference\input\gameinput\interfaces\igameinput\methods/igameinput_unregistercallback.md) methods differ slightly. Calling either method ensures that the associated callback will not be dispatched again. However, it is not safe to free any resources associated with the callback (for example, unloading the DLL that hosts the callback function) until the [IGameInput::UnregisterCallback](../reference\input\gameinput\interfaces\igameinput\methods/igameinput_unregistercallback.md) function successfully returns. Therefore, it is not possible to unregister a callback from within its registered callback function, and attempting to do so will trigger a fatal assert. However, it is safe to cancel a callback from within the callback function.

## Requirements

**Header:** GameInput.h

## See also

[Deprecated GameInput API members](../reference\input\gameinput\deprecated/gameinput_deprecated_members.md)  
[Input API Overview](../features\common\input\overviews/input-overview.md)  
[IGameInput](../reference\input\gameinput\interfaces\igameinput/igameinput.md)  
[IGameInput::RegisterDeviceCallback](../reference\input\gameinput\interfaces\igameinput\methods/igameinput_registerdevicecallback.md)  
[IGameInput::RegisterReadingCallback](../reference\input\gameinput\interfaces\igameinput\methods/igameinput_registerreadingcallback.md)  
[IGameInput::RegisterSystemButtonCallback](../reference\input\gameinput\interfaces\igameinput/igameinput.md)  
[IGameInput::UnregisterCallback](../reference\input\gameinput\interfaces\igameinput\methods/igameinput_unregistercallback.md)

## Version History

| Version | Changes |
| --- | --- |
| **v4** | Removed. |
| **v0** | Introduced. |


