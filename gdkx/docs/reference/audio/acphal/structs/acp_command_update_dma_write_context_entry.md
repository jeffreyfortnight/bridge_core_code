---
author: M-Stahl
title: "ACP_COMMAND_UPDATE_DMA_WRITE_CONTEXT_ENTRY"
description: "Entry for updating a SHAPE_DMA_CONTEXT that writes to a mix buffer."
kindex: ACP_COMMAND_UPDATE_DMA_WRITE_CONTEXT_ENTRY
ms.topic: reference
edited: 06/27/2019
ms.date: '08/01/2022'
permissioned-type: private
---

# ACP_COMMAND_UPDATE_DMA_WRITE_CONTEXT_ENTRY  

Entry for updating a `SHAPE_DMA_CONTEXT` that writes to a mixbuffer.  

## Syntax  
  
```cpp
typedef struct ACP_COMMAND_UPDATE_DMA_WRITE_CONTEXT_ENTRY {  
    UINT32 contextIndex;  
    UINT32 writePointer;  
} ACP_COMMAND_UPDATE_DMA_WRITE_CONTEXT_ENTRY  
```
  
### Members  
  
*contextIndex*  
Type: UINT32  
  
Index in the range of 0 to `ACP_MAX_NUM_DMA_CONTEXTS`.
  
*writePointer*  
Type: UINT32  
  
Replaces the existing value of `SHAPE_DMA_CONTEXT::writePointer`. 
  
## Remarks  
  
This structure is used by [ACP_COMMAND_UPDATE_ALL_CONTEXTS](./acp_command_update_all_contexts.md) and [ACP_COMMAND_UPDATE_CONTEXTS](./acp_command_update_contexts.md). See the [ACP_COMMAND_TYPE](../enums/acp_command_type.md) enumeration. Use the command to update only a small number of contexts per audio frame; updating a large number of contexts is not efficient.
  
## Requirements  
  
**Header:** acphal.h
  
**Supported platforms:** Xbox One family consoles and Xbox Series consoles  
  
## See also  
[ACP_COMMAND_TYPE](../enums/acp_command_type.md)  
[SubmitCommand](../interfaces/IAcpHal/methods/iacphal_submitcommand.md)  
[AcpHal](../reference\audio\acphal/acphal_members.md)
  



