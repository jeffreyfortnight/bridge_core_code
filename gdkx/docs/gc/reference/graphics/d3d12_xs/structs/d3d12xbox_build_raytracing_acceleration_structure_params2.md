---
author: sdgmiller
title: "D3D12XBOX_BUILD_RAYTRACING_ACCELERATION_STRUCTURE_PARAMS2 (Xbox Series consoles)"
description: "The extended set of parameters for batched builds."
kindex: D3D12XBOX_BUILD_RAYTRACING_ACCELERATION_STRUCTURE_PARAMS2
ms.author: xgdev
ms.topic: reference
edited: 00/00/0000
ms.date: '08/01/2022'
permissioned-type: secret
---

# D3D12XBOX_BUILD_RAYTRACING_ACCELERATION_STRUCTURE_PARAMS2 (Xbox Series consoles)  

The extended set of parameters for batched builds.    

## Syntax  
  
```cpp
typedef struct D3D12XBOX_BUILD_RAYTRACING_ACCELERATION_STRUCTURE_PARAMS2 {  
    D3D12XBOX_BUILD_RAYTRACING_ACCELERATION_STRUCTURE_SUBOBJECT_TYPE Type;  
    float TriangleSplitFactor;  
    UINT NumberOfElementsAllocated;  
    BYTE OfflineBuilderOptionsNumThreads;  
    BYTE KDOPTesselationFactorN;  
    BYTE DisableTLASOptimization1;
    BYTE Reserved0;  
} D3D12XBOX_BUILD_RAYTRACING_ACCELERATION_STRUCTURE_PARAMS2  
```
  
### Members  
  
*Type*  
Type: [D3D12XBOX_BUILD_RAYTRACING_ACCELERATION_STRUCTURE_SUBOBJECT_TYPE](../enums/d3d12xbox_build_raytracing_acceleration_structure_subobject_type.md)  
  
This value will be *D3D12XBOX_BUILD_RAYTRACING_ACCELERATION_STRUCTURE_SUBOBJECT_TYPE_PARAMS2*.  
  
*TriangleSplitFactor*  
Type: float  
  
Maximum overall allowed tree increase due to triangle splitting. At the moment only affects offline builder, no effect on the runtime builder.  
  
*NumberOfElementsAllocated*  
Type: UINT  
  
If set, the pre-build info should correctly represent the number of instances to pull up otherwise instances will get dropped. To be used with TAPU. Ignored for offline builds.  
  
*OfflineBuilderOptionsNumThreads*  
Type: BYTE  
  
Control the number of threads in the offline builder for this instance of the build. Doesn't affect anything for the runtime builders.  
  
*KDOPTesselationFactorN*  
Type: BYTE  

For BLAS builds, this controls the resolution and memory size of the k-DOP. A value of 0 inhibits k-DOP creation. See the [k-DOP documentation](https://learn.microsoft.com/gaming/gdk/_content/gc/graphics/newfeatures/rt/rt-kdop) for more information.

*DisableTLASOptimization1*  
Type: BYTE  

Disables an experimental optimization for the TLAS.  

*Reserved0*  
Type: BYTE  
  
Reserved for future use.  
  
## Remarks  

Use [D3D12XboxMakeDefault_D3D12XBOX_BUILD_RAYTRACING_ACCELERATION_STRUCTURE_PARAMS2](../functions/d3d12xboxmakedefault_d3d12xbox_build_raytracing_acceleration_structure_params2.md) to set this struct to default values prior to overriding chosen members. Do not zero-initialize this struct.

When using extended parameters, [ID3D12Device8::GetRaytracingAccelerationStructurePrebuildInfoX](../interfaces/ID3D12Device8/methods/id3d12device8_getraytracingaccelerationstructureprebuildinfox.md) must be used instead of `GetRaytracingAccelerationStructurePrebuildInfo`. BVH memory or scratch sizes may differ and can result in heap corruption and GPU hangs if not correctly allocated.
  
See the examples of usage in [BuildRaytracingAccelerationStructureBatched2X](../interfaces/ID3D12GraphicsCommandList6/methods/id3d12graphicscommandlist6_buildraytracingaccelerationstructurebatched2x.md).
  
## Requirements  
  
**Header:** d3d12_xs.h  
**Supported Platforms**: Xbox Series consoles  
  
## See also  
[D3D12XboxMakeDefault_D3D12XBOX_BUILD_RAYTRACING_ACCELERATION_STRUCTURE_PARAMS2](../functions/d3d12xboxmakedefault_d3d12xbox_build_raytracing_acceleration_structure_params2.md)  
[BuildRaytracingAccelerationStructureBatched2X](../interfaces/ID3D12GraphicsCommandList6/methods/id3d12graphicscommandlist6_buildraytracingaccelerationstructurebatched2x.md)  
[d3d12_xs](../gc\reference\graphics\d3d12_xs/d3d12_xs_members.md)  

  
  

