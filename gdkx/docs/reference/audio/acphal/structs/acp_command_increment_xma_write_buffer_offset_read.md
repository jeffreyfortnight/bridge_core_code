---
author: M-Stahl
title: "ACP_COMMAND_INCREMENT_XMA_WRITE_BUFFER_OFFSET_READ"
description: "Increments the read offset of the output buffer of a SHAPE_XMA_CONTEXT structure."
kindex: ACP_COMMAND_INCREMENT_XMA_WRITE_BUFFER_OFFSET_READ
ms.topic: reference
edited: 06/27/2019
ms.date: '08/01/2022'
permissioned-type: private
---

# ACP_COMMAND_INCREMENT_XMA_WRITE_BUFFER_OFFSET_READ  

Increments the read offset of the output buffer of a SHAPE_XMA_CONTEXT structure.   

## Syntax  
  
```cpp
typedef struct ACP_COMMAND_INCREMENT_XMA_WRITE_BUFFER_OFFSET_READ {  
    UINT32 contextIndex;  
    UINT32 increment;  
} ACP_COMMAND_INCREMENT_XMA_WRITE_BUFFER_OFFSET_READ  
```
  
### Members  
  
*contextIndex*  
Type: UINT32  
  
Index of a context to be updated.  
  
*increment*  
Type: UINT32  
  
Amount by which the pointer is to be incremented.  
  
## Remarks

Used by `ACP_COMMAND_TYPE_INCREMENT_XMA_WRITE_BUFFER_OFFSET_READ` to update the read offset of the output buffer. The read offset cannot be updated if the context is in use by SHAPE. See the [XMA utilities section of Overview of ACP](acp-overview.md#ID4EACAC) for associated commands.

## Requirements  
  
**Header:** acphal.h
  
**Supported platforms:** Xbox One family consoles and Xbox Series consoles  
  
## See also  
[ACP_COMMAND_TYPE](../enums/acp_command_type.md)  
[SubmitCommand](../interfaces/IAcpHal/methods/iacphal_submitcommand.md)  
[AcpHal](../reference\audio\acphal/acphal_members.md)
  
  


