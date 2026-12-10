---
author: sdgmiller
title: "ResourceBarrierX (Xbox Series consoles)"
description: "Notifies the driver to synchronize multiple accesses to resources."
kindex:
- ID3D12GraphicsCommandList6::ResourceBarrierX
- ResourceBarrierX
ms.author: xgdev
ms.topic: reference
edited: 00/00/0000
ms.date: '08/01/2022'
permissioned-type: secret
---

# ID3D12GraphicsCommandList6::ResourceBarrierX (Xbox Series consoles)  

Notifies the driver that it needs to synchronize multiple accesses to resources.

## Syntax  
  
```cpp
void ResourceBarrierX(  
         UINT NumBarriers,  
         const D3D12_RESOURCE_BARRIER* pBarriers,  
         D3D12XBOX_RESOURCE_BARRIER_SHARED_FLAGS Flags,  
         D3D12XBOX_RESOURCE_BARRIER_SUMMARY_ACTIONS* pActions  
)  
```  
  
### Parameters  
  
*NumBarriers* &nbsp;&nbsp;\_In\_  
Type: UINT  
  
The number of submitted barrier descriptions.  
  
*pBarriers* &nbsp;&nbsp;\_In\_reads\_(Count)  
Type: D3D12_RESOURCE_BARRIER*  
  
A pointer to an array of *D3D12_RESOURCE_BARRIER* structures that contain resource barrier descriptions.
  
*Flags* &nbsp;&nbsp;\_In\_  
Type: [D3D12XBOX_RESOURCE_BARRIER_SHARED_FLAGS](../../../enums/d3d12xbox_resource_barrier_shared_flags.md)  
  
A bitwise-OR'd combination of *D3D12XBOX_RESOURCE_BARRIER_SHARED_FLAGS* that control how the barrier processing is performed.  
  
*pActions* &nbsp;&nbsp;\_Out\_opt\_  
Type: [D3D12XBOX_RESOURCE_BARRIER_SUMMARY_ACTIONS*](../../../structs/d3d12xbox_resource_barrier_summary_actions.md)  
  
A summary union of the synchronization and decompression actions performed on behalf of the submitted barrier descriptions.
  
  
### Return value  
Type: void
    
## Remarks  
  
An example of how you might use this method is to synchronize reading and writing to the same texture. For more information on usage, see the [ID3D12GraphicsCommandList::ResourceBarrier](https://learn.microsoft.com/windows/win32/api/d3d12/nf-d3d12-id3d12graphicscommandlist-resourcebarrier) in the standard Direct3D 12 documentation.
  
For information the differences between Windows PC and Microsoft Game Development Kit (GDK), see the "Resource Barriers" section in [Differences between Direct3D 12 on a Windows PC and Microsoft Game Development Kit (GDK)](https://learn.microsoft.com/gaming/gdk/_content/gc/graphics/d3d12x/d3d12x-differences-from-pc).
  
## Requirements  
  
**Header:** d3d12_xs.h
  
**Library:** d3d12_xs.lib  
**Supported Platforms**: Xbox Series consoles  
  
## See also  
[ID3D12GraphicsCommandList6](./id3d12graphicscommandlist6_prefetchpipelinestatex.md)

  
  

