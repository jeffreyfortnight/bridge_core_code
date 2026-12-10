---
author: M-Stahl
title: "ACP_COMMAND_MESSAGE"
description: "Registers or unregisters one or more command messages."
kindex: ACP_COMMAND_MESSAGE
ms.topic: reference
edited: 06/27/2019
ms.date: '08/01/2022'
permissioned-type: private
---

# ACP_COMMAND_MESSAGE  

Registers or unregisters one or more command messages.  

## Syntax  
  
```cpp
typedef struct ACP_COMMAND_MESSAGE {  
    UINT32 message;  
} ACP_COMMAND_MESSAGE  
```
  
### Members  
  
*message*  
Type: UINT32  
  
Message bits; refer to the [ACP_MESSAGE_TYPE](../enums/acp_message_type.md) enumeration.  
  
## Remarks

This structure is used by the `ACP_COMMAND_TYPE_REGISTER_MESSAGE` constant to register for one or more messages. It is also used by the `ACP_COMMAND_TYPE_UNREGISTER_MESSAGE` constant to unregister one or more messages.

Both constants are defined in the [ACP_COMMAND_TYPE](../enums/acp_command_type.md) enumeration.

## Requirements  
  
**Header:** acphal.h
  
**Supported platforms:** Xbox One family consoles and Xbox Series consoles  
  
## See also  
[ACP_COMMAND_TYPE](../enums/acp_command_type.md)  
[ACP_MESSAGE_TYPE](../enums/acp_message_type.md)  
[AcpHal](../reference\audio\acphal/acphal_members.md)  
  


