---
author: sdgmiller
title: "D3D12XBOX_RAYTRACING_CANONICAL_ACCELERATION_STRUCTURE_NODE (Xbox Series consoles)"
description: "A union containing canonical node data.  "
kindex: D3D12XBOX_RAYTRACING_CANONICAL_ACCELERATION_STRUCTURE_NODE
ms.author: xgdev
ms.topic: reference
edited: 00/00/0000
ms.date: '08/01/2022'
permissioned-type: secret
---

# D3D12XBOX_RAYTRACING_CANONICAL_ACCELERATION_STRUCTURE_NODE (Xbox Series consoles)  

A union containing canonical node data.

## Syntax  
  
```cpp
typedef struct D3D12XBOX_RAYTRACING_CANONICAL_ACCELERATION_STRUCTURE_NODE {  
    D3D12XBOX_RAYTRACING_CANONICAL_ACCELERATION_STRUCTURE_NODE_TYPE Type;  
    union  
    {  
        D3D12XBOX_RAYTRACING_CANONICAL_TRIANGLE_NODE_DATA TriangleNodeData;  
        D3D12XBOX_RAYTRACING_CANONICAL_FP16_AABB_DATA FP16AABBData;  
        D3D12XBOX_RAYTRACING_CANONICAL_FP32_AABB_DATA FP32AABBData;  
    };  
} D3D12XBOX_RAYTRACING_CANONICAL_ACCELERATION_STRUCTURE_NODE  
```
  
### Members  
  
*Type*  
Type: [D3D12XBOX_RAYTRACING_CANONICAL_ACCELERATION_STRUCTURE_NODE_TYPE](../enums/d3d12xbox_raytracing_canonical_acceleration_structure_node_type.md)  
  
Type of the node
  
*TriangleNodeData*  
Type: [D3D12XBOX_RAYTRACING_CANONICAL_TRIANGLE_NODE_DATA](./d3d12xbox_raytracing_canonical_triangle_node_data.md)  
  
Data for triangles
  
*FP16AABBData*  
Type: [D3D12XBOX_RAYTRACING_CANONICAL_FP16_AABB_DATA](./d3d12xbox_raytracing_canonical_fp16_aabb_data.md)  
  
Data for all FP16 box types
  
*FP32AABBData*  
Type: [D3D12XBOX_RAYTRACING_CANONICAL_FP32_AABB_DATA](./d3d12xbox_raytracing_canonical_fp32_aabb_data.md)  
  
Data for all FP32 box types
  
## Remarks  
  
  
## Requirements  
  
**Header:** d3d12_xs.h  
**Supported Platforms**: Xbox Series consoles  
  
## See also  
[d3d12_xs](../gc\reference\graphics\d3d12_xs/d3d12_xs_members.md)  

  
  


