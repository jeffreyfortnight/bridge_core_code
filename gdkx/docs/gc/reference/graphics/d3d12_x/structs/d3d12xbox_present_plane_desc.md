---
author: sdgmiller
title: "D3D12XBOX_PRESENT_PLANE_DESC (Xbox One family)"
description: "Defines an extended plane configuration for the presentation to be performed by ID3D12CommandQueue::PresentX."
kindex: D3D12XBOX_PRESENT_PLANE_DESC
ms.author: mattbron
ms.topic: reference
edited: 07/04/2019
ms.date: '08/01/2022'
permissioned-type: secret
---

# D3D12XBOX_PRESENT_PLANE_DESC (Xbox One family)  

Defines an extended plane configuration of a presentation to be performed by [PresentX](../interfaces/id3d12commandqueue/methods/id3d12commandqueue_presentx.md). 

## Syntax  
  
```cpp
typedef struct D3D12XBOX_PRESENT_PLANE_DESC
{
    D3D12XBOX_PRESENT_PLANE_DESC_TYPE Type;

} D3D12XBOX_PRESENT_PLANE_DESC;
```
  
### Members  
  
*Type*  
Type: [D3D12XBOX_PRESENT_PLANE_DESC_TYPE](../enums/d3d12xbox_present_plane_desc_type.md)  
  
Type of the description contained within the struct. This extended plane description is defined for purposes of future expansion.

## Remarks

The extended presentation configuration is defined in a [D3D12XBOX_PRESENT_PARAMETERS](./d3d12xbox_present_parameters.md) structure.

## Requirements  
  
**Header:** d3d12_x.h  
  
**Supported platforms:** Xbox One family  
  
## See also

[PresentX](../interfaces/id3d12commandqueue/methods/id3d12commandqueue_presentx.md)  
  

