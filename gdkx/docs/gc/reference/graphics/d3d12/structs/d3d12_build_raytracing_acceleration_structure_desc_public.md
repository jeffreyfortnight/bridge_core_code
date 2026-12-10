---
author: sdgmiller
title: "D3D12_BUILD_RAYTRACING_ACCELERATION_STRUCTURE_DESC (Xbox Series consoles)"
description: "Describes a raytracing acceleration structure. Pass this structure into ID3D12GraphicsCommandList4::BuildRaytracingAccelerationStructure to describe the acceleration structure to be built."
kindex: D3D12_BUILD_RAYTRACING_ACCELERATION_STRUCTURE_DESC
ms.author: xgdev
ms.topic: reference
edited: 00/00/0000
ms.ghast.git.hash: 942149a7eb6a47bb4ed45197897829cf454d28da
ms.ghast.git.reporelativepath: sdk-api-src/content/d3d12/ns-d3d12-d3d12_build_raytracing_acceleration_structure_desc.md
ms.ghast.git.repourl: https://github.com/MicrosoftDocs/sdk-api.git
ms.ghast.translator.version: 1
permissioned-type: secret
---

# D3D12_BUILD_RAYTRACING_ACCELERATION_STRUCTURE_DESC (Xbox Series consoles)  


Describes a raytracing acceleration structure. Pass this structure into [ID3D12GraphicsCommandList4::BuildRaytracingAccelerationStructure](../interfaces/id3d12graphicscommandlist4/methods/id3d12graphicscommandlist4_buildraytracingaccelerationstructure_public.md) to describe the acceleration structure to be built.



## Syntax

```cpp
typedef struct D3D12_BUILD_RAYTRACING_ACCELERATION_STRUCTURE_DESC
{
    D3D12_GPU_VIRTUAL_ADDRESS DestAccelerationStructureData;
    D3D12_BUILD_RAYTRACING_ACCELERATION_STRUCTURE_INPUTS Inputs;
    D3D12_GPU_VIRTUAL_ADDRESS SourceAccelerationStructureData;
    D3D12_GPU_VIRTUAL_ADDRESS ScratchAccelerationStructureData;
} D3D12_BUILD_RAYTRACING_ACCELERATION_STRUCTURE_DESC
```

### Members
*DestAccelerationStructureData*  
Type: D3D12_GPU_VIRTUAL_ADDRESS

Location to store resulting acceleration structure.  [ID3D12Device5::GetRaytracingAccelerationStructurePrebuildInfo](../interfaces/id3d12device5/methods/id3d12device5_getraytracingaccelerationstructureprebuildinfo_public.md) reports the amount of memory required for the result here given a set of acceleration structure build parameters.

The address must be aligned to 256 bytes, defined as [D3D12_RAYTRACING_ACCELERATION_STRUCTURE_BYTE_ALIGNMENT](https://learn.microsoft.com/windows/desktop/direct3d12/constants).

> **Important:**  
> The memory must be in state [**D3D12_RESOURCE_STATE_RAYTRACING_ACCELERATION_STRUCTURE**](../../d3d12_x/enums/d3d12_resource_states.md).


*Inputs*  
Type: D3D12_BUILD_RAYTRACING_ACCELERATION_STRUCTURE_INPUTS

Description of the input data for the acceleration structure build.  This is data is stored in a separate structure because it is also used with <b>GetRaytracingAccelerationStructurePrebuildInfo</b>.


*SourceAccelerationStructureData*  
Type: D3D12_GPU_VIRTUAL_ADDRESS

Address of an existing acceleration structure if an acceleration structure update (an incremental build) is being requested, by setting  [D3D12_RAYTRACING_ACCELERATION_STRUCTURE_BUILD_FLAG_PERFORM_UPDATE](../enums/d3d12_raytracing_acceleration_structure_build_flags_public.md) in the Flags parameter.  Otherwise this address must be NULL.

If this address is the same as <i>DestAccelerationStructureData</i>, the update is to be performed in-place.  Any other form of overlap of the source and destination memory is invalid and produces undefined behavior.

The address must be aligned to 256 bytes, defined as [D3D12_RAYTRACING_ACCELERATION_STRUCTURE_BYTE_ALIGNMENT](https://learn.microsoft.com/windows/desktop/direct3d12/constants), which should automatically be the case because any existing acceleration structure passed in here would have already been required to be placed with such alignment.

> **Important:**  
> The memory must be in state [**D3D12_RESOURCE_STATE_RAYTRACING_ACCELERATION_STRUCTURE**](../../d3d12_x/enums/d3d12_resource_states.md).

#### ScratchAccelerationStructureData

Location where the build will store temporary data.  <b>GetRaytracingAccelerationStructurePrebuildInfo</b> reports the amount of scratch memory the implementation will need for a given set of acceleration structure build parameters.

> **Important:**  
> The memory must be in state [**D3D12_RESOURCE_STATE_UNORDERED_ACCESS**](../../d3d12_x/enums/d3d12_resource_states.md).


*ScratchAccelerationStructureData*  
Type: D3D12_GPU_VIRTUAL_ADDRESS

## Requirements

**Header:** d3d12_xs.h  
**Library:** d3d12_xs.lib  
**Supported Platforms**: Xbox Series consoles
