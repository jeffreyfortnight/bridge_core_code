---
author: sdgmiller
title: "D3D12XBOX_PREDICATION_BUFFER_VIEW (Xbox One family)"
description: "Describes a predication-buffer view."
kindex: D3D12XBOX_PREDICATION_BUFFER_VIEW
ms.author: mattbron
ms.topic: reference
edited: 07/04/2019
ms.date: '08/01/2022'
permissioned-type: secret
---

# D3D12XBOX_PREDICATION_BUFFER_VIEW (Xbox One family)  

Describes a predication-buffer view.  

## Syntax  
  
```cpp
typedef struct D3D12XBOX_PREDICATION_BUFFER_VIEW {  
    D3D12_GPU_VIRTUAL_ADDRESS BufferLocation;  
    UINT Offset;  
} D3D12XBOX_PREDICATION_BUFFER_VIEW  
```
  
### Members  
  
*BufferLocation*  
Type: D3D12_GPU_VIRTUAL_ADDRESS  
  
The virtual address of the buffer.  
  
*Offset*  
Type: UINT  
  
An offset to the start of the buffer, which can be zero.
  
  
## Remarks  
  
This structure is used by [SetPredicationBufferX](../interfaces/id3d12graphicscommandlist/methods/id3d12graphicscommandlist_setpredicationbufferx.md).  
  
## Requirements  
  
**Header:** d3d12_x.h
  
**Supported platforms:** Xbox One family  
  
## See also  
[d3d12_x](../gc\reference\graphics\d3d12_x/d3d12_x_members.md)
  
  

