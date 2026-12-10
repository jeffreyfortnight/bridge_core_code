---
author: sdgmiller
title: "D3D12_PIPELINE_STATE_FLAGS (Xbox One family)"
description: "Specifies flags that control the placement of data produced by the geometry shader and tessellation, including whether geometry shader data is stored offchip or onchip, and whether tessellation data is stored offchip or onchip."
kindex: D3D12_PIPELINE_STATE_FLAGS
ms.author: mattbron
ms.topic: reference
edited: 07/25/2019
quality: good
ms.date: '08/01/2022'
permissioned-type: secret
---

# D3D12_PIPELINE_STATE_FLAGS (Xbox One family)  

Specifies flags that control the placement of data produced by the geometry shader and tessellation, including whether geometry shader data is stored offchip or onchip, and whether tessellation data is stored offchip or onchip.  

## Syntax  
  
```cpp
typedef enum D3D12_PIPELINE_STATE_FLAGS
{  
    D3D12_PIPELINE_STATE_FLAG_NONE = 0,  
    D3D12_PIPELINE_STATE_FLAG_TOOL_DEBUG = 0x80000000,  
    D3D12XBOX_PIPELINE_STATE_FLAG_GS_OFFCHIP_TS_ONCHIP = 0x00000000,  
    D3D12XBOX_PIPELINE_STATE_FLAG_GS_ONCHIP_TS_OFFCHIP = 0x00001000,  
    D3D12XBOX_PIPELINE_STATE_FLAG_GS_OFFCHIP_TS_OFFCHIP = 0x00002000,  
    D3D12XBOX_PIPELINE_STATE_FLAG_FORCE_UNIFORM_SV_INSTANCE_ID_IN_VS_AND_PS = 0x00004000,  
    D3D12XBOX_PIPELINE_STATE_FLAG_DISABLE_DRAW_BALANCING = 0x00008000  
    D3D12XBOX_PIPELINE_STATE_FLAG_BASIC_DRAW_BALANCING    = 0x00010000
} D3D12_PIPELINE_STATE_FLAGS  
```  
  
## Constants  
  
| Constant | Description |
| --- | --- |
| D3D12_PIPELINE_STATE_FLAG_NONE | The default. Geometry shader data is stored offchip. Tessellation data is stored onchip. |  
| D3D12_PIPELINE_STATE_FLAG_TOOL_DEBUG | Not used on Xbox One. |  
| D3D12XBOX_PIPELINE_STATE_FLAG_GS_OFFCHIP_TS_ONCHIP | Geometry shader data is stored offchip. Tessellation data is stored onchip. |  
| D3D12XBOX_PIPELINE_STATE_FLAG_GS_ONCHIP_TS_OFFCHIP | Geometry shader data is stored onchip. Tessellation data is stored offchip. |  
| D3D12XBOX_PIPELINE_STATE_FLAG_GS_OFFCHIP_TS_OFFCHIP | Geometry shader data is stored offchip. Tessellation data is stored offchip. |  
| D3D12XBOX_PIPELINE_STATE_FLAG_FORCE_UNIFORM_SV_INSTANCE_ID_IN_VS_AND_PS | Waves are split at instance boundaries, causing SV_InstanceID to be uniform; SV_InstanceID is still read from a vector register. |  
| D3D12XBOX_PIPELINE_STATE_FLAG_DISABLE_DRAW_BALANCING | Draw balancing is disabled for this PSO. |  
| D3D12XBOX_PIPELINE_STATE_FLAG_BASIC_DRAW_BALANCING | Enable basic but not advanced draw balancing for this PSO. |  
  
## Remarks  
  
This enumeration is used in the Flags member of the [D3D12_GRAPHICS_PIPELINE_STATE_DESC](https://learn.microsoft.com/windows/desktop/api/d3d12/ns-d3d12-d3d12_graphics_pipeline_state_desc) structure.  

The Microsoft Game Development Kit (GDK) for Xbox One defines the extension members in this enumeration, starting with **D3D12XBOX_PIPELINE_STATE_FLAG_GS_OFFCHIP_TS_ONCHIP**. For the non-Xbox&ndash;specific version of this enumeration, see [D3D12_PIPELINE_STATE_FLAGS](https://learn.microsoft.com/windows/desktop/api/d3d12/ne-d3d12-d3d12_pipeline_state_flags).

  
## Requirements  
  
**Header:** d3d12_x.h
  
**Supported platforms:** Xbox One family  
  
## See also

[d3d12_x](../gc\reference\graphics\d3d12_x/d3d12_x_members.md)
  

