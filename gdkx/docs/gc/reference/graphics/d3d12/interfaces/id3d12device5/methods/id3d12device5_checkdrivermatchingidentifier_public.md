---
author: sdgmiller
title: "CheckDriverMatchingIdentifier (Xbox Series consoles)"
description: "Reports the compatibility of serialized data, such as a serialized raytracing acceleration structure resulting from a call to CopyRaytracingAccelerationStructure with mode D3D12_RAYTRACING_ACCELERATION_STRUCTURE_COPY_MODE_SERIALIZE, with the current device/driver."
kindex: ID3D12Device5::CheckDriverMatchingIdentifier
ms.author: xgdev
ms.topic: reference
edited: 00/00/0000
ms.ghast.git.hash: b35e195314350c27fcd0c24b3a71f2d9b9e458d3
ms.ghast.git.reporelativepath: sdk-api-src/content/d3d12/nf-d3d12-id3d12device5-checkdrivermatchingidentifier.md
ms.ghast.git.repourl: https://github.com/MicrosoftDocs/sdk-api.git
ms.ghast.translator.version: 1
permissioned-type: secret
---

# ID3D12Device5::CheckDriverMatchingIdentifier (Xbox Series consoles)  


Reports the compatibility of serialized data, such as a serialized raytracing acceleration structure resulting from a call to [CopyRaytracingAccelerationStructure](../../id3d12graphicscommandlist4/methods/id3d12graphicscommandlist4_copyraytracingaccelerationstructure_public.md) with mode  [D3D12_RAYTRACING_ACCELERATION_STRUCTURE_COPY_MODE_SERIALIZE](../../../enums/d3d12_raytracing_acceleration_structure_copy_mode_public.md), with the current device/driver.


## Syntax

```cpp
D3D12_DRIVER_MATCHING_IDENTIFIER_STATUS CheckDriverMatchingIdentifier(
    D3D12_SERIALIZED_DATA_TYPE SerializedDataType,
    const D3D12_SERIALIZED_DATA_DRIVER_MATCHING_IDENTIFIER  pIdentifierToCheck
)
```

### Parameters
*SerializedDataType [in]*  
Type: D3D12_SERIALIZED_DATA_TYPE

The type of the serialized data. For more information, see [D3D12_SERIALIZED_DATA_TYPE](../../../enums/d3d12_serialized_data_type_public.md).


*pIdentifierToCheck [in]*  
Type: const D3D12_SERIALIZED_DATA_DRIVER_MATCHING_IDENTIFIER *

Identifier from the header of the serialized data to check with the driver. For more information, see [D3D12_SERIALIZED_DATA_DRIVER_MATCHING_IDENTIFIER](../../../structs/d3d12_serialized_data_driver_matching_identifier_public.md).


### Return value
Type: D3D12_DRIVER_MATCHING_IDENTIFIER_STATUS

The returned compatibility status. For more information, see [D3D12_DRIVER_MATCHING_IDENTIFIER_STATUS](../../../enums/d3d12_driver_matching_identifier_status_public.md).


## Requirements

**Header:** d3d12_xs.h  
**Library:** d3d12_xs.lib  
**Supported Platforms**: Xbox Series consoles

## See Also

[ID3D12Device5](../gc\reference\graphics\d3d12_x\interfaces\id3d12device/id3d12device.md)


