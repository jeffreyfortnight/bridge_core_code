---
author: M-Stahl
title: "ACP_COMMAND_INCREMENT_PCM_WRITE_POINTER"
description: "Command for updating a PCM write pointer."
kindex: ACP_COMMAND_INCREMENT_PCM_WRITE_POINTER
ms.topic: reference
edited: 06/27/2019
ms.date: '08/01/2022'
permissioned-type: private
---

# ACP_COMMAND_INCREMENT_PCM_WRITE_POINTER  

Command for updating a PCM write pointer.  

## Syntax  
  
```cpp
typedef struct ACP_COMMAND_INCREMENT_PCM_WRITE_POINTER {  
    UINT32 contextIndex;  
    UINT32 increment;  
} ACP_COMMAND_INCREMENT_PCM_WRITE_POINTER  
```
  
### Members  
  
*contextIndex*  
Type: UINT32  
  
Index of a context to be updated.
  
  
*increment*  
Type: UINT32  
  
Amount by which the pointer is to be incremented.  
  
## Remarks

Used by `ACP_COMMAND_TYPE_UPDATE_PCM_CONTEXT` to update the PCM context write pointer. It is used only when the PCM context is in circular mode. See the [Guidelines for using Sample Rate Conversion for PCM and XMA data section of Overview of ACP](acp-overview.md#ID4EUPAC).
  
## Requirements  
  
**Header:** acphal.h
  
**Supported platforms:** Xbox One family consoles and Xbox Series consoles  
  
## See also  
[ACP_COMMAND_TYPE](../enums/acp_command_type.md)  
[SubmitCommand](../interfaces/IAcpHal/methods/iacphal_submitcommand.md)  
[AcpHal](../reference\audio\acphal/acphal_members.md)
  
  


