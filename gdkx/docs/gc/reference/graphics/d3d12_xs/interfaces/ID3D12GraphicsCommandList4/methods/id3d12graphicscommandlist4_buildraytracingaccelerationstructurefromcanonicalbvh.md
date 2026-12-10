---
author: sdgmiller
title: "BuildRaytracingAccelerationStructureFromCanonicalBVH (Xbox Series consoles)"
description: "Allows the user to pre-build the BVH and allows the driver to lay it out in memory along with the auxiliary data."
kindex: ID3D12GraphicsCommandList4::BuildRaytracingAccelerationStructureFromCanonicalBVH
ms.author: xgdev
ms.topic: reference
edited: 00/00/0000
ms.date: '08/01/2022'
permissioned-type: secret
---

# ID3D12GraphicsCommandList4::BuildRaytracingAccelerationStructureFromCanonicalBVH (Xbox Series consoles)  

This is an API that allows the user to pre-build the BVH and allows the driver to lay it out in memory along with the auxiliary data. This API is used internally by the CPU BVH builder. The same API can be used by developers as well, if a custom hierarchy built is wanted. 

## Syntax  
  
```cpp
void BuildRaytracingAccelerationStructureFromCanonicalBVH(  
         const D3D12_BUILD_RAYTRACING_ACCELERATION_STRUCTURE_DESC* pDesc,  
         const D3D12XBOX_RAYTRACING_CANONICAL_ACCELERATION_STRUCTURE_NODE* pRootNode,  
         const D3D12XBOX_RAYTRACING_CANONICAL_ACCELERATION_STRUCTURE_NODE* pHierarchyNodes,  
         UINT NumHierarchyNodes,  
         const D3D12XBOX_RAYTRACING_CANONICAL_ACCELERATION_STRUCTURE_NODE* pLeafNodes,  
         UINT NumLeafNodes,  
         UINT NumPostbuildInfoDescs,  
         const D3D12_RAYTRACING_ACCELERATION_STRUCTURE_POSTBUILD_INFO_DESC* pPostbuildInfoDescs  
)  
```  
  
### Parameters  
  
*pDesc* &nbsp;&nbsp;\_In\_  
Type: D3D12_BUILD_RAYTRACING_ACCELERATION_STRUCTURE_DESC*  
  
Standard D3D12 structure describing the BVH to be built.
  
*pRootNode* &nbsp;&nbsp;\_In\_  
Type: [D3D12XBOX_RAYTRACING_CANONICAL_ACCELERATION_STRUCTURE_NODE*](../../../structs/d3d12xbox_raytracing_canonical_acceleration_structure_node.md)  
  
Root node of the BVH
  
*pHierarchyNodes* &nbsp;&nbsp;\_In\_opt\_  
Type: [D3D12XBOX_RAYTRACING_CANONICAL_ACCELERATION_STRUCTURE_NODE*](../../../structs/d3d12xbox_raytracing_canonical_acceleration_structure_node.md)  
  
Interior nodes of the BHV
  
*NumHierarchyNodes* &nbsp;&nbsp;\_In\_  
Type: UINT  
  
The number of interior nodes of the BVH
  
*pLeafNodes* &nbsp;&nbsp;\_In\_opt\_  
Type: [D3D12XBOX_RAYTRACING_CANONICAL_ACCELERATION_STRUCTURE_NODE*](../../../structs/d3d12xbox_raytracing_canonical_acceleration_structure_node.md)  
  
Leaf BVH nodes
  
*NumLeafNodes* &nbsp;&nbsp;\_In\_  
Type: UINT  
  
The number of leaf BV Hnodes
  
*NumPostbuildInfoDescs* &nbsp;&nbsp;\_In\_  
Type: UINT  
  
Number of post build information descs to fill, like in the standard API  
  
*pPostbuildInfoDescs* &nbsp;&nbsp;\_In\_reads\_opt\_(NumPostbuildInfoDescs)  
Type: D3D12_RAYTRACING_ACCELERATION_STRUCTURE_POSTBUILD_INFO_DESC*  
  
List of post build information descs
  
  
### Return value  
Type: void
    
  
## Remarks  
Lays of the BVH in memory following the input hierarchy. The internal XDXR structures are handled accordingly.
  
  
## Requirements  
  
**Header:** d3d12_xs.h  
  
**Library:** d3d12_xs.lib  
**Supported Platforms**: Xbox Series consoles  
  
## See also  
[ID3D12GraphicsCommandList4](../gc\reference\graphics\d3d12_x\interfaces\id3d12graphicscommandlist/id3d12graphicscommandlist.md)

  
  


