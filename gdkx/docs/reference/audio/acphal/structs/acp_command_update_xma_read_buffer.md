---
author: M-Stahl
title: "ACP_COMMAND_UPDATE_XMA_READ_BUFFER"
description: "Updates all the elements of a SHAPE_XMA_CONTEXT required for streaming encoded data."
kindex: ACP_COMMAND_UPDATE_XMA_READ_BUFFER
ms.topic: reference
edited: 06/27/2019
ms.date: '08/01/2022'
permissioned-type: private
---

# ACP_COMMAND_UPDATE_XMA_READ_BUFFER  

Updates all the elements of a [SHAPE_XMA_CONTEXT](../../shapexmacontext/structs/shape_xma_context.md) required to stream encoded data. 
  

## Syntax  
  
```cpp
typedef struct ACP_COMMAND_UPDATE_XMA_READ_BUFFER {  
    UINT32 contextIndex;  
    UINT32 bufferIndex;  
    UINT32 bufferSize;  
    UINT32 changeSize;  
    UINT32 changeAddress;  
    APU_ADDRESS bufferAddress;  
} ACP_COMMAND_UPDATE_XMA_READ_BUFFER  
```
  
### Members  
  
*contextIndex*  
Type: UINT32  
  
Index of a context to be updated.  
  
*bufferIndex*  
Type: UINT32  
  
0 = left input buffer, 1 = right input buffer.     

  
*bufferSize*  
Type: UINT32  
  
Size of the buffer.  
  
*changeSize*  
Type: UINT32  
  
0 = keep the original size, 1 = use a new size.  
  
*changeAddress*  
Type: UINT32  
  
0 = keep the original address, 1 = use a new address. 
  
*bufferAddress*  
Type: APU_ADDRESS  
  
Physical address of the buffer.  
  
## Remarks

This structure is used by the `ACP_COMMAND_TYPE_UPDATE_XMA_READ_BUFFER` command. The read offset cannot be updated if the context is in use by SHAPE. See the [XMA utilities section of Overview of ACP](acp-overview.md#ID4EACAC) for associated commands.
  
## Requirements  
  
**Header:** acphal.h
  
**Supported platforms:** Xbox One family consoles and Xbox Series consoles  
  
## See also  
[ACP_COMMAND_TYPE](../enums/acp_command_type.md)  
[SubmitCommand](../interfaces/IAcpHal/methods/iacphal_submitcommand.md)  
[AcpHal](../reference\audio\acphal/acphal_members.md)
  
  


