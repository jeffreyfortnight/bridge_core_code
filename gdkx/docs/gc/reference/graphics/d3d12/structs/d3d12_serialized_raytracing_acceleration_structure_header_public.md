---
author: sdgmiller
title: "D3D12_SERIALIZED_RAYTRACING_ACCELERATION_STRUCTURE_HEADER (Xbox Series consoles)"
description: "Defines the header for a serialized raytracing acceleration structure."
kindex: D3D12_SERIALIZED_RAYTRACING_ACCELERATION_STRUCTURE_HEADER
ms.author: xgdev
ms.topic: reference
edited: 00/00/0000
ms.ghast.git.hash: '0797841e74f7d55cba99a08948b601604799ef07'
ms.ghast.git.reporelativepath: sdk-api-src/content/d3d12/ns-d3d12-d3d12_serialized_raytracing_acceleration_structure_header.md
ms.ghast.git.repourl: https://github.com/MicrosoftDocs/sdk-api.git
ms.ghast.translator.version: 1
permissioned-type: secret
---

# D3D12_SERIALIZED_RAYTRACING_ACCELERATION_STRUCTURE_HEADER (Xbox Series consoles)  


Defines the header for a serialized raytracing acceleration structure.



## Syntax

```cpp
typedef struct D3D12_SERIALIZED_RAYTRACING_ACCELERATION_STRUCTURE_HEADER
{
    D3D12_SERIALIZED_DATA_DRIVER_MATCHING_IDENTIFIER DriverMatchingIdentifier;
    UINT64 SerializedSizeInBytesIncludingHeader;
    UINT64 DeserializedSizeInBytes;
    UINT64 NumBottomLevelAccelerationStructurePointersAfterHeader;
} D3D12_SERIALIZED_RAYTRACING_ACCELERATION_STRUCTURE_HEADER
```

### Members
*DriverMatchingIdentifier*  
Type: D3D12_SERIALIZED_DATA_DRIVER_MATCHING_IDENTIFIER

The driver-matching identifier.


*SerializedSizeInBytesIncludingHeader*  
Type: UINT64

The size of serialized data.


*DeserializedSizeInBytes*  
Type: UINT64

Size of the memory that will be consumed when the acceleration structure is deserialized.  This value is less than or equal to the size of the original acceleration structure before it was serialized.


*NumBottomLevelAccelerationStructurePointersAfterHeader*  
Type: UINT64

Size of the array of [D3D12_GPU_VIRTUAL_ADDRESS](https://learn.microsoft.com/windows/desktop/direct3d12/d3d12_gpu_virtual_address) values that follow the header.  For more information, see [D3D12_RAYTRACING_ACCELERATION_STRUCTURE_POSTBUILD_INFO_SERIALIZATION_DESC](../gdk-dev\console-dev\overviews\threads/serialization.md).

## Requirements

**Header:** d3d12_xs.h  
**Library:** d3d12_xs.lib  
**Supported Platforms**: Xbox Series consoles


