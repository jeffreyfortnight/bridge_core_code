---
author: M-Stahl
title: "post_decode_audio_source_stream::is_open"
description: "Indicates whether the stream is open."
kindex: is_open
ms.author: jkepner
ms.topic: reference
ms.date: '09/12/2019'
edited: '09/15/2020'
applies-to: pc-gdk
permissioned-type: public
---

# post_decode_audio_source_stream::is_open
  
Indicates whether the stream is open.  
  
<a id="syntaxSection"></a>
  
## Syntax
  
```cpp
bool is_open(  
)  
```  
  
<a id="parametersSection"></a>
  
### Parameters
  
None.  
  
<a id="retvalSection"></a>
  
### Return value
  
Type: bool  
  
Returns `TRUE` before this stream's corresponding [post_decode_audio_source_stream_closed](../../../enums/game_chat_stream_state_change_type.md) stream state change is returned to Game Chat 2; otherwise, `FALSE`.  
  
<a id="remarksSection"></a>
  
## Remarks
  
This method indicates whether this stream's corresponding [post_decode_audio_source_stream_closed](../../../enums/game_chat_stream_state_change_type.md) stream state change was returned to Game Chat 2. If this method returns `TRUE`, the stream is open and can continue to retrieve buffers by calling the [post_decode_audio_source_stream::get_next_buffer](./post_decode_audio_source_stream_get_next_buffer.md) method. If this method returns `FALSE`, the stream is closed and cannot retrieve any more buffers.  
  
> [!NOTE]
> You should continue to return previously-retrieved buffers to this stream, by calling [post_decode_audio_source_stream::return_buffer](../reference\chat\gamechat2\classes\post_decode_audio_source_stream/post_decode_audio_source_stream.md), until all buffers have been returned and the stream's corresponding [post_decode_audio_source_stream_destroyed](../../../enums/game_chat_stream_state_change_type.md) stream state change is returned to Game Chat 2.  
  
For more information about manipulating post-decode chat audio data, see [Real-time audio manipulation](../services\multiplayer\chat\game-chat2/real-time-audio-manipulation.md).  
  
<a id="requirementsSection"></a>
  
## Requirements
  
**Header:** GameChat2.h  
  
**Supported platforms:** Windows, Xbox One family consoles and Xbox Series consoles  
  
<a id="seealsoSection"></a>
  
## See also
  
[Intro to Game Chat 2](../services\multiplayer\chat\game-chat2/game-chat-2-intro.md)  
[post_decode_audio_source_stream](./post_decode_audio_source_stream_is_open.md)  
  


