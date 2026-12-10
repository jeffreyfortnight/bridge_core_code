---
author: sdgmiller
title: "D3D12_SERIALIZED_DATA_DRIVER_MATCHING_IDENTIFIER"
description: "Opaque data structure describing driver versioning for a serialized acceleration structure."
kindex: D3D12_SERIALIZED_DATA_DRIVER_MATCHING_IDENTIFIER
ms.author: xgdev
ms.topic: reference
edited: 00/00/0000
ms.ghast.git.hash: '0797841e74f7d55cba99a08948b601604799ef07'
ms.ghast.git.reporelativepath: sdk-api-src/content/d3d12/ns-d3d12-d3d12_serialized_data_driver_matching_identifier.md
ms.ghast.git.repourl: https://github.com/MicrosoftDocs/sdk-api.git
ms.ghast.translator.version: 1
permissioned-type: secret
---

# D3D12_SERIALIZED_DATA_DRIVER_MATCHING_IDENTIFIER


Opaque data structure describing driver versioning for a serialized acceleration structure.  Pass this structure into a call to [ID3D12Device5::CheckDriverMatchingIdentifier](../interfaces/id3d12device5/methods/id3d12device5_checkdrivermatchingidentifier_public.md) to determine if a previously serialized acceleration structure is compatible with the current driver/device, and can therefore be deserialized and used for raytracing.



## Syntax

```cpp
typedef struct D3D12_SERIALIZED_DATA_DRIVER_MATCHING_IDENTIFIER
{
    GUID DriverOpaqueGUID;
    BYTE DriverOpaqueVersioningData;
} D3D12_SERIALIZED_DATA_DRIVER_MATCHING_IDENTIFIER
```

### Members
*DriverOpaqueGUID*  
Type: GUID

The opaque identifier of the driver.


*DriverOpaqueVersioningData*  
Type: BYTE[16]

The opaque driver versioning data.

## Requirements

**Header:** d3d12_xs.h or d3d12_x.h  
**Library:** d3d12_xs.lib or d3d12_x.lib  
**Supported Platforms**: Xbox Series consoles and Xbox One family
