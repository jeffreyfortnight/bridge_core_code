---
author: sdgmiller
title: "D3D12_BUILD_RAYTRACING_ACCELERATION_STRUCTURE_INPUTS (Xbox Series consoles)"
description: "Defines the inputs for a raytracing acceleration structure build operation. This structure is used by ID3D12GraphicsCommandList4::BuildRaytracingAccelerationStructure and ID3D12Device5::GetRaytracingAccelerationStructurePrebuildInfo."
kindex: D3D12_BUILD_RAYTRACING_ACCELERATION_STRUCTURE_INPUTS
ms.author: xgdev
ms.topic: reference
edited: 00/00/0000
ms.ghast.git.hash: '0797841e74f7d55cba99a08948b601604799ef07'
ms.ghast.git.reporelativepath: sdk-api-src/content/d3d12/ns-d3d12-d3d12_build_raytracing_acceleration_structure_inputs.md
ms.ghast.git.repourl: https://github.com/MicrosoftDocs/sdk-api.git
ms.ghast.translator.version: 1
permissioned-type: secret
---

# D3D12_BUILD_RAYTRACING_ACCELERATION_STRUCTURE_INPUTS (Xbox Series consoles)  


Defines the inputs for a raytracing acceleration structure build operation. This structure is used by [ID3D12GraphicsCommandList4::BuildRaytracingAccelerationStructure](../interfaces/id3d12graphicscommandlist4/methods/id3d12graphicscommandlist4_buildraytracingaccelerationstructure_public.md) and [ID3D12Device5::GetRaytracingAccelerationStructurePrebuildInfo](../interfaces/id3d12device5/methods/id3d12device5_getraytracingaccelerationstructureprebuildinfo_public.md).



## Syntax

```cpp
typedef struct D3D12_BUILD_RAYTRACING_ACCELERATION_STRUCTURE_INPUTS
{
    D3D12_RAYTRACING_ACCELERATION_STRUCTURE_TYPE Type;
    D3D12_RAYTRACING_ACCELERATION_STRUCTURE_BUILD_FLAGS Flags;
    UINT NumDescs;
    D3D12_ELEMENTS_LAYOUT DescsLayout;
    D3D12_GPU_VIRTUAL_ADDRESS InstanceDescs;
    const D3D12_RAYTRACING_GEOMETRY_DESC  pGeometryDescs;
    const D3D12_RAYTRACING_GEOMETRY_DESC const  ppGeometryDescs;
} D3D12_BUILD_RAYTRACING_ACCELERATION_STRUCTURE_INPUTS
```

### Members
*Type*  
Type: D3D12_RAYTRACING_ACCELERATION_STRUCTURE_TYPE

The type of acceleration structure to build.


*Flags*  
Type: D3D12_RAYTRACING_ACCELERATION_STRUCTURE_BUILD_FLAGS

The build flags.


*NumDescs*  
Type: UINT

If <i>Type</i> is <b>D3D12_RAYTRACING_ACCELERATION_STRUCTURE_TOP_LEVEL</b>, this value is the number of instances, laid out based on <i>DescsLayout</i>.

If <i>Type</i> is <b>D3D12_RAYTRACING_ACCELERATION_STRUCTURE_BOTTOM_LEVEL</b>, this value is the number of elements referred to by <i>pGeometryDescs</i> or <i>ppGeometryDescs</i>. Which of these fields  is used depends on <i>DescsLayout</i>.


*DescsLayout*  
Type: D3D12_ELEMENTS_LAYOUT

How geometry descriptions are specified; either an array of descriptions or an array of pointers to descriptions.


*InstanceDescs*  
Type: D3D12_GPU_VIRTUAL_ADDRESS

If <i>Type</i> is <b>D3D12_RAYTRACING_ACCELERATION_STRUCTURE_TOP_LEVEL</b>, this refers to <i>NumDescs</i>[D3D12_RAYTRACING_INSTANCE_DESC](./d3d12_raytracing_instance_desc_public.md) structures in GPU memory describing instances.  Each instance must be aligned to 16 bytes, defined as [D3D12_RAYTRACING_INSTANCE_DESC_BYTE_ALIGNMENT](https://learn.microsoft.com/windows/desktop/direct3d12/constants).

If <i>Type</i> is not <b>D3D12_RAYTRACING_ACCELERATION_STRUCTURE_TOP_LEVEL</b>, this parameter is unused.

If <i>DescLayout</i> is <b>D3D12_ELEMENTS_LAYOUT_ARRAY</b>, <i>InstanceDescs</i> points to an array of instance descriptions in GPU memory.

If <i>DescLayout</i> is <b>D3D12_ELEMENTS_LAYOUT_ARRAY_OF_POINTERS</b>, <i>InstanceDescs</i> points to an array in GPU memory of [D3D12_GPU_VIRTUAL_ADDRESS](https://learn.microsoft.com/windows/desktop/direct3d12/d3d12_gpu_virtual_address) pointers to instance descriptions.

The memory pointed to must be in state [D3D12_RESOURCE_STATE_NON_PIXEL_SHADER_RESOURCE](../../d3d12_x/enums/d3d12_resource_states.md).


*pGeometryDescs*  
Type: const D3D12_RAYTRACING_GEOMETRY_DESC *

If <i>Type</i> is <b>D3D12_RAYTRACING_ACCELERATION_STRUCTURE_BOTTOM_LEVEL</b>, and <i>DescsLayout</i> is <b>D3D12_ELEMENTS_LAYOUT_ARRAY</b>, this field is used and points to <i>NumDescs</i> contiguous <b>D3D12_RAYTRACING_GEOMETRY_DESC</b> structures on the CPU, describing individual geometries.

If <i>Type</i> is not <b>D3D12_RAYTRACING_ACCELERATION_STRUCTURE_BOTTOM_LEVEL</b> or <i>DescsLayout</i> is not <b>D3D12_ELEMENTS_LAYOUT_ARRAY</b>, this parameter is unused.


*ppGeometryDescs*  
Type: const D3D12_RAYTRACING_GEOMETRY_DESC *const *

If <i>Type</i> is <b>D3D12_RAYTRACING_ACCELERATION_STRUCTURE_BOTTOM_LEVEL</b>, and <i>DescsLayout</i> is <b>D3D12_ELEMENTS_LAYOUT_ARRAY_OF_POINTERS</b>, this field is used and points to an array of <i>NumDescs</i> pointers to [D3D12_RAYTRACING_GEOMETRY_DESC](./d3d12_raytracing_geometry_desc_public.md) structures on the CPU, describing individual geometries.


## Remarks

When used with  [GetRaytracingAccelerationStructurePrebuildInfo](../interfaces/id3d12device5/methods/id3d12device5_getraytracingaccelerationstructureprebuildinfo_public.md), which actually perform a build, any parameter that is referenced via [D3D12_GPU_VIRTUAL_ADDRESS](https://learn.microsoft.com/windows/desktop/direct3d12/d3d12_gpu_virtual_address) (an address in GPU memory), like <i>InstanceDescs</i>, will not be accessed by the operation.  So this memory does not need to be initialized yet or be in a particular resource state.  Whether GPU addresses are null or not can be inspected by the operation, even though the pointers are not dereferenced.
## Requirements

**Header:** d3d12_xs.h  
**Library:** d3d12_xs.lib  
**Supported Platforms**: Xbox Series consoles

