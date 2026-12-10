---
author: sdgmiller
title: "D3D12_QUERY_DATA_SO_STATISTICS"
description: "Describes query data for stream output."
kindex: D3D12_QUERY_DATA_SO_STATISTICS
ms.author: xgdev
ms.topic: reference
edited: 00/00/0000
ms.ghast.git.hash: 9daa5c2fae2a7159ea8e7a353b93b4acb10b9d7e
ms.ghast.git.reporelativepath: sdk-api-src/content/d3d12/ns-d3d12-d3d12_query_data_so_statistics.md
ms.ghast.git.repourl: https://github.com/MicrosoftDocs/sdk-api.git
ms.ghast.translator.version: 1
permissioned-type: secret
---

# D3D12_QUERY_DATA_SO_STATISTICS


Describes query data about the amount of data streamed out to the stream-output buffers.



## Syntax

```cpp
typedef struct D3D12_QUERY_DATA_SO_STATISTICS
{
    UINT64 NumPrimitivesWritten;
    UINT64 PrimitivesStorageNeeded;
} D3D12_QUERY_DATA_SO_STATISTICS
```

### Members
*NumPrimitivesWritten*  
Type: UINT64

The number of primitives (that is, points, lines, and triangles) that were actually written to the stream output resource.


*PrimitivesStorageNeeded*  
Type: UINT64

If the stream output resource is large enough, then *PrimitivesStorageNeeded* represents the total number of primitives written to the stream output resource. Otherwise, it represents the total number of primitives that *would* have been written to the stream-output resource had there been enough space for them all.


## Remarks

Use this structure with [D3D12_QUERY_HEAP_TYPE](../../d3d12_x/enums/d3d12_query_heap_type.md) and [CreateQueryHeap](../interfaces/id3d12device/methods/id3d12device_createqueryheap_public.md).

## Requirements

**Header:** d3d12_xs.h or d3d12_x.h  
**Library:** d3d12_xs.lib or d3d12_x.lib  
**Supported Platforms**: Xbox Series consoles and Xbox One family

## See Also

* [Core structures](https://learn.microsoft.com/windows/win32/direct3d12/direct3d-12-structures)
