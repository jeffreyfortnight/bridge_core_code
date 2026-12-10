---
author: sdgmiller
title: "GetRaytracingAccelerationStructurePrebuildInfoX (Xbox Series consoles)"
description: "Queries the driver for resource requirements to build an acceleration structure."
kindex: ID3D12Device8::GetRaytracingAccelerationStructurePrebuildInfoX
ms.author: jstanard
ms.topic: reference
edited: 00/00/0000
ms.date: '08/01/2022'
permissioned-type: secret
---

# ID3D12Device8::GetRaytracingAccelerationStructurePrebuildInfoX (Xbox Series consoles)  

Equivalent to [GetRaytracingAccelerationStructurePrebuildInfo](https://learn.microsoft.com/windows/win32/api/d3d12/nf-d3d12-id3d12device5-getraytracingaccelerationstructureprebuildinfo) except that it takes into account the extra options applied to the acceleration structure when built with [BuildRaytracingAccelerationStructureBatched2X](../../ID3D12GraphicsCommandList6/methods/id3d12graphicscommandlist6_buildraytracingaccelerationstructurebatched2x.md).  

> **Note:**    
> This function *must* be used instead of [GetRaytracingAccelerationStructurePrebuildInfo](https://learn.microsoft.com/windows/win32/api/d3d12/nf-d3d12-id3d12device5-getraytracingaccelerationstructureprebuildinfo) when *pExtraOptions* is not null.  

## Syntax  
  
```cpp
void GetRaytracingAccelerationStructurePrebuildInfoX(  
         const D3D12_BUILD_RAYTRACING_ACCELERATION_STRUCTURE_INPUTS* pInputs,  
         const D3D12XBOX_XDXR_STREAM_DESC* pExtraOptions,  
         D3D12_RAYTRACING_ACCELERATION_STRUCTURE_PREBUILD_INFO* pInfo  
)  
```  
  
### Parameters  
  
*pInputs* &nbsp;&nbsp;\_In\_  
Type: D3D12_BUILD_RAYTRACING_ACCELERATION_STRUCTURE_INPUTS*  
  
Description of the acceleration structure build. This structure is shared with the various flavors of `BuildRaytracingAccelerationStructure*`. For more information, see [D3D12_BUILD_RAYTRACING_ACCELERATION_STRUCTURE_INPUTS](https://learn.microsoft.com/windows/win32/api/d3d12/ns-d3d12-d3d12_build_raytracing_acceleration_structure_inputs). 

The implementation is allowed to look at all the CPU parameters in this struct and nested structs. It may not inspect/dereference any GPU virtual addresses, other than to check to see if a pointer is NULL or not, such as the optional transform in `D3D12_RAYTRACING_GEOMETRY_TRIANGLES_DESC`, without dereferencing it. In other words, the calculation of resource requirements for the acceleration structure does not depend on the actual geometry data (such as vertex positions), rather it can only depend on overall properties, such as the number of triangles, number of instances etc.  
  
*pExtraOptions* &nbsp;&nbsp;\_In\_  
Type: [D3D12XBOX_XDXR_STREAM_DESC*](../../../structs/d3d12xbox_xdxr_stream_desc.md)  
  
Specifies the size and location of a blob of data that can be reinterpreted as one or more of the following structures:  
* `D3D12XBOX_BUILD_RAYTRACING_ACCELERATION_STRUCTURE_PARAMS1`  
* `D3D12XBOX_BUILD_RAYTRACING_ACCELERATION_STRUCTURE_PARAMS2`  
* `D3D12XBOX_BUILD_RAYTRACING_ACCELERATION_STRUCTURE_PARAMS3`  

 These structures expose Xbox feature extensions and lower-level controls to the acceleration structure build process.  

See Example 1. in [BuildRaytracingAccelerationStructureBatched2X](../../ID3D12GraphicsCommandList6/methods/id3d12graphicscommandlist6_buildraytracingaccelerationstructurebatched2x.md) for a thorough example of creating this blob, querying prebuild sizes, and performing a BVH build using extra options.
  
*pInfo* &nbsp;&nbsp;\_Out\_  
Type: D3D12_RAYTRACING_ACCELERATION_STRUCTURE_PREBUILD_INFO*  
  
The result of the query.  
  
### Return value  
Type: void
  
## Remarks  
  
Please see the description of `GetRaytracingAccelerationStructurePrebuildInfo` for more information about this function's purpose. This variant is Xbox-specific and to be used with `BuildRaytracingAccelerationStructureBatched2X` when providing a value for *pExtraOptions*.  
  
## Requirements  
  
**Header:** d3d12_xs.h  
**Library:** d3d12_xs.lib  
**Supported Platforms**: Xbox Series consoles  
  
## See also  

[ID3D12Device8](./id3d12device8_serializestateobjectx.md)

