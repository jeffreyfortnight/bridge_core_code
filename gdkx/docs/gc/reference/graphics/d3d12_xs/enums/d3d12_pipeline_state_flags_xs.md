---
author: sdgmiller
title: "D3D12_PIPELINE_STATE_FLAGS (Xbox Series consoles)"
description: "Specifies flags that control the placement of data produced by the geometry shader and tessellation."
kindex: D3D12_PIPELINE_STATE_FLAGS
ms.author: mattbron
ms.topic: reference
edited: 00/00/0000
quality: good
ms.date: '08/01/2022'
permissioned-type: secret
---

# D3D12_PIPELINE_STATE_FLAGS (Xbox Series consoles)  

Specifies flags that control the placement of data produced by the geometry shader and tessellation.  

## Syntax  
  
```cpp
typedef enum D3D12_PIPELINE_STATE_FLAGS {
    D3D12_PIPELINE_STATE_FLAG_NONE                        = 0,
    D3D12_PIPELINE_STATE_FLAG_TOOL_DEBUG                  = 0x80000000,
    D3D12XBOX_PIPELINE_STATE_FLAG_DISABLE_RB_PLUS         = 0x00008000,
    D3D12XBOX_PIPELINE_STATE_FLAG_VS_NGG                  = 0x00100000,
    D3D12XBOX_PIPELINE_STATE_FLAG_DISABLE_AUTO_DPBB       = 0x00200000

} D3D12_PIPELINE_STATE_FLAGS;

```  
  
## Constants  
  
| Constant | Description |
| --- | --- |
| D3D12_PIPELINE_STATE_FLAG_NONE | The default. Geometry shader data is stored offchip. Tessellation data is stored onchip. |  
| D3D12_PIPELINE_STATE_FLAG_TOOL_DEBUG | Not used on Xbox One. |  
| D3D12XBOX_PIPELINE_STATE_FLAG_DISABLE_RB_PLUS | Disable the RB+ feature. Should only be used in debugging as doing so will halve the fill rate for certain pipelines. |  
| D3D12XBOX_PIPELINE_STATE_FLAG_VS_NGG | Force the compiler to generate a Vertex Shader using the 'Next Generation Graphics' pipeline. Only valid when DXIL is present with the PSO. Note: This will invoke the shader compiler. |  
| D3D12XBOX_PIPELINE_STATE_FLAG_DISABLE_AUTO_DPBB | TBD |
  
## Remarks  
  
This enumeration is used in the Flags member of the [D3D12_GRAPHICS_PIPELINE_STATE_DESC](https://learn.microsoft.com/windows/desktop/api/d3d12/ns-d3d12-d3d12_graphics_pipeline_state_desc) structure.  

The Microsoft Game Development Kit (GDK) for Xbox defines the extension members in this enumeration, starting with **D3D12XBOX_PIPELINE_STATE_FLAG_DISABLE_RB_PLUS**. For the non-Xbox&ndash;specific version of this enumeration, see [D3D12_PIPELINE_STATE_FLAGS](https://learn.microsoft.com/windows/desktop/api/d3d12/ne-d3d12-d3d12_pipeline_state_flags).

  
## Requirements  
  
**Header:** d3d12_xs.h  
**Supported Platforms**: Xbox Series consoles  
  
## See also

[d3d12_x](../../d3d12_x/d3d12_x_members.md)
  
