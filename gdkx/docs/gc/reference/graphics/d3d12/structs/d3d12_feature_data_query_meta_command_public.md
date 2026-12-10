---
author: sdgmiller
title: "D3D12_FEATURE_DATA_QUERY_META_COMMAND"
description: "Indicates the level of support that the adapter provides for metacommands."
kindex: D3D12_FEATURE_DATA_QUERY_META_COMMAND
ms.author: xgdev
ms.topic: reference
edited: 00/00/0000
ms.ghast.git.hash: 8f2547f96c61b4c1950a8bcfe2bc98739dc6f3b3
ms.ghast.git.reporelativepath: sdk-api-src/content/d3d12/ns-d3d12-d3d12_feature_data_query_meta_command.md
ms.ghast.git.repourl: https://github.com/MicrosoftDocs/sdk-api.git
ms.ghast.translator.version: 1
permissioned-type: secret
---

# D3D12_FEATURE_DATA_QUERY_META_COMMAND


Indicates the level of support that the adapter provides for metacommands.



## Syntax

```cpp
typedef struct D3D12_FEATURE_DATA_QUERY_META_COMMAND
{
    GUID CommandId;
    UINT NodeMask;
    const void  pQueryInputData;
    SIZE_T QueryInputDataSizeInBytes;
    void  pQueryOutputData;
    SIZE_T QueryOutputDataSizeInBytes;
} D3D12_FEATURE_DATA_QUERY_META_COMMAND
```

### Members
*CommandId*  
Type: GUID

The fixed GUID that identifies the metacommand to query about.


*NodeMask*  
Type: UINT

For single GPU operation, this is zero. If there are multiple GPU nodes, a bit is set to identify a node (the device's physical adapter). Each bit in the mask corresponds to a single node. Only 1 bit must be set. Refer to [Multi-adapter systems](https://learn.microsoft.com/windows/win32/direct3d12/multi-engine).


*pQueryInputData*  
Type: const void *

A pointer to a buffer containing the query input data. Allocate *QueryInputDataSizeInBytes* bytes.


*QueryInputDataSizeInBytes*  
Type: SIZE_T

The size of the buffer pointed to by *pQueryInputData*, in bytes.


*pQueryOutputData*  
Type: void *

A pointer to a buffer containing the query output data.


*QueryOutputDataSizeInBytes*  
Type: SIZE_T

The size of the buffer pointed to by *pQueryOutputData*, in bytes.


## Remarks

## Requirements

**Header:** d3d12_xs.h or d3d12_x.h  
**Library:** d3d12_xs.lib or d3d12_x.lib  
**Supported Platforms**: Xbox Series consoles and Xbox One family

## See Also