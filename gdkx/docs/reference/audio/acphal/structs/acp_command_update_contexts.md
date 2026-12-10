---
author: M-Stahl
title: "ACP_COMMAND_UPDATE_CONTEXTS"
description: "Command for updating an array of a single SHAPE context type."
kindex: ACP_COMMAND_UPDATE_CONTEXTS
ms.topic: reference
edited: 06/27/2019
ms.date: '08/01/2022'
permissioned-type: private
---

# ACP_COMMAND_UPDATE_CONTEXTS  

Command for updating an array of a single Scalable Hardware Audio Processing Engine (SHAPE) context type.  

## Syntax  
  
```cpp
typedef struct ACP_COMMAND_UPDATE_CONTEXTS {  
    UINT32 entryCount;  
    APU_ADDRESS entries;  
    UINT32 indexCount;  
    APU_ADDRESS indices;  
} ACP_COMMAND_UPDATE_CONTEXTS  
```
  
### Members  
  
*entryCount*  
Type: UINT32  
  
Count of entries.  
  
*entries*  
Type: APU_ADDRESS  
  
Pointer to an array of entries.  
  
*indexCount*  
Type: UINT32  
  
Count of indices.  
  
*indices*  
Type: APU_ADDRESS  
  
Array of unsigned 16-bit indices into entries.  
  
## Remarks  
  
This structure is used in the following commands:

- ACP_COMMAND_TYPE_UPDATE_DMA_READ_CONTEXTS
- ACP_COMMAND_TYPE_UPDATE_DMA_WRITE_CONTEXTS
- ACP_COMMAND_TYPE_UPDATE_EQCOMP_CONTEXT
- ACP_COMMAND_TYPE_UPDATE_FILTVOL_CONTEXTS
- ACP_COMMAND_TYPE_UPDATE_PCM_CONTEXTS
- ACP_COMMAND_TYPE_UPDATE_SRC_CONTEXTS
- ACP_COMMAND_TYPE_UPDATE_XMA_CONTEXTS

If updating directly, the *entryCount* and *entries* members are used and the index members are ignored. If updating indirectly, the *indexCount* and *indices* members are used and the entry members are ignored. (See the remarks for [ACP_COMMAND_UPDATE_ALL_CONTEXTS](./acp_command_update_all_contexts.md) for more details.)

To update all contexts, use the [ACP_COMMAND_UPDATE_ALL_CONTEXTS](./acp_command_update_all_contexts.md) structure.
    
## Requirements  
  
**Header:** acphal.h
  
**Supported platforms:** Xbox One family consoles and Xbox Series consoles  
  
## See also  
[ACP_COMMAND_UPDATE_ALL_CONTEXTS](./acp_command_update_all_contexts.md)  
[SubmitCommand](../interfaces/IAcpHal/methods/iacphal_submitcommand.md)  
[AcpHal](../reference\audio\acphal/acphal_members.md)  
  



