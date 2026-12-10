---
author: sdgmiller
title: "D3D12_DRIVER_MATCHING_IDENTIFIER_STATUS (Xbox Series consoles)"
description: "Specifies the result of a call to ID3D12Device5::CheckDriverMatchingIdentifier which queries whether serialized data is compatible with the current device and driver version."
kindex: D3D12_DRIVER_MATCHING_IDENTIFIER_STATUS
ms.author: xgdev
ms.topic: reference
edited: 00/00/0000
ms.ghast.git.hash: d3f9c3c32d73331b5f1479977942140bf8f5dafc
ms.ghast.git.reporelativepath: sdk-api-src/content/d3d12/ne-d3d12-d3d12_driver_matching_identifier_status.md
ms.ghast.git.repourl: https://github.com/MicrosoftDocs/sdk-api.git
ms.ghast.translator.version: 1
permissioned-type: secret
---

# D3D12_DRIVER_MATCHING_IDENTIFIER_STATUS (Xbox Series consoles)  


Specifies the result of a call to [ID3D12Device5::CheckDriverMatchingIdentifier](../interfaces/id3d12device5/methods/id3d12device5_checkdrivermatchingidentifier_public.md) which queries whether serialized data is compatible with the current device and driver version.



## Syntax

```cpp
typedef enum D3D12_DRIVER_MATCHING_IDENTIFIER_STATUS
{
    D3D12_DRIVER_MATCHING_IDENTIFIER_COMPATIBLE_WITH_DEVICE = 0,
    D3D12_DRIVER_MATCHING_IDENTIFIER_UNSUPPORTED_TYPE = 1,
    D3D12_DRIVER_MATCHING_IDENTIFIER_UNRECOGNIZED = 2,
    D3D12_DRIVER_MATCHING_IDENTIFIER_INCOMPATIBLE_VERSION = 3,
    D3D12_DRIVER_MATCHING_IDENTIFIER_INCOMPATIBLE_TYPE = 4
} D3D12_DRIVER_MATCHING_IDENTIFIER_STATUS
```

## Constants

| Constant | Description |
| --- | --- |
| D3D12_DRIVER_MATCHING_IDENTIFIER_COMPATIBLE_WITH_DEVICE | Serialized data is compatible with the current device/driver.  |
| D3D12_DRIVER_MATCHING_IDENTIFIER_UNSUPPORTED_TYPE | The specified [D3D12_SERIALIZED_DATA_TYPE](./d3d12_serialized_data_type_public.md) specified is unknown or unsupported.  |
| D3D12_DRIVER_MATCHING_IDENTIFIER_UNRECOGNIZED | Format of the data in [D3D12_SERIALIZED_DATA_DRIVER_MATCHING_IDENTIFIER](../structs/d3d12_serialized_data_driver_matching_identifier_public.md) is unrecognized.  This could indicate either corrupt data or the identifier was produced by a different hardware vendor.  |
| D3D12_DRIVER_MATCHING_IDENTIFIER_INCOMPATIBLE_VERSION | Serialized data is recognized, but its version is not compatible with the current driver. This result may indicate that the device is from the same hardware vendor but is an incompatible version.  |
| D3D12_DRIVER_MATCHING_IDENTIFIER_INCOMPATIBLE_TYPE | [D3D12_SERIALIZED_DATA_TYPE](./d3d12_serialized_data_type_public.md) specifies a data type that is not compatible with the type of serialized data.  As long as there is only a single defined serialized data type this error cannot not be produced. |

## Requirements

**Header:** d3d12_xs.h  
**Library:** d3d12_xs.lib  
**Supported Platforms**: Xbox Series consoles

