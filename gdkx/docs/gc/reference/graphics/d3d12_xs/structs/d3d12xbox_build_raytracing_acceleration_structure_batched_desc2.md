---
author: sdgmiller
title: "D3D12XBOX_BUILD_RAYTRACING_ACCELERATION_STRUCTURE_BATCHED_DESC2 (Xbox Series consoles)"
description: "Extended batch build descriptor."
kindex: D3D12XBOX_BUILD_RAYTRACING_ACCELERATION_STRUCTURE_BATCHED_DESC2
ms.author: xgdev
ms.topic: reference
edited: 00/00/0000
ms.date: '08/01/2022'
permissioned-type: secret
---

# D3D12XBOX_BUILD_RAYTRACING_ACCELERATION_STRUCTURE_BATCHED_DESC2 (Xbox Series consoles)  

Extended batch build descriptor.

## Syntax  
  
```cpp
typedef struct D3D12XBOX_BUILD_RAYTRACING_ACCELERATION_STRUCTURE_BATCHED_DESC2 {  
    D3D12_BUILD_RAYTRACING_ACCELERATION_STRUCTURE_DESC Desc;  
    UINT NumPostbuildInfoDescs;  
    const D3D12_RAYTRACING_ACCELERATION_STRUCTURE_POSTBUILD_INFO_DESC* pPostbuildInfoDescs;  
    D3D12XBOX_XDXR_STREAM_DESC ExtraOptions;  
} D3D12XBOX_BUILD_RAYTRACING_ACCELERATION_STRUCTURE_BATCHED_DESC2  
```
  
### Members  
  
*Desc*  
Type: D3D12_BUILD_RAYTRACING_ACCELERATION_STRUCTURE_DESC  
  
Regular D3D build descriptor
  
*NumPostbuildInfoDescs*  
Type: UINT  
  
Regular D3D number of post build information descriptors
  
*pPostbuildInfoDescs*  
Type: const D3D12_RAYTRACING_ACCELERATION_STRUCTURE_POSTBUILD_INFO_DESC*  
  
Regular D3D post build information decsriptors
  
*ExtraOptions*  
Type: [D3D12XBOX_XDXR_STREAM_DESC](./d3d12xbox_xdxr_stream_desc.md)  
  
Extra build options for this build
  
## Remarks  
  
This structure is used as input to [BuildRaytracingAccelerationStructureBatched2X](../interfaces/ID3D12GraphicsCommandList6/methods/id3d12graphicscommandlist6_buildraytracingaccelerationstructurebatched2x.md)  
  
## Requirements  
  
**Header:** d3d12_xs.h  
**Supported Platforms**: Xbox Series consoles  
  
## See also  
[d3d12_xs](../gc\reference\graphics\d3d12_xs/d3d12_xs_members.md)  

  
  


