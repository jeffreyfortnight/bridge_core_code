---
author: sdgmiller
title: "D3D12_FEATURE_DATA_D3D12_OPTIONS3"
description: "Indicates the level of support that the adapter provides for timestamp queries, format-casting, immediate write, view instancing, and barycentrics."
kindex: D3D12_FEATURE_DATA_D3D12_OPTIONS3
ms.author: xgdev
ms.topic: reference
edited: 00/00/0000
ms.ghast.git.hash: '0797841e74f7d55cba99a08948b601604799ef07'
ms.ghast.git.reporelativepath: sdk-api-src/content/d3d12/ns-d3d12-d3d12_feature_data_d3d12_options3.md
ms.ghast.git.repourl: https://github.com/MicrosoftDocs/sdk-api.git
ms.ghast.translator.version: 1
permissioned-type: secret
---

# D3D12_FEATURE_DATA_D3D12_OPTIONS3


Indicates the level of support that the adapter provides for timestamp queries, format-casting, immediate write, view instancing, and barycentrics.



## Syntax

```cpp
typedef struct D3D12_FEATURE_DATA_D3D12_OPTIONS3
{
    BOOL CopyQueueTimestampQueriesSupported;
    BOOL CastingFullyTypedFormatSupported;
    D3D12_COMMAND_LIST_SUPPORT_FLAGS WriteBufferImmediateSupportFlags;
    D3D12_VIEW_INSTANCING_TIER ViewInstancingTier;
    BOOL BarycentricsSupported;
} D3D12_FEATURE_DATA_D3D12_OPTIONS3
```

### Members
*CopyQueueTimestampQueriesSupported*  
Type: BOOL

Indicates whether timestamp queries are supported on copy queues.


*CastingFullyTypedFormatSupported*  
Type: BOOL

Indicates whether casting from one fully typed format to another, compatible, format is supported.


*WriteBufferImmediateSupportFlags*  
Type: D3D12_COMMAND_LIST_SUPPORT_FLAGS

Indicates the kinds of command lists that support the ability to write an immediate value directly from the command stream into a specified buffer.


*ViewInstancingTier*  
Type: D3D12_VIEW_INSTANCING_TIER

Indicates the level of support the adapter has for view instancing.


*BarycentricsSupported*  
Type: BOOL

Indicates whether barycentrics are supported.


## Requirements

**Header:** d3d12_xs.h or d3d12_x.h  
**Library:** d3d12_xs.lib or d3d12_x.lib  
**Supported Platforms**: Xbox Series consoles and Xbox One family

## See Also

[Core Structures](https://learn.microsoft.com/windows/desktop/direct3d12/direct3d-12-structures)



[D3D12_FEATURE](../enums/d3d12_feature_public.md)
