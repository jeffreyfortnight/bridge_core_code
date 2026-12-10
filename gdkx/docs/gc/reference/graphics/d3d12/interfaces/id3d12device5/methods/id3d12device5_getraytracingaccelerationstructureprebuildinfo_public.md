---
author: sdgmiller
title: "GetRaytracingAccelerationStructurePrebuildInfo (Xbox Series consoles)"
description: "Query the driver for resource requirements to build an acceleration structure."
kindex: ID3D12Device5::GetRaytracingAccelerationStructurePrebuildInfo
ms.author: xgdev
ms.topic: reference
edited: 00/00/0000
ms.ghast.git.hash: b35e195314350c27fcd0c24b3a71f2d9b9e458d3
ms.ghast.git.reporelativepath: sdk-api-src/content/d3d12/nf-d3d12-id3d12device5-getraytracingaccelerationstructureprebuildinfo.md
ms.ghast.git.repourl: https://github.com/MicrosoftDocs/sdk-api.git
ms.ghast.translator.version: 1
permissioned-type: secret
---

# ID3D12Device5::GetRaytracingAccelerationStructurePrebuildInfo (Xbox Series consoles)  


Query the driver for resource requirements to build an acceleration structure.


## Syntax

```cpp
void GetRaytracingAccelerationStructurePrebuildInfo(
    const D3D12_BUILD_RAYTRACING_ACCELERATION_STRUCTURE_INPUTS  pDesc,
    D3D12_RAYTRACING_ACCELERATION_STRUCTURE_PREBUILD_INFO  pInfo
)
```

### Parameters
*pDesc [in]*  
Type: const D3D12_BUILD_RAYTRACING_ACCELERATION_STRUCTURE_INPUTS *

Description of the acceleration structure build. This structure is shared with [BuildRaytracingAccelerationStructure](../../id3d12graphicscommandlist4/methods/id3d12graphicscommandlist4_buildraytracingaccelerationstructure_public.md).  For more information, see [D3D12_BUILD_RAYTRACING_ACCELERATION_STRUCTURE_INPUTS](../../../structs/d3d12_build_raytracing_acceleration_structure_inputs_public.md).

The implementation is allowed to look at all the CPU parameters in this struct and nested structs.  It may not inspect/dereference any GPU virtual addresses, other than to check to see if a pointer is NULL or not, such as the optional transform in [D3D12_RAYTRACING_GEOMETRY_TRIANGLES_DESC](../../../structs/d3d12_raytracing_geometry_triangles_desc_public.md), without dereferencing it. In other words, the calculation of resource requirements for the acceleration structure does not depend on the actual geometry data (such as vertex positions), rather it can only depend on overall properties, such as the number of triangles, number of instances etc.


*pInfo [out]*  
Type: D3D12_RAYTRACING_ACCELERATION_STRUCTURE_PREBUILD_INFO *

The result of the query.


### Return value
Type: void

None.

## Remarks

The input acceleration structure description is the same as what goes into [BuildRaytracingAccelerationStructure](../../id3d12graphicscommandlist4/methods/id3d12graphicscommandlist4_buildraytracingaccelerationstructure_public.md). The result of this function lets the application provide the correct amount of output storage and scratch storage to <b>BuildRaytracingAccelerationStructure</b> given the same geometry.

Builds can also be done with the same configuration passed to <b>GetAccelerationStructurePrebuildInfo</b> overall except equal or smaller counts for the number of geometries/instances or the  number of vertices/indices/AABBs in any given geometry.  In this case the storage requirements reported with the original sizes passed to <b>GetRaytracingAccelerationStructurePrebuildInfo</b> will be valid - the build may actually consume less space but not more.  This is handy for app scenarios where having conservatively large storage allocated for acceleration structures is fine.

This method is on the device interface as opposed to command list on the assumption that drivers must be able to calculate resource requirements for an acceleration structure build from only looking at the CPU-visible portions of the call, without having to dereference any pointers to GPU memory containing actual vertex data, index data, etc.

## Requirements

**Header:** d3d12_xs.h  
**Library:** d3d12_xs.lib  
**Supported Platforms**: Xbox Series consoles

## See Also

[ID3D12Device5](../gc\reference\graphics\d3d12_x\interfaces\id3d12device/id3d12device.md)


