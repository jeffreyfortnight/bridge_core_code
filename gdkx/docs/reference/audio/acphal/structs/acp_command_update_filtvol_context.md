---
author: M-Stahl
title: "ACP_COMMAND_UPDATE_FILTVOL_CONTEXT"
description: "Command for updating a Filter/Volume context."
kindex: ACP_COMMAND_UPDATE_FILTVOL_CONTEXT
ms.topic: reference
edited: 06/27/2019
ms.date: '08/01/2022'
permissioned-type: private
---

# ACP_COMMAND_UPDATE_FILTVOL_CONTEXT  

Command for updating a Filter/Volume context. 
  
## Syntax  
  
```cpp
typedef struct ACP_COMMAND_UPDATE_FILTVOL_CONTEXT {  
    UINT32 contextIndex;  
    UINT32 updateMask;  
    APU_ADDRESS contextData;  
} ACP_COMMAND_UPDATE_FILTVOL_CONTEXT  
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
| SHAPE_FILTVOL_UPDATE_GAIN  | 0x00000001 |  
| SHAPE_FILTVOL_UPDATE_GAIN_TARGET  | 0x00000002 |  
| SHAPE_FILTVOL_UPDATE_HEADROOM  | 0x00000004 |  
| SHAPE_FILTVOL_UPDATE_SVF_MODE  | 0x00000008 |  
| SHAPE_FILTVOL_UPDATE_Q_RECIP  | 0x00000010 |  
| SHAPE_FILTVOL_UPDATE_Q_RECIP_TARGET | 0x00000020 |  
| SHAPE_FILTVOL_UPDATE_FC  | 0x00000040 |  
| SHAPE_FILTVOL_UPDATE_FC_TARGET  | 0x00000080 |  
| SHAPE_FILTVOL_UPDATE_MASK  | 0x000000ff |  

  
*contextData*  
Type: APU_ADDRESS  
  
Physical address of the context data to be updated. Refer to the [SHAPE_FILTVOL_CONTEXT](../../shapefiltvolcontext/structs/shape_filtvol_context.md) structure.
  
## Remarks

Used by `ACP_COMMAND_TYPE_UPDATE_FILTVOL_CONTEXT` to update the specified Filter/Volume context. See the [ACP_COMMAND_TYPE](../enums/acp_command_type.md) enumeration. The context cannot be updated if it is already in the command queue.
  
## Requirements  
  
**Header:** acphal.h
  
**Supported platforms:** Xbox One family consoles and Xbox Series consoles  
  

## Conceptual documentation

- [ACP overview](../features\console\audio\overviews/acp-overview.md)

## See also  
[ACP_COMMAND_TYPE](../enums/acp_command_type.md)  
[SubmitCommand](../interfaces/IAcpHal/methods/iacphal_submitcommand.md)  
[AcpHal](../reference\audio\acphal/acphal_members.md)  
  



