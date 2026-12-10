---
author: M-Stahl
title: "ACP_COMMAND_UPDATE_EQCOMP_CONTEXT"
description: "Command for updating an EQ/Comp context."
kindex: ACP_COMMAND_UPDATE_EQCOMP_CONTEXT
ms.topic: reference
edited: 06/27/2019
ms.date: '08/01/2022'
permissioned-type: private
---

# ACP_COMMAND_UPDATE_EQCOMP_CONTEXT  

Command for updating an EQ/Comp context.   

## Syntax  
  
```cpp
typedef struct ACP_COMMAND_UPDATE_EQCOMP_CONTEXT {  
    UINT32 contextIndex;  
    UINT32 updateMask;  
    APU_ADDRESS contextData;  
} ACP_COMMAND_UPDATE_EQCOMP_CONTEXT  
```
  
### Members  
  
*contextIndex*  
Type: UINT32  
  
Index of a context to update.  
  
*updateMask*  
Type: UINT32  
  
One or more update flags.
  
| Flag | Value |  
| --- | --- |  
| SHAPE_EQCOMP_UPDATE_EQA_COEFFICIENTS  | 0x00000001 |  
| SHAPE_EQCOMP_UPDATE_EQB_COEFFICIENTS  | 0x00000002 |  
| SHAPE_EQCOMP_UPDATE_EQC_COEFFICIENTS  | 0x00000004 |  
| SHAPE_EQCOMP_UPDATE_EQA_COEFFICIENTS_TARGET | 0x00000008 |  
| SHAPE_EQCOMP_UPDATE_EQB_COEFFICIENTS_TARGET | 0x00000010 |  
| SHAPE_EQCOMP_UPDATE_EQC_COEFFICIENTS_TARGET | 0x00000020 |  
| SHAPE_EQCOMP_UPDATE_COMP_ATTACK  | 0x00000040 |  
| SHAPE_EQCOMP_UPDATE_COMP_RELEASE  | 0x00000080 |  
| SHAPE_EQCOMP_UPDATE_COMP_THRESHOLD  | 0x00000100 |  
| SHAPE_EQCOMP_UPDATE_COMP_ONE_OVER_RATIO  | 0x00000200 |  
| SHAPE_EQCOMP_UPDATE_COMP_GAIN  | 0x00000400 |  
| SHAPE_EQCOMP_UPDATE_COMP_GAIN_TARGET  | 0x00000800 |  
| SHAPE_EQCOMP_UPDATE_COMP_ENABLE  | 0x00001000 |  
| SHAPE_EQCOMP_UPDATE_COMP_LOG_GAIN  | 0x00002000 |  
| SHAPE_EQCOMP_UPDATE_COMP_EXPAND  | 0x00004000 |  
| SHAPE_EQCOMP_UPDATE_COMP_SIDECHAIN_MODE  | 0x00008000 |  
| SHAPE_EQCOMP_UPDATE_COMP_MODE  | 0x00010000 |  
| SHAPE_EQCOMP_UPDATE_MASK  | 0x0001ffff |  
  
*contextData*  
Type: APU_ADDRESS  
  
Physical address of the context data to be updated. Refer to the [SHAPE_EQCOMP_CONTEXT](../../shapeeqcompcontext/structs/shape_eqcomp_context.md) structure.
  
## Remarks

Used by `ACP_COMMAND_TYPE_UPDATE_EQCOMP_CONTEXT` to update the specified EQ/Comp context. See the [ACP_COMMAND_TYPE](../enums/acp_command_type.md) enumeration. The context cannot be updated if it is already in the command queue.

## Requirements  
  
**Header:** acphal.h
  
**Supported platforms:** Xbox One family consoles and Xbox Series consoles  
  

## Conceptual documentation

- [ACP overview](../features\console\audio\overviews/acp-overview.md)

## See also  
[ACP_COMMAND_TYPE](../enums/acp_command_type.md)  
[SubmitCommand](../interfaces/IAcpHal/methods/iacphal_submitcommand.md)  
[AcpHal](../reference\audio\acphal/acphal_members.md)
  



