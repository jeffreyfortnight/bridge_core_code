---
author: sdgmiller
title: "D3D12XBOX_SYNC_PARAMS (Xbox Series consoles)"
description: "GPU Synchronization paramaters used in various APIs"
kindex: D3D12XBOX_SYNC_PARAMS
ms.author: jackell
ms.topic: reference
edited: 00/00/0000
ms.date: '08/01/2022'
permissioned-type: secret
---

# D3D12XBOX_SYNC_PARAMS (Xbox Series consoles)  

GPU Synchronization paramaters used APIs such as: [Signal2X](../interfaces/ID3D12CommandQueue/methods/id3d12commandqueue_signal2x.md), [WaitX](../interfaces/ID3D12CommandQueue/methods/id3d12commandqueue_waitx.md) and [ResourceBarrierX](../interfaces/ID3D12GraphicsCommandList6/methods/id3d12graphicscommandlist6_resourcebarrierx.md)

## Syntax  
  
```cpp
typedef struct D3D12XBOX_SYNC_PARAMS {  
    D3D12XBOX_SYNC_FLAGS SyncFlags;  
    D3D12XBOX_SYNC_CONTROL_FLAGS ControlFlags;  
    D3D12_GPU_VIRTUAL_ADDRESS BaseAddress;  
    SIZE_T SizeInBytes;  
} D3D12XBOX_SYNC_PARAMS  
```
  
### Members  
  
*SyncFlags*  
Type: [D3D12XBOX_SYNC_FLAGS](../enums/d3d12xbox_sync_flags.md)  
  
Indicate which level of cache and GPU block this sync should target.
  
*ControlFlags*  
Type: [D3D12XBOX_SYNC_CONTROL_FLAGS](../enums/d3d12xbox_sync_control_flags.md)  
  
Indicate which Command Processor Engine(s) this sync should be executed on.
  
*BaseAddress*  
Type: D3D12_GPU_VIRTUAL_ADDRESS  
  
The base virtual address to invalidate from the GPU L2 (if requested).
  
*SizeInBytes*  
Type: SIZE_T  
  
How many bytes starting from the base address to invalidate from the GPU L2 (if requested).
  
## Remarks  
  
Please refer to the synchronization ATG paper for a detail explaination of GPU synchronization on Xbox.
  
## Requirements  
  
**Header:** d3d12_xs.h  
**Supported Platforms**: Xbox Series consoles  
  
## See also  
[d3d12_xs](../gc\reference\graphics\d3d12_xs/d3d12_xs_members.md)  

  
  

