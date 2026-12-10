---
author: sdgmiller
title: "D3D12XBOX_RESOURCE_BARRIER_SUMMARY_ACTIONS (Xbox Series consoles)"
description: "Provides a summary of actions performed on behalf of resource barriers."
kindex: D3D12XBOX_RESOURCE_BARRIER_SUMMARY_ACTIONS
ms.author: xgdev
ms.topic: reference
edited: 00/00/0000
ms.date: '08/01/2022'
permissioned-type: secret
---

# D3D12XBOX_RESOURCE_BARRIER_SUMMARY_ACTIONS (Xbox Series consoles)  

A summary union of all synchronization and decompression actions performed on behalf of the list of barriers provided to [ResourceBarrierX](../interfaces/ID3D12GraphicsCommandList6/methods/id3d12graphicscommandlist6_resourcebarrierx.md).

## Syntax  
  
```cpp
typedef struct D3D12XBOX_RESOURCE_BARRIER_SUMMARY_ACTIONS {  
    D3D12XBOX_SYNC_PARAMS SyncBottomOfPipe;  
    D3D12XBOX_SYNC_PARAMS SyncTopOfPipe;  
    D3D12XBOX_RESOURCE_BARRIER_SUPPLEMENTAL_ACTIONS Supplemental;  
} D3D12XBOX_RESOURCE_BARRIER_SUMMARY_ACTIONS  
```
  
### Members  
  
*SyncBottomOfPipe*  
Type: [D3D12XBOX_SYNC_PARAMS](./d3d12xbox_sync_params.md)  
  
A union of the bottom-of-pipe synchronization and control operations performed on behalf of the barriers.
  
*SyncTopOfPipe*  
Type: [D3D12XBOX_SYNC_PARAMS](./d3d12xbox_sync_params.md)  
  
A union of the top-of-pipe synchronization and control operations performed on behalf of the barriers.
  
*Supplemental*  
Type: [D3D12XBOX_RESOURCE_BARRIER_SUPPLEMENTAL_ACTIONS](../enums/d3d12xbox_resource_barrier_supplemental_actions.md)  
  
A union of the decompression and supplemental wait operations performed on behalf of the barriers.  
  
## Remarks  
  
The summary actions provide a report on how a set of barriers translate into low-level GPU operations.  
  
## Requirements  
  
**Header:** d3d12_xs.h  
**Supported Platforms**: Xbox Series X&#124;S  
  
## See also  
[d3d12_xs](../gc\reference\graphics\d3d12_xs/d3d12_xs_members.md)  

  
  


