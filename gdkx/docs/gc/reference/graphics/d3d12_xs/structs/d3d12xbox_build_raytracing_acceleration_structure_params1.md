---
author: sdgmiller
title: "D3D12XBOX_BUILD_RAYTRACING_ACCELERATION_STRUCTURE_PARAMS1 (Xbox Series consoles)"
description: "The extended set of parameters for batched builds."
kindex: D3D12XBOX_BUILD_RAYTRACING_ACCELERATION_STRUCTURE_PARAMS1
ms.author: xgdev
ms.topic: reference
edited: 00/00/0000
ms.date: '08/01/2022'
permissioned-type: secret
---

# D3D12XBOX_BUILD_RAYTRACING_ACCELERATION_STRUCTURE_PARAMS1 (Xbox Series consoles)  

The extended set of parameters for batched builds introduced in the August 2020 GDK.

## Syntax  
  
```cpp
typedef struct D3D12XBOX_BUILD_RAYTRACING_ACCELERATION_STRUCTURE_PARAMS1 {  
    D3D12XBOX_BUILD_RAYTRACING_ACCELERATION_STRUCTURE_SUBOBJECT_TYPE Type;  
    float QuadJoinThreshold;  
    float FP16BoxInflationThreshold;  
    BYTE TreeletFirstLevel;  
    BYTE TreeletNumLevels;  
    BYTE TreeletStepSizeBetweenRounds;  
    BYTE TreeletRoundsLimiter;  
} D3D12XBOX_BUILD_RAYTRACING_ACCELERATION_STRUCTURE_PARAMS1  
```
  
### Members  
  
*Type*  
Type: [D3D12XBOX_BUILD_RAYTRACING_ACCELERATION_STRUCTURE_SUBOBJECT_TYPE](../enums/d3d12xbox_build_raytracing_acceleration_structure_subobject_type.md)  
  
Has to be D3D12XBOX_BUILD_RAYTRACING_ACCELERATION_STRUCTURE_SUBOBJECT_TYPE_PARAMS1
  
*QuadJoinThreshold*  
Type: float  
  
Offline builder only: Acceptable box growth size in %% to accept two adjacent triangles as a quad. Large values will merge any triangles into a quad possibly causing perf regressions. Reasonable values are [1..2]. Will always generate smaller trees when in use. The online builder always attempts to make quads.
  
*FP16BoxInflationThreshold*  
Type: float  
  
Online and offline builders. Both builders can balance size and speed of the tree by selecting the F32 and F16 boxes where possible. Acceptable compress->decompress error for F16 box use. Larger errors mean perf regression because more rays are caught in the box pointlessly but the trees will be smaller. Note that neither builder will accept an F16 box if it's out of range after conversion so it might be a good idea to centralize the meshes around the center of mass.
  
*TreeletFirstLevel*  
Type: BYTE  
  
Online only. First level of the tree where Treelet begins its ascending iterations.
  
*TreeletNumLevels*  
Type: BYTE  
  
Online only. Number of levels for Treelet to walk.
  
*TreeletStepSizeBetweenRounds*  
Type: BYTE  
  
Online only. Step multiplier for skipping tree levels during the ascend
  
*TreeletRoundsLimiter*  
Type: BYTE  
  
Online only. Overall rounds limiter, zero turns treelets off.
  
## Remarks  

Use [D3D12XboxMakeDefault_D3D12XBOX_BUILD_RAYTRACING_ACCELERATION_STRUCTURE_PARAMS1](../functions/d3d12xboxmakedefault_d3d12xbox_build_raytracing_acceleration_structure_params1.md) to set this struct to default values prior to overriding chosen members. Do not zero-initialize this struct.

When using extended parameters, [ID3D12Device8::GetRaytracingAccelerationStructurePrebuildInfoX](../interfaces/ID3D12Device8/methods/id3d12device8_getraytracingaccelerationstructureprebuildinfox.md) must be used instead of `GetRaytracingAccelerationStructurePrebuildInfo`. BVH memory or scratch sizes may differ and can result in heap corruption and GPU hangs if not correctly allocated.
  
See the examples of usage in [BuildRaytracingAccelerationStructureBatched2X](../interfaces/ID3D12GraphicsCommandList6/methods/id3d12graphicscommandlist6_buildraytracingaccelerationstructurebatched2x.md).
  
## Requirements  
  
**Header:** d3d12_xs.h  
**Supported Platforms**: Xbox Series consoles  
  
## See also  
[D3D12XboxMakeDefault_D3D12XBOX_BUILD_RAYTRACING_ACCELERATION_STRUCTURE_PARAMS1](../functions/d3d12xboxmakedefault_d3d12xbox_build_raytracing_acceleration_structure_params1.md)  
[BuildRaytracingAccelerationStructureBatched2X](../interfaces/ID3D12GraphicsCommandList6/methods/id3d12graphicscommandlist6_buildraytracingaccelerationstructurebatched2x.md)  
[d3d12_xs](../gc\reference\graphics\d3d12_xs/d3d12_xs_members.md)  

  
  

