---
author: M-Stahl
title: "ACP_COMMAND_UPDATE_PCM_CONTEXT_ENTRY"
description: "Entry for updating a SHAPE_PCM_CONTEXT."
kindex: ACP_COMMAND_UPDATE_PCM_CONTEXT_ENTRY
ms.topic: reference
edited: 06/27/2019
ms.date: '08/01/2022'
permissioned-type: private
---

# ACP_COMMAND_UPDATE_PCM_CONTEXT_ENTRY  

Entry for updating a SHAPE_PCM_CONTEXT.  

## Syntax  
  
```cpp
typedef struct ACP_COMMAND_UPDATE_PCM_CONTEXT_ENTRY {  
    UINT32 contextIndex;  
    UINT32 loopStartWritePointer;  
} ACP_COMMAND_UPDATE_PCM_CONTEXT_ENTRY  
```
  
### Members  
  
*contextIndex*  
Type: UINT32  
  
Index in the range of 0 to ACP_MAX_NUM_PCM_CONTEXTS.  
  
*loopStartWritePointer*  
Type: UINT32  
  
Replaces the existing value of SHAPE_PCM_CONTEXT::loopStartWritePointer.  
  
## Remarks  
  
This structure is used by `ACP_COMMAND_UPDATE_CONTEXTS` and `ACP_COMMAND_UPDATE_ALL_CONTEXTS` commands to update a single PCM context. Use the command to update only a small number of contexts per audio frame; updating a large number of contexts is not efficient. See the [Rendering audio section of Overview of ACP](acp-overview.md#ID4E6C) for more detail.


  
## Requirements  
  
**Header:** acphal.h
  
**Supported platforms:** Xbox One family consoles and Xbox Series consoles  
  
## See also  
[ACP_COMMAND_TYPE](../enums/acp_command_type.md)  
[SubmitCommand](../interfaces/IAcpHal/methods/iacphal_submitcommand.md)  
[AcpHal](../reference\audio\acphal/acphal_members.md)
  
  


