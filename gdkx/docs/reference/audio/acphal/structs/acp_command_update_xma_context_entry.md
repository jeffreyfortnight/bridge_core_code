---
author: M-Stahl
title: "ACP_COMMAND_UPDATE_XMA_CONTEXT_ENTRY"
description: "Entry for updating a SHAPE_XMA_CONTEXT."
kindex: ACP_COMMAND_UPDATE_XMA_CONTEXT_ENTRY
ms.topic: reference
edited: 06/27/2019
ms.date: '08/01/2022'
permissioned-type: private
---

# ACP_COMMAND_UPDATE_XMA_CONTEXT_ENTRY  

Entry for updating a SHAPE_XMA_CONTEXT.  

## Syntax  
  
```cpp
typedef struct ACP_COMMAND_UPDATE_XMA_CONTEXT_ENTRY {  
    UINT32 contextIndex;  
    APU_ADDRESS ptrRead0;  
    APU_ADDRESS ptrRead1;  
    UINT16 sizeRead0;  
    UINT16 sizeRead1;  
    UINT16 writeBufferOffsetRead;  
    UINT16 validBuffer;  
} ACP_COMMAND_UPDATE_XMA_CONTEXT_ENTRY  
```
  
### Members  
  
*contextIndex*  
Type: UINT32  
  
Index in the range of 0 to ACP_MAX_NUM_XMA_CONTEXTS.  
  
*ptrRead0*  
Type: APU_ADDRESS  
  
Replaces the existing value of SHAPE_XMA_CONTEXT::ptrRead0.  
  
*ptrRead1*  
Type: APU_ADDRESS  
  
Replaces the existing value of SHAPE_XMA_CONTEXT::ptrRead1.  
  
*sizeRead0*  
Type: UINT16  
  
Replaces the existing value of SHAPE_XMA_CONTEXT::sizeRead0.  
  
*sizeRead1*  
Type: UINT16  
  
Replaces the existing value of SHAPE_XMA_CONTEXT::sizeRead1.  
  
*writeBufferOffsetRead*  
Type: UINT16  
  
Replaces the existing value of SHAPE_XMA_CONTEXT::writeBufferOffsetRead.  
  
*validBuffer*  
Type: UINT16  
  
Replaces the existing value of SHAPE_XMA_CONTEXT::validBuffer.  
  
## Remarks  

This structure is used by `ACP_COMMAND_UPDATE_CONTEXTS` and `ACP_COMMAND_UPDATE_ALL_CONTEXTS` commands to update a single PCM context. Use the command to update only a small number of contexts per audio frame; updating a large number of contexts is not efficient. See the [Rendering audio section of Overview of ACP](acp-overview.md#ID4E6C) for more detail.  

 
  
## Requirements  
  
**Header:** acphal.h
  
**Supported platforms:** Xbox One family consoles and Xbox Series consoles  
  
## See also  
[ACP_COMMAND_TYPE](../enums/acp_command_type.md)  
[SubmitCommand](../interfaces/IAcpHal/methods/iacphal_submitcommand.md)  
[AcpHal](../reference\audio\acphal/acphal_members.md)
  
  


