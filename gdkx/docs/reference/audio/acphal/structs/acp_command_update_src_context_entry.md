---
author: M-Stahl
title: "ACP_COMMAND_UPDATE_SRC_CONTEXT_ENTRY"
description: "Entry for updating SHAPE_SRC_CONTEXT."
kindex: ACP_COMMAND_UPDATE_SRC_CONTEXT_ENTRY
ms.topic: reference
edited: 06/27/2019
ms.date: '08/01/2022'
permissioned-type: private
---

# ACP_COMMAND_UPDATE_SRC_CONTEXT_ENTRY  

Entry for updating `SHAPE_SRC_CONTEXT`.   

## Syntax  
  
```cpp
typedef struct ACP_COMMAND_UPDATE_SRC_CONTEXT_ENTRY {  
    UINT32 contextIndex;  
    UINT32 samplingIncrementTarget;  
} ACP_COMMAND_UPDATE_SRC_CONTEXT_ENTRY  
```
  
### Members  
  
*contextIndex*  
Type: UINT32  
  
Index in the range of 0 to `ACP_MAX_NUM_SRC_CONTEXTS`.  
  
*samplingIncrementTarget*  
Type: UINT32  
  
Replaces the existing value of `SHAPE_SRC_CONTEXT::samplingIncrement`.  
  
## Remarks  
  
This structure is used by the `ACP_COMMAND_UPDATE_CONTEXTS` and `ACP_COMMAND_UPDATE_ALL_CONTEXTS` commands to update a single Sample Rate Convertor (SRC) context. Use the command to update only a small number of contexts per audio frame; updating a large number of contexts is not efficient. See the [Rendering audio section of Overview of ACP](acp-overview.md#ID4E6C) for more detail.  

This structure also includes the following inline method:  

```cpp
inline void SetPitchTarget(float pitchTarget) // pitchTarget is in the range SHAPE_SRC_MIN_PITCH to SHAPE_SRC_MAX_PITCH.
{
    samplingIncrementTarget = PitchToShapeSrcSamplingIncrement(pitchTarget);
}  
```  
  
## Requirements  
  
**Header:** acphal.h
  
**Supported platforms:** Xbox One family consoles and Xbox Series consoles  
  
## See also  
[ACP_COMMAND_TYPE](../enums/acp_command_type.md)  
[SubmitCommand](../interfaces/IAcpHal/methods/iacphal_submitcommand.md)  
[AcpHal](../reference\audio\acphal/acphal_members.md)
  


