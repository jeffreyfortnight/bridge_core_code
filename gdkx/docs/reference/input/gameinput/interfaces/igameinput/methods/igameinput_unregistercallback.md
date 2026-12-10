---
ms.author: alyatsko
author: AlexYatskov
description: IGameInput::UnregisterCallback API reference.
edited: 10/21/2026
kindex: IGameInput::UnregisterCallback
ms.date: 10/21/2026
ms.topic: reference
permissioned-type: public
title: IGameInput::UnregisterCallback
---

# IGameInput::UnregisterCallback

Removes a callback method. The method will no longer be called, and you may remove resources from the callback function after UnregisterCallback completes.

## Syntax

```cpp
bool UnregisterCallback(
    GameInputCallbackToken callbackToken
);
```

### Parameters

*callbackToken* &nbsp;&nbsp;\_In\_\
Type: GameInputCallbackToken

Token for the callback function to be unregistered. Generated when the function was initially registered, for example with [IGameInput::RegisterDeviceCallback](../reference\input\gameinput\interfaces\igameinput/igameinput.md) or [IGameInput::RegisterReadingCallback](./igameinput_registerreadingcallback.md).

### Return value

Type: bool

`true` if *callbackToken* referred to a registered callback; otherwise, `false`.

## Remarks

After **UnregisterCallback** is called, the associated callback will not be dispatched again.

When **UnregisterCallback** is called from a thread other than the dispatcher thread, and outside of any GameInput callback, it waits for any in-progress invocation of the callback to complete before returning. After it returns, it's safe to free any resources associated with the callback, such as the *context* object or the DLL that hosts the callback function.

Starting with GameInput v4, it's also safe to call **UnregisterCallback** from within a callback function, including the callback being unregistered, or from the dispatcher thread. In these cases, the callback is marked as stopped and is removed after the current invocation completes, so the method returns without waiting. Don't free resources used by the in-progress invocation until it returns. This replaces the `StopCallback` method that was available in earlier versions.

## Requirements

**Header:** GameInput.h

**Library:** gameinput.lib

**Supported platforms:** Windows, XBOX One family consoles and XBOX Series consoles

## See also

[Input API Overview](../features\common\input\overviews/input-overview.md)  
[IGameInput](./igameinputdevice_getsupportedlightinggroups.md)  
[IGameInput::RegisterDeviceCallback](../reference\input\gameinput\interfaces\igameinput/igameinput.md)  
[IGameInput::RegisterReadingCallback](./igameinput_registerreadingcallback.md)  

## Version History

| Version | Changes |
| --- | --- |
| **v4** | Can be called from within a callback function. Replaces `StopCallback`, which was removed. |
| **v1** | Removed the `timeoutInMicroseconds` parameter. |
| **v0** | Introduced. |

## Appendix: Previous versions

### v1, v2, v3

In these versions, **UnregisterCallback** can't be called from within a callback function; attempting to do so triggers a fatal assert. Use [IGameInput::StopCallback](../../../deprecated/interfaces/igameinput/methods/igameinput_stopcallback.md) to stop a callback from within a callback function.

### v0

```cpp
bool UnregisterCallback(
    GameInputCallbackToken callbackToken,
    uint64_t timeoutInMicroseconds
);
```



