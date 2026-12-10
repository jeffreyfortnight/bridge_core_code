---
author: sdgmiller
title: "D3D12XBOX_PRESENT_DESC (Xbox One family)"
description: "Defines an extended configuration of the presentation to be performed by ID3D12CommandQueue::PresentX."
kindex: D3D12XBOX_PRESENT_DESC
ms.author: mattbron
ms.topic: reference
edited: 07/04/2019
ms.date: '08/01/2022'
permissioned-type: secret
---

# D3D12XBOX_PRESENT_DESC (Xbox One family)  

Defines an extended configuration of a presentation to be performed by [PresentX](../interfaces/id3d12commandqueue/methods/id3d12commandqueue_presentx.md). 

## Syntax  
  
```cpp
typedef struct D3D12XBOX_PRESENT_DESC
{
    D3D12XBOX_PRESENT_DESC_TYPE Type;
    
    union
    {
        D3D12XBOX_PRESENT_DESC_TITLE_PERFORMANCE_OVERLAY TitlePerfOverlay;
    };
} D3D12XBOX_PRESENT_DESC;
```
  
### Members  
  
*Type*  
Type: [D3D12XBOX_PRESENT_DESC_TYPE](../enums/d3d12xbox_present_desc_type.md)  
  
Type of the description contained within the struct.

*TitlePerfOverlay*  
Type: [D3D12XBOX_PRESENT_DESC_TITLE_PERFORMANCE_OVERLAY](./d3d12xbox_present_desc.md)  
  
Title Performance Overlay extended present information for Type D3D12XBOX_PRESENT_DESC_TYPE_TITLE_PERFORMANCE_OVERLAY.
  
## Remarks

The extended presentation configuration is defined in a [D3D12XBOX_PRESENT_PARAMETERS](./d3d12xbox_present_parameters.md) structure.

## Requirements  
  
**Header:** d3d12_x.h and d3d12_xs.h
  
**Supported platforms:** Xbox One family consoles and Xbox Series consoles  
  
## See also

[ID3D12CommandQueue::PresentX](../interfaces/id3d12commandqueue/methods/id3d12commandqueue_presentx.md)
  

