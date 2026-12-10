---
author: sdgmiller
title: "D3D12_SERIALIZED_DATA_TYPE (Xbox Series consoles)"
description: "Specifies the type of serialized data. Use a value from this enumeration when calling ID3D12Device5::CheckDriverMatchingIdentifier."
kindex: D3D12_SERIALIZED_DATA_TYPE
ms.author: xgdev
ms.topic: reference
edited: 00/00/0000
ms.ghast.git.hash: d3f9c3c32d73331b5f1479977942140bf8f5dafc
ms.ghast.git.reporelativepath: sdk-api-src/content/d3d12/ne-d3d12-d3d12_serialized_data_type.md
ms.ghast.git.repourl: https://github.com/MicrosoftDocs/sdk-api.git
ms.ghast.translator.version: 1
permissioned-type: secret
---

# D3D12_SERIALIZED_DATA_TYPE (Xbox Series consoles)  


Specifies the type of serialized data. Use a value from this enumeration when calling [ID3D12Device5::CheckDriverMatchingIdentifier](../interfaces/id3d12device5/methods/id3d12device5_checkdrivermatchingidentifier_public.md).



## Syntax

```cpp
typedef enum D3D12_SERIALIZED_DATA_TYPE
{
    D3D12_SERIALIZED_DATA_RAYTRACING_ACCELERATION_STRUCTURE = 0
} D3D12_SERIALIZED_DATA_TYPE
```

## Constants

| Constant | Description |
| --- | --- |
| D3D12_SERIALIZED_DATA_RAYTRACING_ACCELERATION_STRUCTURE | The serialized data is a raytracing acceleration structure. |

## Requirements

**Header:** d3d12_xs.h  
**Library:** d3d12_xs.lib  
**Supported Platforms**: Xbox Series consoles
