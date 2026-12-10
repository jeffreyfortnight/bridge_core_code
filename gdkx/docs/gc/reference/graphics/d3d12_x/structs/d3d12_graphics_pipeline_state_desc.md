---
author: sdgmiller
title: "D3D12_GRAPHICS_PIPELINE_STATE_DESC (Xbox One family)"
description: "Describes a graphics-pipeline state object."
kindex: D3D12_GRAPHICS_PIPELINE_STATE_DESC
ms.author: mattbron
ms.topic: reference
edited: 07/11/2019
ms.date: '08/01/2022'
permissioned-type: secret
---

# D3D12_GRAPHICS_PIPELINE_STATE_DESC (Xbox One family)  

Describes a graphics-pipeline state object.  

## Syntax  
  
```cpp
typedef struct D3D12_GRAPHICS_PIPELINE_STATE_DESC {  
    ...
    D3D12_PIPELINE_STATE_FLAGS Flags;  
    ...
} D3D12_GRAPHICS_PIPELINE_STATE_DESC  
```
  
### Members  
  
*Flags*  
Type: [D3D12_PIPELINE_STATE_FLAGS](../enums/d3d12_pipeline_state_flags.md)  
  
Flags for controlling the placement of data produced by the geometry shader and tessellation, including whether geometry shader data is stored offchip or onchip, and whether tessellation data is stored offchip or onchip.

Flags also exist for D3D12/PC, but the non-default flag definitions are Xbox-specific extensions.  
  
## Remarks  
  
For documentation of all members of this structure, see [D3D12_GRAPHICS_PIPELINE_STATE_DESC](https://learn.microsoft.com/windows/desktop/api/d3d12/ns-d3d12-d3d12_graphics_pipeline_state_desc) structure for D3D12/PC.  
  
## Requirements  
  
**Header:** d3d12_x.h
  
**Supported platforms:** Xbox One family  
  
## See also

[d3d12_x](../gc\reference\graphics\d3d12_x/d3d12_x_members.md)
  
  

