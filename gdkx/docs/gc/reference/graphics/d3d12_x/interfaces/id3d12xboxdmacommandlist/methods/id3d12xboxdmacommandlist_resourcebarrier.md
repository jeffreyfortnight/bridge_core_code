---
author: sdgmiller
title: "ResourceBarrier (Xbox One family)"
description: "Notifies the driver that it needs to synchronize multiple accesses to resources, for example, by synchronizing reading and writing to the same texture."
kindex:
- ID3D12XboxDmaCommandList::ResourceBarrier
- ResourceBarrier
ms.author: mattbron
ms.topic: reference
edited: 07/11/2019
quality: good
ms.date: '08/01/2022'
permissioned-type: secret
---

# ID3D12XboxDmaCommandList::ResourceBarrier (Xbox One family)  

Notifies the driver that it needs to synchronize multiple accesses to resources.

## Syntax  
  
```cpp
void ResourceBarrier(  
         UINT NumBarriers,  
         const D3D12_RESOURCE_BARRIER* pBarriers  
)  
```  
  
### Parameters  
  
*NumBarriers* &nbsp;&nbsp;\_In\_  
Type: UINT  
  
The number of submitted barrier descriptions.  

*pBarriers* &nbsp;&nbsp;\_In\_reads\_(NumBarriers)  
Type: [D3D12_RESOURCE_BARRIER*](https://msdn.microsoft.com/library/dn986740(v=vs.85).aspx)  
  
 A pointer an array of **D3D12_RESOURCE_BARRIER** structures that contain resource barrier descriptions.
  
### Return value

Type: void
  
## Remarks  

An example of how you might use this method is to synchronize reading and writing to the same texture. For more information on usage, see the [ID3D12GraphicsCommandList::ResourceBarrier](https://learn.microsoft.com/windows/win32/api/d3d12/nf-d3d12-id3d12graphicscommandlist-resourcebarrier) in the standard Direct3D 12 documentation.
  
For information the differences between Windows PC and Microsoft Game Development Kit (GDK), see the "Resource Barriers" section in [Differences between Direct3D 12 on a Windows PC and Microsoft Game Development Kit (GDK)](https://learn.microsoft.com/gaming/gdk/_content/gc/graphics/d3d12x/d3d12x-differences-from-pc).

## Requirements  
  
**Header:** d3d12_x.h
  
**Library:** d3d12_x.lib
  
**Supported platforms:** Xbox One family  
  
## See also

[ID3D12GraphicsCommandList](../../id3d12graphicscommandlist/id3d12graphicscommandlist.md)
