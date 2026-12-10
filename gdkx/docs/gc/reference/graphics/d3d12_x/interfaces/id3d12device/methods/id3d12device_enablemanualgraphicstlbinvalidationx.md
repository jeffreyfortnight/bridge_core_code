---
author: sdgmiller
title: "EnableManualGraphicsTLBInvalidationX (Xbox One family)"
description: "Enables manual invalidation of the graphics translation lookaside buffer. This is a D3D12.x extension method."
kindex: ID3D12Device::EnableManualGraphicsTLBInvalidationX
ms.author: mattbron
ms.topic: reference
edited: '08/05/2019'
ms.date: '08/01/2022'
permissioned-type: secret
---

# ID3D12Device::EnableManualGraphicsTLBInvalidationX (Xbox One family)  

Enables manual invalidation of the graphics translation lookaside buffer. This is a D3D12.x extension method.

## Syntax  
  
```cpp
void EnableManualGraphicsTLBInvalidationX(  
         BOOL Enabled  
)  
```  
  
### Parameters  
  
*Enabled* &nbsp;&nbsp;\_In\_  
Type: BOOL  
  
Set to true to enable manual invalidation of the graphics translation lookaside buffer.  
  
### Return value

Type: void
  
## Requirements  
  
**Header:** d3d12_x.h
  
**Library:** d3d12_x.lib
  
**Supported platforms:** Xbox One family  
  
## See also

[ID3D12Device](../gc\reference\graphics\d3d12\interfaces\id3d12device10/id3d12device10_public.md)  
[InvalidateGraphicsTLBX](../../id3d12commandqueue/methods/id3d12commandqueue_invalidategraphicstlbx.md) 


