---
author: sdgmiller
title: "D3D12_PRIMITIVE_TOPOLOGY_TYPE (Xbox One family)"
description: "Specifies how the pipeline interprets geometry or hull shader input primitives."
kindex: D3D12_PRIMITIVE_TOPOLOGY_TYPE
ms.author: mattbron
ms.topic: reference
edited: 00/00/0000
quality: good
ms.date: '08/01/2022'
permissioned-type: secret
---

# D3D12_PRIMITIVE_TOPOLOGY_TYPE (Xbox One family)  

Specifies how the pipeline interprets geometry or hull shader input primitives.  

## Syntax  
  
```cpp
typedef enum D3D12_PRIMITIVE_TOPOLOGY_TYPE
{  
    D3D12_PRIMITIVE_TOPOLOGY_TYPE_UNDEFINED = 0,  
    D3D12_PRIMITIVE_TOPOLOGY_TYPE_POINT = 1,  
    D3D12_PRIMITIVE_TOPOLOGY_TYPE_LINE = 2,  
    D3D12_PRIMITIVE_TOPOLOGY_TYPE_TRIANGLE = 3,  
    D3D12_PRIMITIVE_TOPOLOGY_TYPE_PATCH = 4,  
    D3D12XBOX_PRIMITIVE_TOPOLOGY_TYPE_RECT = 19,  
    D3D12XBOX_PRIMITIVE_TOPOLOGY_TYPE_QUAD = 32,  
} D3D12_PRIMITIVE_TOPOLOGY_TYPE  
```  
  
## Constants  
  
| Constant | Description |
| --- | --- |
| D3D12_PRIMITIVE_TOPOLOGY_TYPE_UNDEFINED | The shader has not been initialized with an input primitive type. |  
| D3D12_PRIMITIVE_TOPOLOGY_TYPE_POINT | Interpret the input primitive as a point. |  
| D3D12_PRIMITIVE_TOPOLOGY_TYPE_LINE | Interpret the input primitive as a line. |  
| D3D12_PRIMITIVE_TOPOLOGY_TYPE_TRIANGLE | Interpret the input primitive as a triangle. |  
| D3D12_PRIMITIVE_TOPOLOGY_TYPE_PATCH | Interpret the input primitive as a control point patch. |  
| D3D12XBOX_PRIMITIVE_TOPOLOGY_TYPE_RECT | Interpret the input primitive as a rectangle. An Xbox extension. Serves as the base topology for the **D3D_PRIMITIVE_TOPOLOGY_RECTLIST** enumeration constant. |  
| D3D12XBOX_PRIMITIVE_TOPOLOGY_TYPE_QUAD | Interpret the input primitive as a quadrangle. An Xbox extension. Serves as the base topology for the **D3D_PRIMITIVE_TOPOLOGY_QUADLIST** enumeration constant. |  
  
## Remarks  
  
The [D3D12_GRAPHICS_PIPELINE_STATE_DESC](../structs/d3d12_graphics_pipeline_state_desc.md) structure uses this enumeration.

The Microsoft Game Development Kit (GDK) for Xbox One defines the extension members in this enumeration, starting with **D3D12XBOX_PRIMITIVE_TOPOLOGY_TYPE_RECT**. For the non-Xbox&ndash;specific version of this enumeration, see [D3D12_PRIMITIVE_TOPOLOGY_TYPE](https://learn.microsoft.com/windows/desktop/api/d3d12/ne-d3d12-d3d12_primitive_topology_type).

  
## Requirements  
  
**Header:** d3d12_x.h
  
**Supported platforms:** Xbox One family  
  
## See also

[d3d12_x](../gc\reference\graphics\d3d12_x/d3d12_x_members.md)
  

