---
author: sdgmiller
title: "D3D12XBOX_RAYTRACING_CANONICAL_TRIANGLE_NODE_DATA (Xbox Series consoles)"
description: "Canonical triangle node.  "
kindex: D3D12XBOX_RAYTRACING_CANONICAL_TRIANGLE_NODE_DATA
ms.author: xgdev
ms.topic: reference
edited: 00/00/0000
ms.date: '08/01/2022'
permissioned-type: secret
---

# D3D12XBOX_RAYTRACING_CANONICAL_TRIANGLE_NODE_DATA (Xbox Series consoles)  

Canonical triangle node.

## Syntax  
  
```cpp
typedef struct D3D12XBOX_RAYTRACING_CANONICAL_TRIANGLE_NODE_DATA {  
    float VertexPositions[5][3];
    UINT PrimitiveIndices[4];
    unsigned char RemapIndices[4][2];
    UINT GeometryIndex;
} D3D12XBOX_RAYTRACING_CANONICAL_TRIANGLE_NODE_DATA  
```
  
### Members  
  
*VertexPositions*  
Type: float[5][3]  
  
Triangle vertices
  
*PrimitiveIndices*  
Type: UINT[4]  
  
Indices to the primitives
  
*RemapIndices*  
Type: unsigned char [4][2]  
  
4 bit fields specifying triangles' rotation
  
*GeometryIndex*  
Type: UINT  
  
Index of the geometry, up to 2^24.
  
## Remarks  
  
  
## Requirements  
  
**Header:** d3d12_xs.h  
**Supported Platforms**: Xbox Series consoles  
  
## See also  
[d3d12_xs](../gc\reference\graphics\d3d12_xs/d3d12_xs_members.md)  

  
  

