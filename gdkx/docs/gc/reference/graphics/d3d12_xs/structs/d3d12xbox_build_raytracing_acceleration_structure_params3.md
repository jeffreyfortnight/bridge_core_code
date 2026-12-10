---
author: nicom1
title: "D3D12XBOX_BUILD_RAYTRACING_ACCELERATION_STRUCTURE_PARAMS3 (Xbox Series consoles)"
description: "The extended set of parameters for batched builds."
kindex: D3D12XBOX_BUILD_RAYTRACING_ACCELERATION_STRUCTURE_PARAMS3
ms.author: nicomay
ms.topic: reference
edited: 00/00/0000
ms.date: 02/13/2023
permissioned-type: secret
---

# D3D12XBOX_BUILD_RAYTRACING_ACCELERATION_STRUCTURE_PARAMS3 (Xbox Series consoles)  

The extended set of parameters for batched builds.

## Syntax  
  
```cpp
typedef struct D3D12XBOX_BUILD_RAYTRACING_ACCELERATION_STRUCTURE_PARAMS3
{
    D3D12XBOX_BUILD_RAYTRACING_ACCELERATION_STRUCTURE_SUBOBJECT_TYPE Type;
    UINT    NumExtraElementsForInstanceSplitting;
    float   InstanceSplit16Fraction;
    float   IsolateSARatio;
} D3D12XBOX_BUILD_RAYTRACING_ACCELERATION_STRUCTURE_PARAMS3
```
  
### Members  
  
*Type*  
Type: [D3D12XBOX_BUILD_RAYTRACING_ACCELERATION_STRUCTURE_SUBOBJECT_TYPE](../enums/d3d12xbox_build_raytracing_acceleration_structure_subobject_type.md)  
  
This value will be *D3D12XBOX_BUILD_RAYTRACING_ACCELERATION_STRUCTURE_SUBOBJECT_TYPE_PARAMS3*.  
  
*NumExtraElementsForInstanceSplitting*  
Type: UINT  

Driver Defaults:

1) `floor(totalInstanceCount * 0.35f)` (*D3D12_RAYTRACING_ACCELERATION_STRUCTURE_BUILD_FLAG_PREFER_FAST_TRACE*)
    1) `0` (*D3D12_RAYTRACING_ACCELERATION_STRUCTURE_BUILD_FLAG_MINIMIZE_MEMORY*)
    1) `0` (*D3D12_RAYTRACING_ACCELERATION_STRUCTURE_BUILD_FLAG_ALLOW_UPDATE*)
1) `0` (all other TLAS build flags)

Expected Values:

1) `0xFFFFFFFF` (use driver default)
1) `[0, totalInstanceCount * 15]`
  
This value indicates the number of additional instances to allocate in the TLAS memory, which the TLAS builder can utilize for splitting BLAS nodes to improve traversal performance.

Each instance can be split into either 4 or 16 pieces, by expanding the first or second level of the tree. This means there is a max limit of 15 "extra" instances required to split an instance into 16 pieces, beyond the original allocation for a single instance.

This impacts both TLAS memory and scratch size, which are generally small, as well as TLAS build times. If build time is a larger concern than traversal time, consider using *D3D12_RAYTRACING_ACCELERATION_STRUCTURE_BUILD_FLAG_PREFER_FAST_BUILD*, or manually disable instance splitting using `NumExtraElementsForInstanceSplitting = 0`.
  
*InstanceSplit16Fraction*  
Type: float  

Driver Defaults:

1) `0.2f` (all TLAS build flags)

Expected Values:

1) `-1.0f` (use driver default)
1) `[0.0f, 1.0f]`
  
This value modifies the behaviour of `NumExtraElementsForInstanceSplitting`. Set this to a value between `0.0f` and `1.0f`, to control the percentage of `NumExtraElementsForInstanceSplitting` which is used for splitting BLASes into 16 pieces vs. 4 pieces. 

E.G. setting `InstanceSplit16Fraction = 1.0f` will dedicate the entire budget to splitting large/sparse objects into 16 pieces, but will impact fewer total BLASes. Setting to a higher value may be useful in cases such as a scene containing several large terrain pieces and many smaller objects. Setting to a smaller value may be useful in a scene with many similarly sized objects mutually overlapping each other.
  
*IsolateSARatio*  
Type: float  

Driver Defaults:

1) `0.75f` (all TLAS build flags)

Expected Values:

1) `0.0f` (use driver default)
1) `(-1.0f, 0.0f)` (sort objects first)
1) `(0.0f, 1.0f)` (sort objects last)

This value allows "isolating" objects in the TLAS whose surface area is larger than a specified ratio of the total scene surface area. These objects are pulled to a separate branch so as to keep tighter bounds for the other branches.

The sign of this value determines if the objects are ordered before or after other branches in memory, impacting traversal order for overlapping branches.

It is not recommended to combine this option with Treelet Reordering (included by default in FAST_TRACE mode), as Treelet Reordering will run after branch isolation and alter the hierarchy.

## Remarks  

Use [D3D12XboxMakeDefault_D3D12XBOX_BUILD_RAYTRACING_ACCELERATION_STRUCTURE_PARAMS3](../functions/d3d12xboxmakedefault_d3d12xbox_build_raytracing_acceleration_structure_params3.md) to set this struct to default values prior to overriding chosen members. Do not zero-initialize this struct.

When using extended parameters, [ID3D12Device8::GetRaytracingAccelerationStructurePrebuildInfoX](../interfaces/ID3D12Device8/methods/id3d12device8_getraytracingaccelerationstructureprebuildinfox.md) must be used instead of `GetRaytracingAccelerationStructurePrebuildInfo`. BVH memory or scratch sizes may differ and can result in heap corruption and GPU hangs if not correctly allocated.
  
See the examples of usage in [BuildRaytracingAccelerationStructureBatched2X](../interfaces/ID3D12GraphicsCommandList6/methods/id3d12graphicscommandlist6_buildraytracingaccelerationstructurebatched2x.md).
  
## Requirements  
  
**Header:** d3d12_xs.h  
**Supported Platforms**: Xbox Series consoles  
  
## See also  

[D3D12XboxMakeDefault_D3D12XBOX_BUILD_RAYTRACING_ACCELERATION_STRUCTURE_PARAMS3](../functions/d3d12xboxmakedefault_d3d12xbox_build_raytracing_acceleration_structure_params3.md)  
[BuildRaytracingAccelerationStructureBatched2X](../interfaces/ID3D12GraphicsCommandList6/methods/id3d12graphicscommandlist6_buildraytracingaccelerationstructurebatched2x.md)  
[d3d12_xs](../gc\reference\graphics\d3d12_xs/d3d12_xs_members.md)  


