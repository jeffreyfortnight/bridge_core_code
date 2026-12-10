---
author: M-Stahl
title: "AcpHal (API contents)"
description: "AcpHal APIs"
kindex: AcpHal
ms.topic: article
edited: 06/27/2019
ms.date: '08/01/2022'
permissioned-type: private
---

# AcpHal  
  
  
## Interfaces  
  
| Interface | Description |  
| --- | --- |  
| [IAcpHal](../reference\audio\acphal\interfaces\IAcpHal\methods/iacphal_popmessage.md) | Allows interaction with the ACP. |  
  
## Functions  
  
| Function | Description |  
| --- | --- |  
| [AcpHalAllocateShapeContexts](../reference\audio\acphal\functions/acphalallocateshapecontexts.md) | Allocates context arrays for SHAPE and XMA. |  
| [AcpHalCreate](../reference\audio\acphal\functions/acphalcreate.md) | Creates an instance of the ACP interface. |  
| [AcpHalReleaseShapeContexts](../reference\audio\acphal\functions/acphalreleaseshapecontexts.md) | Releases SHAPE and XMA context arrays. |  
  
## Structures  
  
| Structure | Description |  
| --- | --- |  
| [ACP_COMMAND_ENABLE_OR_DISABLE_XMA_CONTEXT](../reference\audio\acphal\structs/acp_command_enable_or_disable_xma_contexts.md) | Command for enabling or disabling an XMA context. |  
| [ACP_COMMAND_ENABLE_OR_DISABLE_XMA_CONTEXTS](./structs/acp_command_enable_or_disable_xma_contexts.md) | Command for enabling or disabling a series of XMA contexts. |  
| [ACP_COMMAND_INCREMENT_DMA_POINTER](./structs/acp_command_increment_dma_pointer.md) | Command for updating a DMA read or write pointer. |  
| [ACP_COMMAND_INCREMENT_PCM_WRITE_POINTER](./structs/acp_command_increment_pcm_write_pointer.md) | Command for updating a PCM write pointer. |  
| [ACP_COMMAND_INCREMENT_XMA_WRITE_BUFFER_OFFSET_READ](./structs/acp_command_increment_xma_write_buffer_offset_read.md) | Increments the read offset of the output buffer of a SHAPE_XMA_CONTEXT structure. |  
| [ACP_COMMAND_LOAD_SHAPE_FLOWGRAPH](./structs/acp_command_load_shape_flowgraph.md) | Command for loading a flowgraph. |  
| [ACP_COMMAND_MESSAGE](./structs/acp_command_message.md) | Registers or unregisters one or more command messages. |  
| [ACP_COMMAND_UPDATE_ALL_CONTEXTS](./structs/acp_command_update_all_contexts.md) | Command for updating arrays of all SHAPE context types. |  
| [ACP_COMMAND_UPDATE_CONTEXTS](./structs/acp_command_update_contexts.md) | Command for updating an array of a single SHAPE context type. |  
| [ACP_COMMAND_UPDATE_DMA_CONTEXT](../reference\audio\acphal\structs/acp_command_update_dma_context.md) | Command for updating a DMA context. |  
| [ACP_COMMAND_UPDATE_DMA_READ_CONTEXT_ENTRY](./structs/acp_command_update_dma_read_context_entry.md) | Entry for updating a SHAPE_DMA_CONTEXT that reads from a mix buffer. |  
| [ACP_COMMAND_UPDATE_DMA_WRITE_CONTEXT_ENTRY](./structs/acp_command_update_dma_write_context_entry.md) | Entry for updating a SHAPE_DMA_CONTEXT that writes to a mix buffer. |  
| [ACP_COMMAND_UPDATE_EQCOMP_CONTEXT](../reference\audio\acphal\structs/acp_command_update_eqcomp_context_entry.md) | Command for updating an EQ/Comp context. |  
| [ACP_COMMAND_UPDATE_EQCOMP_CONTEXT_ENTRY](./structs/acp_command_update_eqcomp_context_entry.md) | Entry for updating SHAPE_EQCOMP_CONTEXT. |  
| [ACP_COMMAND_UPDATE_FILTVOL_CONTEXT](../reference\audio\acphal\structs/acp_command_update_filtvol_context.md) | Command for updating a Filter/Volume context. |  
| [ACP_COMMAND_UPDATE_FILTVOL_CONTEXT_ENTRY](./structs/acp_command_update_filtvol_context_entry.md) | Entry for updating SHAPE_FILTVOL_CONTEXT. |  
| [ACP_COMMAND_UPDATE_PCM_CONTEXT](../reference\audio\acphal\structs/acp_command_update_pcm_context_entry.md) | Command for updating a PCM context. |  
| [ACP_COMMAND_UPDATE_PCM_CONTEXT_ENTRY](./structs/acp_command_update_pcm_context_entry.md) | Entry for updating a SHAPE_PCM_CONTEXT. |  
| [ACP_COMMAND_UPDATE_SRC_CONTEXT](../reference\audio\acphal\structs/acp_command_update_src_context_entry.md) | Command for updating an SRC context. |  
| [ACP_COMMAND_UPDATE_SRC_CONTEXT_ENTRY](./structs/acp_command_update_src_context_entry.md) | Entry for updating SHAPE_SRC_CONTEXT. |  
| [ACP_COMMAND_UPDATE_XMA_CONTEXT](../reference\audio\acphal\structs/acp_command_update_xma_context_entry.md) | Command for updating an XMA context. |  
| [ACP_COMMAND_UPDATE_XMA_CONTEXT_ENTRY](./structs/acp_command_update_xma_context_entry.md) | Entry for updating a SHAPE_XMA_CONTEXT. |  
| [ACP_COMMAND_UPDATE_XMA_READ_BUFFER](./structs/acp_command_update_xma_read_buffer.md) | Updates all the elements of a SHAPE_XMA_CONTEXT required for streaming encoded data. |  
| [ACP_MESSAGE](./structs/acp_message.md) | Message from the ACP. |  
| [ACP_MESSAGE_AUDIO_FRAME_START](./structs/acp_message_audio_frame_start.md) | Audio frame start message. |  
| [ACP_MESSAGE_COMMAND_COMPLETED](./structs/acp_message_command_completed.md) | An ACP command has completed. |  
| [ACP_MESSAGE_ERROR](./structs/acp_message_error.md) | Error message from the ACP. |  
| [ACP_MESSAGE_FLOWGRAPH_COMPLETED](./structs/acp_message_flowgraph_completed.md) | Flowgraph completed message. |  
| [ACP_MESSAGE_FLOWGRAPH_TERMINATED](./structs/acp_message_flowgraph_terminated.md) | Flowgraph terminated message. |  
| [ACP_MESSAGE_SHAPE_COMMAND_BLOCKED](./structs/acp_message_shape_command_blocked.md) | SHAPE command (SRC or DMA) context is blocked. |  
| [SHAPE_CONTEXTS](./structs/shape_contexts.md) | SHAPE context data. |  
| [SHARED_SHAPE_CONTEXTS](./structs/shared_shape_contexts.md) | This structure is used when sharing SHAPE and XMA resources with XAudio2. |  
  
## Enumerations  
  
| Enumeration | Description |  
| --- | --- |  
| [ACP_COMMAND_TYPE](../reference\audio\acphal\enums/acp_command_type.md) | Enumerates the ACP command types. |  
| [ACP_FLOWGRAPH_TERMINATED_REASON](./enums/acp_flowgraph_terminated_reason.md) | The reasons flowgraph processing was terminated. |  
| [ACP_MESSAGE_TYPE](../reference\audio\acphal\enums/acp_message_type.md) | Enumerates the ACP message types. |  
| [ACP_SUBMIT_COMMAND_TYPE](../reference\audio\acphal\enums/acp_submit_command_type.md) | Indicates whether to check the command to be submitted and all past commands are completed before returning. |  

  




