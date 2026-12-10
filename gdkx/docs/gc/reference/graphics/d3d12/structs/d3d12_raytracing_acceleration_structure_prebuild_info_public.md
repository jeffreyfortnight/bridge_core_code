---
author: sdgmiller
title: "D3D12_RAYTRACING_ACCELERATION_STRUCTURE_PREBUILD_INFO (Xbox Series consoles)"
description: "Represents prebuild information about a raytracing acceleration structure. Get an instance of this structure by calling GetRaytracingAccelerationStructurePrebuildInfo."
kindex: D3D12_RAYTRACING_ACCELERATION_STRUCTURE_PREBUILD_INFO
ms.author: xgdev
ms.topic: reference
edited: 00/00/0000
ms.ghast.git.hash: 76216716ea0b4912c8905eaa4aa1b0c91c33d0a9
ms.ghast.git.reporelativepath: sdk-api-src/content/d3d12/ns-d3d12-d3d12_raytracing_acceleration_structure_prebuild_info.md
ms.ghast.git.repourl: https://github.com/MicrosoftDocs/sdk-api.git
ms.ghast.translator.version: 1
permissioned-type: secret
---

# D3D12_RAYTRACING_ACCELERATION_STRUCTURE_PREBUILD_INFO (Xbox Series consoles)  


Represents prebuild information about a raytracing acceleration structure. Get an instance of this structure by calling [GetRaytracingAccelerationStructurePrebuildInfo](../interfaces/id3d12device5/methods/id3d12device5_getraytracingaccelerationstructureprebuildinfo_public.md).



## Syntax

```cpp
typedef struct D3D12_RAYTRACING_ACCELERATION_STRUCTURE_PREBUILD_INFO
{
    UINT64 ResultDataMaxSizeInBytes;
    UINT64 ScratchDataSizeInBytes;
    UINT64 UpdateScratchDataSizeInBytes;
} D3D12_RAYTRACING_ACCELERATION_STRUCTURE_PREBUILD_INFO
```

### Members
*ResultDataMaxSizeInBytes*  
Type: UINT64

Size required to hold the result of an acceleration structure build based on the specified inputs.


*ScratchDataSizeInBytes*  
Type: UINT64

Scratch storage on the GPU required during acceleration structure build based on the specified inputs.



#### UpdateScratchDataSizeInBytes

Scratch storage on GPU required during an acceleration structure update based on the specified inputs.  This only needs to be called for the original acceleration structure build, and defines the scratch storage requirement for every acceleration structure update, other than the initial build.

If the [D3D12_RAYTRACING_ACCELERATION_STRUCTURE_BUILD_FLAG_ALLOW_UPDATE](../enums/d3d12_raytracing_acceleration_structure_build_flags_public.md) flag is not specified when calling [GetRaytracingAccelerationStructurePrebuildInfo](../interfaces/id3d12device5/methods/id3d12device5_getraytracingaccelerationstructureprebuildinfo_public.md), the returned value of this field is 0.


*UpdateScratchDataSizeInBytes*  
Type: UINT64

## Requirements

**Header:** d3d12_xs.h  
**Library:** d3d12_xs.lib  
**Supported Platforms**: Xbox Series consoles
