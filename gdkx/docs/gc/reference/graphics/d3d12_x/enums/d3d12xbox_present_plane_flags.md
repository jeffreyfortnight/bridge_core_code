---
author: sdgmiller
title: "D3D12XBOX_PRESENT_PLANE_FLAGS (Xbox One family)"
description: "Provides composition options for the presentation plane."
kindex: D3D12XBOX_PRESENT_PLANE_FLAGS
ms.author: mattbron
ms.topic: reference
edited: 07/31/2019
ms.date: '08/01/2022'
permissioned-type: secret
---

# D3D12XBOX_PRESENT_PLANE_FLAGS (Xbox One family)  

Provides composition options for the presentation plane.  

## Syntax  
  
```cpp
typedef enum D3D12XBOX_PRESENT_PLANE_FLAGS
{
    D3D12XBOX_PRESENT_PLANE_FLAG_NONE = 0x0,
} D3D12XBOX_PRESENT_PLANE_FLAGS;
```
  
## Constants  
  
| Constant | Description |
| --- | --- |
| D3D12XBOX_PRESENT_PLANE_FLAG_NONE | No options are specified. |  

## Remarks

This enumeration is defined for the purposes of future expansion.

## Requirements  
  
**Header:** d3d12_x.h  
  
**Supported platforms:** Xbox One family  
  
## See also

[d3d12_x](../gc\reference\graphics\d3d12_x/d3d12_x_members.md)  
[PresentX](../interfaces/id3d12commandqueue/methods/id3d12commandqueue_presentx.md)  
[D3D12XBOX_PRESENT_PLANE_PARAMETERS](../structs/d3d12xbox_present_plane_parameters.md)
  

