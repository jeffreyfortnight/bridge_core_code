---
author: sdgmiller
title: "Signal2X (Xbox Series consoles)"
description: "Updates a fence to a specified value."
kindex:
- ID3D12CommandQueue::Signal2X
- Signal2X
ms.author: xgdev
ms.topic: reference
edited: 00/00/0000
ms.date: '08/01/2022'
permissioned-type: secret
---

# ID3D12CommandQueue::Signal2X (Xbox Series consoles)  

Updates a fence to a specified value.  

## Syntax  
  
```cpp
HRESULT Signal2X(  
         ID3D12Fence* pFence,  
         UINT64 Value,  
         D3D12XBOX_SYNC_PARAMS* pSyncBottomOfPipeParams,  
         D3D12XBOX_SYNC_PARAMS* pSyncTopOfPipeParams  
)  
```  
  
### Parameters  
  
*pFence* &nbsp;&nbsp;\_In\_  
Type: ID3D12Fence*  
  
A pointer to the ID3D12Fence object.  
  
*Value* &nbsp;&nbsp;\_In\_  
Type: UINT64  
  
The value to which the fence is to be set.  
  
*pSyncBottomOfPipeParams* &nbsp;&nbsp;\_In\_opt\_  
Type: [D3D12XBOX_SYNC_PARAMS*](../../../structs/d3d12xbox_sync_params.md)  
  
An optional set of bottom-of-pipe synchronization and control directives to perform when the fence is updated.  
  
*pSyncTopOfPipeParams* &nbsp;&nbsp;\_In\_opt\_  
Type: [D3D12XBOX_SYNC_PARAMS*](../../../structs/d3d12xbox_sync_params.md)  
  
This parameter is ignored. Please use [WaitX](../gc\reference\graphics\d3d12_x\interfaces\id3d12commandqueue/id3d12commandqueue.md) for top-of-pipe flushes required 
in a signal/wait pair. For other custom synchronization needs, please see [SyncBottomOfPipeX](../../ID3D12GraphicsCommandList6/methods/id3d12graphicscommandlist6_syncbottomofpipex.md) and [SyncTopOfPipeX](../../ID3D12GraphicsCommandList6/methods/id3d12graphicscommandlist6_synctopofpipex.md).  
  
### Return value  

Type: HRESULT
  
One of the [Direct3D 12 return codes](https://msdn.microsoft.com/library/windows/desktop/dn706075(v=vs.85).aspx). 
  
## Remarks  
  
Call **Signal2X**, not **Signal**. **Signal2X** gives full control over pipeline flushes (including none) when a signal is being executed.

For information about fences, see **CPU/GPU Synchronization** in [Porting from Direct3D 11 to Direct3D 12](https://learn.microsoft.com/windows/win32/direct3d12/porting-from-direct3d-11-to-direct3d-12#cpugpu-synchronization).
  
## Requirements  
  
**Header:** d3d12_xs.h  
**Library:** d3d12_xs.lib  
**Supported Platforms**: Xbox Series consoles  
  
## See also  

[WaitX](../gc\reference\graphics\d3d12_x\interfaces\id3d12commandqueue/id3d12commandqueue.md)  
[SyncBottomOfPipeX](../../ID3D12GraphicsCommandList6/methods/id3d12graphicscommandlist6_syncbottomofpipex.md)  
[SyncTopOfPipeX](../../ID3D12GraphicsCommandList6/methods/id3d12graphicscommandlist6_synctopofpipex.md)  
[ID3D12CommandQueue](../gc\reference\graphics\d3d12_x\interfaces\id3d12commandqueue/id3d12commandqueue.md)

  
  


