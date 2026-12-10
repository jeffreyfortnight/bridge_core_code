---
author: sdgmiller
title: "InvalidateGraphicsTLBX (Xbox One family)"
description: "Invalidates a graphics translation lookaside buffer."
kindex: ID3D12CommandQueue::InvalidateGraphicsTLBX
ms.author: mattbron
ms.topic: reference
edited: 07/30/2019
ms.date: '08/01/2022'
permissioned-type: secret
---

# ID3D12CommandQueue::InvalidateGraphicsTLBX (Xbox One family)  

Invalidates a graphics translation lookaside buffer.  

## Syntax  
  
```cpp
void InvalidateGraphicsTLBX(  
)  
```  
  
### Parameters  
  
### Return value

Type: void

## Remarks

Invalidates the translation lookaside buffer associated with the current command queue.
  
## Requirements  
  
**Header:** d3d12_x.h
  
**Library:** d3d12_x.lib
  
**Supported platforms:** Xbox One family  
  
## See also

[ID3D12CommandQueue](./id3d12commandqueue_beginevent_public.md)
[EnableManualGraphicsTLBInvalidationX](../../id3d12device/methods/id3d12device_enablemanualgraphicstlbinvalidationx.md)

