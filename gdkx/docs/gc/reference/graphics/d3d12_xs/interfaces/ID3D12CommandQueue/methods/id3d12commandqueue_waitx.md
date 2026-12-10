---
author: sdgmiller
title: "WaitX (Xbox Series consoles)"
description: "Provides the same functionality as Wait() but with additional control over the wait and cache flushes."
kindex:
- ID3D12CommandQueue::WaitX
- WaitX
ms.author: xgdev
ms.topic: reference
edited: 00/00/0000
ms.date: 02/15/2023
permissioned-type: secret
---

# ID3D12CommandQueue::WaitX (Xbox Series consoles)  

Provides the same functionality as [Wait](https://learn.microsoft.com/windows/win32/api/d3d12/nf-d3d12-id3d12commandqueue-wait) but with additional control over which command processor (CP)
components participate in the wait and any associated cache flushes.

## Syntax  
  
```cpp
HRESULT WaitX(
        ID3D12Fence* pFence,
        UINT64 Value,
        D3D12XBOX_SYNC_PARAMS* pSyncTopOfPipeParams)
```  
  
### Parameters  
  
*pFence* &nbsp;&nbsp;\_In\_  
Type: ID3D12Fence*  
  
A pointer to the ID3D12Fence object.  
  
*Value* &nbsp;&nbsp;\_In\_  
Type: UINT64  
  
The value that the command queue is waiting for the fence to reach or exceed. So when [ID3D12Fence::GetCompletedValue](https://learn.microsoft.com/windows/win32/api/d3d12/nf-d3d12-id3d12fence-getcompletedvalue)
is greater than or equal to Value, the wait is terminated.
  
*pSyncTopOfPipeParams* &nbsp;&nbsp;\_In\_opt\_  
Type: [D3D12XBOX_SYNC_PARAMS*](../../../structs/d3d12xbox_sync_params.md)  
  
An optional set of top-of-pipe synchronization and control directives. Any specified cache flushes are performed after the wait condition is satisfied. The
[D3D12XBOX_SYNC_CONTROL_FLAG_TOP_SELECT_ENGINE_PFP](../../../enums/d3d12xbox_sync_control_flags.md) and [D3D12XBOX_SYNC_CONTROL_FLAG_TOP_SELECT_ENGINE_CE](../../../enums/d3d12xbox_sync_control_flags.md)
flags can be used to control which CP components participate in the wait.
  
### Return value  

Type: HRESULT
  
One of the [Direct3D 12 return codes](https://msdn.microsoft.com/library/windows/desktop/dn706075(v=vs.85).aspx).
  
## Remarks  
  
Calling **WaitX** instead of **Wait** gives you control over which CP components participate in the wait and which cache flushes are performed immediately following. This can be used to improve performance. For instance,
[Wait](https://learn.microsoft.com/windows/win32/api/d3d12/nf-d3d12-id3d12commandqueue-wait) will cause the PFP and CE to block until the wait condition is satisfied. But, it's unnecessary to block the PFP and CE unless
you're transitioning a resource that is in the D3D12_RESOURCE_STATE_INDIRECT_ARGS state from a compute queue to a direct queue. The unnecessary synchronization can be avoided using this function by passing nullptr for
pSyncTopOfPipeParams or omitting the [D3D12XBOX_SYNC_CONTROL_FLAG_TOP_SELECT_ENGINE_PFP](../../../enums/d3d12xbox_sync_control_flags.md) and [D3D12XBOX_SYNC_CONTROL_FLAG_TOP_SELECT_ENGINE_CE](../../../enums/d3d12xbox_sync_control_flags.md) flags from
[D3D12XBOX_SYNC_PARAMS::ControlFlags](../../../structs/d3d12xbox_sync_params.md).

For information about fences, see **CPU/GPU Synchronization** in [Porting from Direct3D 11 to Direct3D 12](https://learn.microsoft.com/windows/win32/direct3d12/porting-from-direct3d-11-to-direct3d-12#cpugpu-synchronization).
  
## Requirements  
  
**Header:** d3d12_xs.h  
**Library:** d3d12_xs.lib  
**Supported Platforms**: Xbox Series consoles  
  
## See also  

[D3D12_SYNC_CONTROL_FLAGS](../../../enums/d3d12xbox_sync_control_flags.md)  
[Signal2X](../gc\reference\graphics\d3d12_x\interfaces\id3d12commandqueue/id3d12commandqueue.md)  
[SyncBottomOfPipeX](../../ID3D12GraphicsCommandList6/methods/id3d12graphicscommandlist6_syncbottomofpipex.md)  
[SyncTopOfPipeX](../../ID3D12GraphicsCommandList6/methods/id3d12graphicscommandlist6_synctopofpipex.md)  
[ID3D12CommandQueue](../gc\reference\graphics\d3d12_x\interfaces\id3d12commandqueue/id3d12commandqueue.md)


