---
author: sdgmiller
title: "SyncTopOfPipeX (Xbox Series consoles)"
description: "Execute a set of synchronization operations at the top of the graphics pipeline."
kindex:
- ID3D12GraphicsCommandList6::SyncTopOfPipeX
- SyncTopOfPipeX
ms.author: xgdev
ms.topic: reference
edited: 00/00/0000
ms.date: '08/01/2022'
permissioned-type: secret
---

# ID3D12GraphicsCommandList6::SyncTopOfPipeX (Xbox Series consoles)  

Execute a set of synchronization operations at the top of the graphics pipeline.
These synchronization operations are initiated by the GPU command processor.
The GPU command processor then blocks until the synchronization operations are complete.

## Syntax  
  
```cpp
void SyncTopOfPipeX(  
         D3D12XBOX_SYNC_FLAGS SyncFlags,  
         D3D12XBOX_SYNC_CONTROL_FLAGS ControlFlags,  
         D3D12_GPU_VIRTUAL_ADDRESS BaseAddress,  
         SIZE_T SizeInBytes  
)  
```  
  
### Parameters  
  
*SyncFlags* &nbsp;&nbsp;\_In\_  
Type: [D3D12XBOX_SYNC_FLAGS](../../../enums/d3d12xbox_sync_flags.md)  
  
Bitwise-OR combination of *D3D12XBOX_SYNC_FLAGS* flags that define the set of synchronization operations to perform.  
  
*ControlFlags* &nbsp;&nbsp;\_In\_  
Type: [D3D12XBOX_SYNC_CONTROL_FLAGS](../../../enums/d3d12xbox_sync_control_flags.md)  
  
Bitwise-OR combination of *D3D12XBOX_SYNC_CONTROL_FLAGS* flags that define a set of synchronization control modifications.  
  
*BaseAddress* &nbsp;&nbsp;\_In\_  
Type: D3D12_GPU_VIRTUAL_ADDRESS  
  
Base address of the memory range upon which to perform the synchronization. 
  
*SizeInBytes* &nbsp;&nbsp;\_In\_  
Type: SIZE_T  
  
Size, in bytes, of the memory range pointed to by the *BaseAddress* parameter.  To apply the synchronization operations to all memory, specify a *BaseAddress* value of 0 and a *SizeInBytes* of *D3D12XBOX_FLUSH_RANGE_ALL*.
  
### Return value  

Type: void
    
## Remarks  
  
The order in which the specified synchronizations will be execute is as follows:

* *D3D12XBOX_SYNC_FLAG_SYNC_CPDMA*  
* *D3D12XBOX_SYNC_FLAG_PFP_SYNC_ME*  
* *D3D12XBOX_SYNC_FLAG_IDLE*  
* *D3D12XBOX_SYNC_FLAG_BASE_COHERENCY*, *D3D12XBOX_SYNC_FLAG_COLOR_BLOCK_COHERENCY*, and *D3D12XBOX_SYNC_FLAG_DEPTH_BLOCK_COHERENCY*  
* *D3D12XBOX_SYNC_FLAG_COLOR_BLOCK_INVALIDATE* and *D3D12XBOX_SYNC_FLAG_DEPTH_BLOCK_INVALIDATE*  
* GCR invalidation and writebacks (*D3D12XBOX_SYNC_FLAG_nCACHE_x* and *D3D12XBOX_SYNC_FLAG_GLx*)
  
The control flags [D3D12XBOX_SYNC_CONTROL_FLAG_TOP_SELECT_ENGINE_PFP](../../../enums/d3d12xbox_sync_control_flags.md) and
[D3D12XBOX_SYNC_CONTROL_FLAG_TOP_SELECT_ENGINE_CE](../../../enums/d3d12xbox_sync_control_flags.md) can be used to specify which components of the
command processor (CP) will be blocked until the specified sync operations are completed. Additionally the
[D3D12XBOX_SYNC_CONTROL_FLAG_IDLE_SELECT_ENGINE_PFP](../../../enums/d3d12xbox_sync_control_flags.md) and
[D3D12XBOX_SYNC_CONTROL_FLAG_IDLE_SELECT_ENGINE_CE](../../../enums/d3d12xbox_sync_control_flags.md) flags can be used to control which components of the
CP participate in the idle operation. In the case of [D3D12XBOX_SYNC_FLAG_SYNC_CPDMA](../../../enums/d3d12xbox_sync_flags.md), the pre-fetch parser (PFP) has
its own CPDMA queue, separate from the micro-engine (ME), and so the [D3D12XBOX_SYNC_CONTROL_FLAG_CPDMA_SELECT_ENGINE_PFP](../../../enums/d3d12xbox_sync_control_flags.md)
flag can be used to wait on the PFP's in-flight CPDMA requests rather than the ME's. [D3D12XBOX_SYNC_FLAG_PFP_SYNC_ME](../../../enums/d3d12xbox_sync_control_flags.md) can be
used to block the PFP while waiting for ME CPDMA transactions.
  
## Requirements  
  
**Header:** d3d12_xs.h
  
**Library:** ****.lib
**Supported Platforms**: Xbox Series consoles
  
## See also  

[D3D12XBOX_SYNC_CONTROL_FLAGS](../../../enums/d3d12xbox_sync_control_flags.md)  
[D3D12XBOX_SYNC_FLAGS](../../../enums/d3d12xbox_sync_flags.md)  
[ID3D12GraphicsCommandList6](./id3d12graphicscommandlist6_prefetchpipelinestatex.md)  
[SyncBottomOfPipeX](./id3d12graphicscommandlist6_syncbottomofpipex.md)  

  
  

