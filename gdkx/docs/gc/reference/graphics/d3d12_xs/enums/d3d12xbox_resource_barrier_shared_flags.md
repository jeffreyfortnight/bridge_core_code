---
author: sdgmiller
title: "D3D12XBOX_RESOURCE_BARRIER_SHARED_FLAGS (Xbox Series consoles)"
description: "Flags used to control how ResourceBarrierX processing is performed."
kindex: D3D12XBOX_RESOURCE_BARRIER_SHARED_FLAGS
ms.author: xgdev
ms.topic: reference
edited: 00/00/0000
ms.date: '08/01/2022'
permissioned-type: secret
---

# D3D12XBOX_RESOURCE_BARRIER_SHARED_FLAGS (Xbox Series consoles)  

Flags used to control how [ResourceBarrierX](../interfaces/ID3D12GraphicsCommandList6/methods/id3d12graphicscommandlist6_resourcebarrierx.md) processing is performed.  

## Syntax  
  
```cpp
typedef enum D3D12XBOX_RESOURCE_BARRIER_SHARED_FLAGS    
{  
    D3D12XBOX_RESOURCE_BARRIER_SHARED_FLAG_NONE = 0x0,  
    D3D12XBOX_RESOURCE_BARRIER_SHARED_FLAG_PREVENT_PIPELINE_SYNC = 0x00010000,  
} D3D12XBOX_RESOURCE_BARRIER_SHARED_FLAGS  
```  
  
## Constants  
  
| Constant | Description |
| --- | --- |
| D3D12XBOX_RESOURCE_BARRIER_SHARED_FLAG_NONE | No flags. |  
| D3D12XBOX_RESOURCE_BARRIER_SHARED_FLAG_PREVENT_PIPELINE_SYNC | Prevent cache invalidation and writeback operations from being performed in response to the set of barrier directives. |  
  
## Remarks  
  
The *D3D12XBOX_RESOURCE_BARRIER_SHARED_FLAG_PREVENT_PIPELINE_SYNC* is typically used as a method of querying the synchronization summary actions for the set of barriers without actually executing them.  Note that the flag will not suppress color and depth decompression processing, and resources referenced by barrier transitions will be placed into their *After* states regardless.  
  
## Requirements  
  
**Header:** d3d12_xs.h  
**Supported Platforms**: Xbox Series X&#124;S  
  
## See also  
[d3d12_xs](../gc\reference\graphics\d3d12_xs/d3d12_xs_members.md)  

  
  

