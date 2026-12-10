---
author: M-Stahl
title: "ACP_COMMAND_UPDATE_SRC_CONTEXT"
description: "Command for updating an SRC context."
kindex: ACP_COMMAND_UPDATE_SRC_CONTEXT
ms.topic: reference
edited: 06/27/2019
ms.date: '08/01/2022'
permissioned-type: private
---

# ACP_COMMAND_UPDATE_SRC_CONTEXT  

Command for updating a Sample Rate Convertor (SRC) context.   

## Syntax  
  
```cpp
typedef struct ACP_COMMAND_UPDATE_SRC_CONTEXT {  
    UINT32 contextIndex;  
    UINT32 updateMask;  
    APU_ADDRESS contextData;  
} ACP_COMMAND_UPDATE_SRC_CONTEXT  
```
  
### Members  
  
*contextIndex*  
Type: UINT32  
  
Index of a context to be updated.  
  
*updateMask*  
Type: UINT32  
  
One or more update flags.  

| Flag | Value |  
| --- | --- |  
| SHAPE_SRC_UPDATE_BLOCKS_TO_SKIP  | 0x00000001 |  
| SHAPE_SRC_UPDATE_SAMPLING_INCREMENT  | 0x00000002 |  
| SHAPE_SRC_UPDATE_SAMPLING_INCREMENT_TARGET | 0x00000004 |  
| SHAPE_SRC_UPDATE_CMD  | 0x00000008 |  
| SHAPE_SRC_UPDATE_MASK  | 0x0000000f |  
  
*contextData*  
Type: APU_ADDRESS  
  
Physical address of the context data to be updated. Refer to the [SHAPE_SRC_CONTEXT](../../shapesrccontext/structs/shape_src_context.md) structure.  

## Remarks

This structure is used by the `ACP_COMMAND_TYPE_UPDATE_SRC_CONTEXT` command. Use the command to update only a small number of contexts per audio frame; updating a large number of contexts is not efficient. See the [Rendering audio section of Overview of ACP](acp-overview.md#ID4E6C) for more detail.
  
## Requirements  
  
**Header:** acphal.h
  
**Supported platforms:** Xbox One family consoles and Xbox Series consoles  
  

## Conceptual documentation

- [ACP overview](../features\console\audio\overviews/acp-overview.md)

## See also  
[SHAPE_SRC_CONTEXT](../../shapesrccontext/structs/shape_src_context.md)  
[ACP_COMMAND_TYPE](../enums/acp_command_type.md)  
[SubmitCommand](../interfaces/IAcpHal/methods/iacphal_submitcommand.md)  
[AcpHal](../reference\audio\acphal/acphal_members.md)  
  



