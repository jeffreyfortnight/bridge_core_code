---
author: M-Stahl
title: "ACP_MESSAGE_AUDIO_FRAME_START"
description: "Audio frame start message."
kindex: ACP_MESSAGE_AUDIO_FRAME_START
ms.topic: reference
edited: 06/27/2019
ms.date: '08/01/2022'
permissioned-type: private
---

# ACP_MESSAGE_AUDIO_FRAME_START  

*Audio frame start* message.  

## Syntax  
  
```cpp
typedef struct ACP_MESSAGE_AUDIO_FRAME_START {  
    UINT32 audioFrame;  
} ACP_MESSAGE_AUDIO_FRAME_START  
```
  
### Members  
  
*audioFrame*  
Type: UINT32  
  
Audio frame index.  
  
## Remarks

This structure is used in the [ACP_MESSAGE_TYPE](../enums/acp_message_type.md) enumeration. It is also used in the `ACP_MESSAGE_TYPE_AUDIO_FRAME_START` message. The message indicates the start of an audio frame.
  
## Requirements  
  
**Header:** acphal.h
  
**Supported platforms:** Xbox One family consoles and Xbox Series consoles  
  
## See also  
[ACP_MESSAGE_TYPE](../enums/acp_message_type.md)  
[AcpHal](../reference\audio\acphal/acphal_members.md)
  


