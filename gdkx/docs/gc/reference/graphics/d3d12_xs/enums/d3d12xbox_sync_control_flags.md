---
author: sdgmiller
title: "D3D12XBOX_SYNC_CONTROL_FLAGS (Xbox Series consoles)"
description: "Specifies flags that provide additional control of synchronization operations in several synchronization APIs."
kindex: D3D12XBOX_SYNC_CONTROL_FLAGS
ms.author: xgdev
ms.topic: reference
edited: 00/00/0000
ms.date: '08/01/2022'
permissioned-type: secret
---

# D3D12XBOX_SYNC_CONTROL_FLAGS (Xbox Series consoles)  

Specifies flags that provide additional control of synchronization operations in [SyncTopOfPipeX](../interfaces/ID3D12GraphicsCommandList6/methods/id3d12graphicscommandlist6_synctopofpipex.md), [SyncBottomOfPipeX](../interfaces/ID3D12GraphicsCommandList6/methods/id3d12graphicscommandlist6_syncbottomofpipex.md), [Write32BitValueBottomOfPipe2X](../interfaces/ID3D12GraphicsCommandList6/methods/id3d12graphicscommandlist6_write32bitvaluebottomofpipe2x.md), [Write64BitValueBottomOfPipe2X](../interfaces/ID3D12GraphicsCommandList6/methods/id3d12graphicscommandlist6_write64bitvaluebottomofpipe2x.md), [WaitX](../interfaces/ID3D12CommandQueue/methods/id3d12commandqueue_waitx.md), and [Signal2X](../interfaces/ID3D12CommandQueue/methods/id3d12commandqueue_signal2x.md).  

## Syntax  
  
```cpp
typedef enum D3D12XBOX_SYNC_CONTROL_FLAGS  : UINT  
{  
    D3D12XBOX_SYNC_CONTROL_FLAG_NONE = 0x00000000,  
    D3D12XBOX_SYNC_CONTROL_FLAG_TOP_SELECT_ENGINE_PFP = 0x80000000,  
    D3D12XBOX_SYNC_CONTROL_FLAG_TOP_SELECT_ENGINE_CE = 0x40000000,  
    D3D12XBOX_SYNC_CONTROL_FLAG_IDLE_SELECT_ENGINE_PFP = 0x20000000,  
    D3D12XBOX_SYNC_CONTROL_FLAG_IDLE_SELECT_ENGINE_CE = D3D12XBOX_SYNC_CONTROL_FLAG_TOP_SELECT_ENGINE_CE,  
    D3D12XBOX_SYNC_CONTROL_FLAG_CPDMA_SELECT_ENGINE_PFP = 0x01000000,  
    D3D12XBOX_SYNC_CONTROL_FLAG_GCR_SEQUENCE_FORWARD    = 0x00010000,  
    D3D12XBOX_SYNC_CONTROL_FLAG_GCR_SEQUENCE_REVERSE    = 0x00020000,  
} D3D12XBOX_SYNC_CONTROL_FLAGS  
```  
  
## Constants  
  
| Constant | Description |
| --- | --- |
| D3D12XBOX_SYNC_CONTROL_FLAG_NONE | No flags. |  
| D3D12XBOX_SYNC_CONTROL_FLAG_TOP_SELECT_ENGINE_PFP | This flag instructs the pre-fetch parser engine (PFP) to perform the cache flushes that are specified by top-of-pipe synchronization, instead of the micro-engine (ME). |  
| D3D12XBOX_SYNC_CONTROL_FLAG_TOP_SELECT_ENGINE_CE | This flag instructs the constant engine (CE) to block until completion of any top-of-pipe synchronization operations. |  
| D3D12XBOX_SYNC_CONTROL_FLAG_IDLE_SELECT_ENGINE_PFP | This flag instructs the pre-fetch parser engine (PFP) to participate in [D3D12XBOX_SYNC_FLAG_IDLE](./d3d12xbox_sync_flags.md) synchronization directives. |  
| D3D12XBOX_SYNC_CONTROL_FLAG_IDLE_SELECT_ENGINE_CE | This flag instructs the constant engine (CE) to participate in [D3D12XBOX_SYNC_FLAG_IDLE](./d3d12xbox_sync_flags.md) synchronization directives. |  
| D3D12XBOX_SYNC_CONTROL_FLAG_CPDMA_SELECT_ENGINE_PFP | This flag causes the [D3D12XBOX_SYNC_FLAG_SYNC_CPDMA](./d3d12xbox_sync_flags.md) flag to wait for pre-fetch parser engine (PFP) CPDMA transactions instead of micro-engine (ME) CPDMA transactions. |  
| D3D12XBOX_SYNC_CONTROL_FLAG_GCR_SEQUENCE_FORWARD | Apply the associated GCR synchronization operations in a forward sequence order of GL0, GL1, and then GL2 (operations are applied in parallel on the caches by default). |  
| D3D12XBOX_SYNC_CONTROL_FLAG_GCR_SEQUENCE_REVERSE | Apply the associated GCR synchronization operations in a reverse sequence order of GL2, GL1, and then GL0 (operations are applied in parallel on the caches by default). |  
  
## Remarks  
  
Used in conjunction with a set of associated [D3D12XBOX_SYNC_FLAGS](./d3d12xbox_sync_flags.md) in the following APIs to control how the synchronization should be applied:

* This enumeration is passed into [SyncTopOfPipeX](../interfaces/ID3D12GraphicsCommandList6/methods/id3d12graphicscommandlist6_synctopofpipex.md).  
* This enumeration is passed into [SyncBottomOfPipeX](../interfaces/ID3D12GraphicsCommandList6/methods/id3d12graphicscommandlist6_syncbottomofpipex.md).  
* This enumeration is passed into [Write32BitValueBottomOfPipe2X](../interfaces/ID3D12GraphicsCommandList6/methods/id3d12graphicscommandlist6_write32bitvaluebottomofpipe2x.md).  
* This enumeration is passed into [Write64BitValueBottomOfPipe2X](../interfaces/ID3D12GraphicsCommandList6/methods/id3d12graphicscommandlist6_write64bitvaluebottomofpipe2x.md).  
* This enumeration is indirectly passed into [WaitX](../interfaces/ID3D12CommandQueue/methods/id3d12commandqueue_waitx.md).  
* This enumeration is indirectly passed into [Signal2X](../interfaces/ID3D12CommandQueue/methods/id3d12commandqueue_signal2x.md).  

Also indirectly returned by [ResourceBarrierX](../interfaces/ID3D12GraphicsCommandList6/methods/id3d12graphicscommandlist6_resourcebarrierx.md) (through the [D3D12XBOX_RESOURCE_BARRIER_SUMMARY_ACTIONS](../structs/d3d12xbox_resource_barrier_summary_actions.md)) structure.  
  
## Requirements  
  
**Header:** d3d12_xs.h
**Supported Platforms**: Xbox Series consoles
  
## See also  

[d3d12_xs](../gc\reference\graphics\d3d12_xs/d3d12_xs_members.md)  
[D3D12XBOX_RESOURCE_BARRIER_SUMMARY_ACTIONS](../structs/d3d12xbox_resource_barrier_summary_actions.md)  
[D3D12XBOX_SYNC_FLAGS](./d3d12xbox_sync_flags.md)  
[ResourceBarrierX](../interfaces/ID3D12GraphicsCommandList6/methods/id3d12graphicscommandlist6_resourcebarrierx.md)  
[Signal2X](../interfaces/ID3D12CommandQueue/methods/id3d12commandqueue_signal2x.md)  
[SyncTopOfPipeX](../interfaces/ID3D12GraphicsCommandList6/methods/id3d12graphicscommandlist6_synctopofpipex.md)  
[SyncBottomOfPipeX](../interfaces/ID3D12GraphicsCommandList6/methods/id3d12graphicscommandlist6_syncbottomofpipex.md)  
[Write32BitValueBottomOfPipe2X](../interfaces/ID3D12GraphicsCommandList6/methods/id3d12graphicscommandlist6_write32bitvaluebottomofpipe2x.md)  
[Write64BitValueBottomOfPipe2X](../interfaces/ID3D12GraphicsCommandList6/methods/id3d12graphicscommandlist6_write64bitvaluebottomofpipe2x.md)  
[WaitX](../interfaces/ID3D12CommandQueue/methods/id3d12commandqueue_waitx.md)  
  


