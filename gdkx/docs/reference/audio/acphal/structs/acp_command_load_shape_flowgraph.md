---
author: M-Stahl
title: "ACP_COMMAND_LOAD_SHAPE_FLOWGRAPH"
description: "Command for loading a flowgraph."
kindex: ACP_COMMAND_LOAD_SHAPE_FLOWGRAPH
ms.topic: reference
edited: 06/27/2019
quality: good
ms.date: '08/01/2022'
permissioned-type: private
---

# ACP_COMMAND_LOAD_SHAPE_FLOWGRAPH  

Command for loading a flowgraph.  

## Syntax  
  
```cpp
typedef struct ACP_COMMAND_LOAD_SHAPE_FLOWGRAPH {  
    UINT32 numCommands;  
    APU_ADDRESS flowgraph;  
    UINT32 persist;  
    UINT32 waitForStart;  
} ACP_COMMAND_LOAD_SHAPE_FLOWGRAPH  
```
  
### Members  
  
*numCommands*  
Type: UINT32  
  
Number of commands in the flowgraph.  
  
*flowgraph*  
Type: APU_ADDRESS  
  
Physical address of the flowgraph.  
  
*persist*  
Type: UINT32  
  
1 == persist over multiple frames; 0 == process once and discard.  
  
*waitForStart*  
Type: UINT32  
  
Set to 1 to wait for a start command (see Remarks).  
  
## Remarks  
  
Set the *waitForStart* flag to indicate that processing of the flowgraph is to wait for the `ACP_COMMAND_TYPE_START_FLOWGRAPH` command. A title can use this as one of several methods for synchronizing context updates with flowgraph processing. 

A title can submit a flowgraph with the *waitForStart* flag set. The ACP will hold on to the flowgraph but won't process it. The title can then directly manipulate the context data associated with the flowgraph, simply because the ACP is not processing the flowgraph. After updating the contexts, the title will issue the `ACP_COMMAND_TYPE_START_FLOWGRAPH` command that tells the ACP to start processing the flowgraph.

If the ACP is processing a flowgraph, the title should not modify any  context data directly. Instead, the title will do either of the following:

* Directly update the contexts when the ACP is not processing the flowgraph
* Use the UPDATE context commands:

  * [ACP_COMMAND_UPDATE_DMA_CONTEXT](./acp_command_update_dma_context.md)  
  * [ACP_COMMAND_UPDATE_EQCOMP_CONTEXT](./acp_command_update_eqcomp_context_entry.md)  
  * [ACP_COMMAND_UPDATE_FILTVOL_CONTEXT](./acp_command_update_filtvol_context.md)  
  * [ACP_COMMAND_UPDATE_PCM_CONTEXT](./acp_command_update_pcm_context_entry.md)  
  * [ACP_COMMAND_UPDATE_SRC_CONTEXT](./acp_command_update_src_context_entry.md)  
  * [ACP_COMMAND_UPDATE_XMA_CONTEXT](./acp_command_update_xma_context_entry.md)  
  
## Requirements  
  
**Header:** acphal.h
  
**Supported platforms:** Xbox One family consoles and Xbox Series consoles  
  

## Conceptual documentation

- [ACP overview](../features\console\audio\overviews/acp-overview.md)

## See also  
[AcpHal](../reference\audio\acphal/acphal_members.md)  
  



