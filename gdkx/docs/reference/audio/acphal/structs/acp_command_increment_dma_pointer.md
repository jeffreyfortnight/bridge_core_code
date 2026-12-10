---
author: M-Stahl
title: "ACP_COMMAND_INCREMENT_DMA_POINTER"
description: "Command for updating a DMA read or write pointer."
kindex: ACP_COMMAND_INCREMENT_DMA_POINTER
ms.topic: reference
edited: 06/27/2019
ms.date: '08/01/2022'
permissioned-type: private
---

# ACP_COMMAND_INCREMENT_DMA_POINTER  

Command for updating a DMA read or write pointer. 
  
## Syntax  
  
```cpp
typedef struct ACP_COMMAND_INCREMENT_DMA_POINTER {  
    UINT32 contextIndex;  
    UINT32 increment;  
} ACP_COMMAND_INCREMENT_DMA_POINTER  
```
  
### Members  
  
*contextIndex*  
Type: UINT32  
  
Index of a context to be updated.  
  
*increment*  
Type: UINT32  
  
Amount by which the pointer is to be incremented.
  
## Remarks

Used by `ACP_COMMAND_TYPE_INCREMENT_DMA_WRITE_POINTER` and `ACP_COMMAND_TYPE_INCREMENT_DMA_READ_POINTER` to update a DMA pointer. See the [ACP_COMMAND_TYPE](../enums/acp_command_type.md) enumeration. The pointer cannot be updated if the context is already in the command queue. 
  
## Requirements  
  
**Header:** acphal.h
  
**Supported platforms:** Xbox One family consoles and Xbox Series consoles  
  
## See also  
[ACP_COMMAND_TYPE](../enums/acp_command_type.md)  
[SubmitCommand](../interfaces/IAcpHal/methods/iacphal_submitcommand.md)  
[AcpHal](../reference\audio\acphal/acphal_members.md)  
  


