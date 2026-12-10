---
author: M-Stahl
title: "ACP_COMMAND_UPDATE_DMA_CONTEXT"
description: "Command for updating a DMA context."
kindex: ACP_COMMAND_UPDATE_DMA_CONTEXT
ms.topic: reference
edited: 06/27/2019
ms.date: '08/01/2022'
permissioned-type: private
---

# ACP_COMMAND_UPDATE_DMA_CONTEXT  

Command for updating a DMA context.  

## Syntax  
  
```cpp
typedef struct ACP_COMMAND_UPDATE_DMA_CONTEXT {  
    UINT32 contextIndex;  
    UINT32 updateMask;  
    APU_ADDRESS contextData;  
} ACP_COMMAND_UPDATE_DMA_CONTEXT  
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
| SHAPE_DMA_UPDATE_READ_POINTER | 0x00000001 |  
| SHAPE_DMA_UPDATE_WRITE_POINTER | 0x00000002 |  
| SHAPE_DMA_UPDATE_FULL | 0x00000004 |  
| SHAPE_DMA_UPDATE_ADDRESS | 0x00000008 |  
| SHAPE_DMA_UPDATE_NUM_FRAMES | 0x00000010 |  
| SHAPE_DMA_UPDATE_FLOAT_CONVERT | 0x00000020 |  
| SHAPE_DMA_UPDATE_NUM_CHANNELS | 0x00000040 |  
| SHAPE_DMA_UPDATE_CHANNEL | 0x00000080 |  
| SHAPE_DMA_UPDATE_MASK | 0x000000ff |  
  
*contextData*  
Type: APU_ADDRESS  
  
Physical address of the context data to be updated. Refer to the [SHAPE_DMA_CONTEXT](../../shapedmacontext/structs/shape_dma_context.md) structure.  
  
## Remarks

Used by `ACP_COMMAND_TYPE_UPDATE_DMA_CONTEXT` to update the specified DMA context. See the [ACP_COMMAND_TYPE](../enums/acp_command_type.md) enumeration. The context cannot be updated if it is already in the command queue.
  
## Requirements  
  
**Header:** acphal.h
  
**Supported platforms:** Xbox One family consoles and Xbox Series consoles  
  

## Conceptual documentation

- [ACP overview](../features\console\audio\overviews/acp-overview.md)

## See also  
[ACP_COMMAND_TYPE](../enums/acp_command_type.md)  
[SubmitCommand](../interfaces/IAcpHal/methods/iacphal_submitcommand.md)  
[AcpHal](../reference\audio\acphal/acphal_members.md)
  



