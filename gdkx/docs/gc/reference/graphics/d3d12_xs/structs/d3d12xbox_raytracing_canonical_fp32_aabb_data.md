---
author: sdgmiller
title: "D3D12XBOX_RAYTRACING_CANONICAL_FP32_AABB_DATA (Xbox Series consoles)"
description: "Contains a canonical FP32 box's data.  "
kindex: D3D12XBOX_RAYTRACING_CANONICAL_FP32_AABB_DATA
ms.author: xgdev
ms.topic: reference
edited: 00/00/0000
ms.date: '08/01/2022'
permissioned-type: secret
---

# D3D12XBOX_RAYTRACING_CANONICAL_FP32_AABB_DATA (Xbox Series consoles)  

Contains a canonical FP32 box's data.


## Syntax  
  
```cpp
typedef struct D3D12XBOX_RAYTRACING_CANONICAL_FP32_AABB_DATA {  
    D3D12XBOX_RAYTRACING_CANONICAL_ACCELERATION_STRUCTURE_NODE* ChildNodes[4];  
    unsigned char TriangleIndices[4];  
    D3D12_RAYTRACING_AABB AABBs[4];  
    UINT UnreservedSpace[4];
} D3D12XBOX_RAYTRACING_CANONICAL_FP32_AABB_DATA  
```
  
### Members  
  
*ChildNodes*  
Type: D3D12XBOX_RAYTRACING_CANONICAL_ACCELERATION_STRUCTURE_NODE*[4]  
  
Pointers to up to 4 children nodes.
  
  
*TriangleIndices*  
Type: unsigned char[4]  
  
In case the children of this node are triangle nodes, the indices of the children triangles in the canonical array.
  
*AABBs*  
Type: D3D12_RAYTRACING_AABB[4]  
  
Boxes of the children nodes.
*UnreservedSpace*  
Type: UINT[4]  
  
Buffer to account for free space in FP32 nodes in hardware.
  
## Remarks  
  
  
  
## Requirements  
  
**Header:** d3d12_xs.h  
**Supported Platforms**: Xbox Series consoles  
  
## See also  
[d3d12_xs](../gc\reference\graphics\d3d12_xs/d3d12_xs_members.md)  

  
  

