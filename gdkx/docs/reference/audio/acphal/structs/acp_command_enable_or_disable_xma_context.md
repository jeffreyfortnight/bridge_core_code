---
author: M-Stahl
title: "ACP_COMMAND_ENABLE_OR_DISABLE_XMA_CONTEXT"
description: "Command for enabling or disabling an XMA context."
kindex: ACP_COMMAND_ENABLE_OR_DISABLE_XMA_CONTEXT
ms.topic: reference
edited: 06/27/2019
quality: good
ms.date: '08/01/2022'
permissioned-type: private
---

# ACP_COMMAND_ENABLE_OR_DISABLE_XMA_CONTEXT  

Command for enabling or disabling an XMA context.   

## Syntax  
  
```cpp
typedef struct ACP_COMMAND_ENABLE_OR_DISABLE_XMA_CONTEXT {  
    UINT32 contextIndex;  
} ACP_COMMAND_ENABLE_OR_DISABLE_XMA_CONTEXT  
```
  
### Members  
  
*contextIndex*  
Type: UINT32  
  
Index of the context.  
  
## Remarks  
  
To enable or disable the context, pass either `ACP_COMMAND_TYPE_ENABLE_XMA_CONTEXT` or `ACP_COMMAND_TYPE_DISABLE_XMA_CONTEXT` (from the [ACP_COMMAND_TYPE](../enums/acp_command_type.md) enumeration) as the type to [SubmitCommand](../interfaces/IAcpHal/methods/iacphal_submitcommand.md).

If the command `ACP_COMMAND_TYPE_DISABLE_XMA_CONTEXT` is issued, the `ACP_MESSAGE_TYPE_COMMAND_COMPLETED` message is sent after the XMA context is disabled and the decoder is no longer processing the context. This means that when the *command completed* message is received, a title is free to modify the context structure.

The reason the *command completed* message is sent after all the contexts are disabled by the decoder, not simply after they are marked as disabled, is that the XMA decoder could be in the middle of an operation on one or more of the contexts, which can't be interrupted. This behavior is the same as that on the Xbox 360.  
  
## Requirements  
  
**Header:** acphal.h
  
**Supported platforms:** Xbox One family consoles and Xbox Series consoles  
  
## See also  
[ACP_COMMAND_TYPE](../enums/acp_command_type.md)  
[SubmitCommand](../interfaces/IAcpHal/methods/iacphal_submitcommand.md)  
[AcpHal](../reference\audio\acphal/acphal_members.md)
  
  


