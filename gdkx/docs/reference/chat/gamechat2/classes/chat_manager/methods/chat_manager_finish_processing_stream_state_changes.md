---
author: M-Stahl
title: "finish_processing_stream_state_changes"
description: "Returns an array of Game Chat stream state changes that were processed by the caller of chat_manager::start_processing_stream_state_changes."
kindex: finish_processing_stream_state_changes
ms.author: jkepner
ms.topic: reference
ms.date: '09/12/2019'
edited: 00/00/0000
quality: good
applies-to: pc-gdk
permissioned-type: public
---

# chat_manager::finish_processing_stream_state_changes  

Returns an array of Game Chat stream state changes that were processed by the caller of [chat_manager::start_processing_stream_state_changes](../reference\chat\gamechat2\classes\chat_manager/chat_manager.md).  

## Syntax  
  
```cpp
void finish_processing_stream_state_changes(  
    game_chat_stream_state_change_array streamStateChanges  
)  
```  
  
### Parameters  
  
*streamStateChanges* &nbsp;&nbsp;\_In\_  
Type: game_chat_stream_state_change_array  
  
The pointer to the array of changes previously returned by [chat_manager::start_processing_stream_state_changes](../reference\chat\gamechat2\classes\chat_manager/chat_manager.md) that have now been handled by the app.  
  
  
### Return value  
Type: void
  
  
## Remarks  
  
This method informs the Game Chat library that all stream state changes reported by a previous call to [chat_manager::start_processing_stream_state_changes](../reference\chat\gamechat2\classes\chat_manager/chat_manager.md) have now been handled by the app. You must call [chat_manager::finish_processing_stream_state_changes](../reference\chat\gamechat2\classes\chat_manager/chat_manager.md) with the same pointer returned by [chat_manager::start_processing_stream_state_changes](../reference\chat\gamechat2\classes\chat_manager/chat_manager.md) before you're permitted to call [chat_manager::start_processing_stream_state_changes()](../reference\chat\gamechat2\classes\chat_manager/chat_manager.md) again. You must do so even if 0 state change entries had been returned.

For best results, you should minimize the time you spend handling stream state changes before calling [chat_manager::finish_processing_stream_state_changes](../reference\chat\gamechat2\classes\chat_manager/chat_manager.md).
  
## Requirements  
  
**Header:** GameChat2.h
  
**Supported platforms:** Windows, Xbox One family consoles and Xbox Series consoles  
  
## See also  
[chat_manager](./chat_manager_set_thread_processor.md)  
[game_chat_stream_state_change](../../../structs/game_chat_stream_state_change.md)  
[game_chat_stream_state_change_array](game_chat_stream_state_change.md#game_chat_stream_state_change_array)  
[chat_manager::start_processing_stream_state_changes](../reference\chat\gamechat2\classes\chat_manager/chat_manager.md)
  
  


