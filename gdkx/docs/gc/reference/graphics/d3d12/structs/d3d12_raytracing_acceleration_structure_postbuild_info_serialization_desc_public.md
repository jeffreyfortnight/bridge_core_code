---
author: sdgmiller
title: "D3D12_RAYTRACING_ACCELERATION_STRUCTURE_POSTBUILD_INFO_SERIALIZATION_DESC (Xbox Series consoles)"
description: "Describes the size and layout of the serialized acceleration structure and header."
kindex: D3D12_RAYTRACING_ACCELERATION_STRUCTURE_POSTBUILD_INFO_SERIALIZATION_DESC
ms.author: xgdev
ms.topic: reference
edited: 00/00/0000
ms.ghast.git.hash: '0797841e74f7d55cba99a08948b601604799ef07'
ms.ghast.git.reporelativepath: sdk-api-src/content/d3d12/ns-d3d12-d3d12_raytracing_acceleration_structure_postbuild_info_serialization_desc.md
ms.ghast.git.repourl: https://github.com/MicrosoftDocs/sdk-api.git
ms.ghast.translator.version: 1
permissioned-type: secret
---

# D3D12_RAYTRACING_ACCELERATION_STRUCTURE_POSTBUILD_INFO_SERIALIZATION_DESC (Xbox Series consoles)  


Describes the size and layout of the serialized acceleration structure and header



## Syntax

```cpp
typedef struct D3D12_RAYTRACING_ACCELERATION_STRUCTURE_POSTBUILD_INFO_SERIALIZATION_DESC
{
    UINT64 SerializedSizeInBytes;
    UINT64 NumBottomLevelAccelerationStructurePointers;
} D3D12_RAYTRACING_ACCELERATION_STRUCTURE_POSTBUILD_INFO_SERIALIZATION_DESC
```

### Members
*SerializedSizeInBytes*  
Type: UINT64

The size of the serialized acceleration structure, including a header.  The header is [D3D12_SERIALIZED_RAYTRACING_ACCELERATION_STRUCTURE_HEADER](./d3d12_serialized_raytracing_acceleration_structure_header_public.md) followed by followed by a list of pointers to bottom-level acceleration structures.


*NumBottomLevelAccelerationStructurePointers*  
Type: UINT64

The number of  64-bit GPU  virtual addresses that will be at the start of the serialized acceleration structure, after the [D3D12_SERIALIZED_RAYTRACING_ACCELERATION_STRUCTURE_HEADER](./d3d12_serialized_raytracing_acceleration_structure_header_public.md).  For a bottom-level acceleration structure this will be 0.  For a top-level acceleration structure, the pointers indicate the acceleration structures being referred to.

When deserialization occurs, these pointers to bottom-level pointers must be initialized by the app in the serialized data (just after the header) to the new locations where the bottom level acceleration structures will reside.  It is not required that these new locations to have already been populated with bottom-level acceleration structures at deserialization time, as long as they are initialized with the expected deserialized data structures before being used in raytracing.  During deserialization, the driver reads the new pointers, using them to produce an equivalent top-level acceleration structure to the original.

## Requirements

**Header:** d3d12_xs.h  
**Library:** d3d12_xs.lib  
**Supported Platforms**: Xbox Series consoles

