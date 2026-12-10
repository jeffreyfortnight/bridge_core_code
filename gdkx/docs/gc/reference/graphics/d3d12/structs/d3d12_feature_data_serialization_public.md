---
author: sdgmiller
title: "D3D12_FEATURE_DATA_SERIALIZATION"
description: "Indicates the level of support for heap serialization."
kindex: D3D12_FEATURE_DATA_SERIALIZATION
ms.author: xgdev
ms.topic: reference
edited: 00/00/0000
ms.ghast.git.hash: 8f2547f96c61b4c1950a8bcfe2bc98739dc6f3b3
ms.ghast.git.reporelativepath: sdk-api-src/content/d3d12/ns-d3d12-d3d12_feature_data_serialization.md
ms.ghast.git.repourl: https://github.com/MicrosoftDocs/sdk-api.git
ms.ghast.translator.version: 1
permissioned-type: secret
---

# D3D12_FEATURE_DATA_SERIALIZATION


Indicates the level of support for heap serialization.



## Syntax

```cpp
typedef struct D3D12_FEATURE_DATA_SERIALIZATION
{
    UINT NodeIndex;
    D3D12_HEAP_SERIALIZATION_TIER HeapSerializationTier;
} D3D12_FEATURE_DATA_SERIALIZATION
```

### Members
*NodeIndex*  
Type: UINT

An input field, indicating the adapter index to query.


*HeapSerializationTier*  
Type: D3D12_HEAP_SERIALIZATION_TIER

An output field, indicating the tier of heap serialization support.


## Remarks

## Requirements

**Header:** d3d12_xs.h or d3d12_x.h  
**Library:** d3d12_xs.lib or d3d12_x.lib  
**Supported Platforms**: Xbox Series consoles and Xbox One family

## See Also