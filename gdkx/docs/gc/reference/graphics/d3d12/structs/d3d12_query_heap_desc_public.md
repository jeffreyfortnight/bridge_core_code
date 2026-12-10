---
author: sdgmiller
title: "D3D12_QUERY_HEAP_DESC"
description: "Describes the purpose of a query heap. A query heap contains an array of individual queries."
kindex: D3D12_QUERY_HEAP_DESC
ms.author: xgdev
ms.topic: reference
edited: 00/00/0000
ms.ghast.git.hash: 853cad16578c3a1fcfd7118e9bc2afe836df1a36
ms.ghast.git.reporelativepath: sdk-api-src/content/d3d12/ns-d3d12-d3d12_query_heap_desc.md
ms.ghast.git.repourl: https://github.com/MicrosoftDocs/sdk-api.git
ms.ghast.translator.version: 1
permissioned-type: secret
---

# D3D12_QUERY_HEAP_DESC


Describes the purpose of a query heap.
A query heap contains an array of individual queries.



## Syntax

```cpp
typedef struct D3D12_QUERY_HEAP_DESC
{
    D3D12_QUERY_HEAP_TYPE Type;
    UINT Count;
    UINT NodeMask;
} D3D12_QUERY_HEAP_DESC
```

### Members
*Type*  
Type: D3D12_QUERY_HEAP_TYPE

Specifies one member of [D3D12_QUERY_HEAP_TYPE](../../d3d12_x/enums/d3d12_query_heap_type.md).


*Count*  
Type: UINT

Specifies the number of queries the heap should contain.


*NodeMask*  
Type: UINT

For single GPU operation, set this to zero. If there are multiple GPU nodes, set a bit to identify the node (the  device's physical adapter) to which the query heap applies.
Each bit in the mask corresponds to a single node.
Only 1 bit must be set.
Refer to [Multi-adapter systems](https://learn.microsoft.com/windows/win32/direct3d12/multi-engine).


## Remarks

Use this structure with [CreateQueryHeap](../interfaces/id3d12device/methods/id3d12device_createqueryheap_public.md).

## Requirements

**Header:** d3d12_xs.h or d3d12_x.h  
**Library:** d3d12_xs.lib or d3d12_x.lib  
**Supported Platforms**: Xbox Series consoles and Xbox One family

## See Also

[Core Structures](https://learn.microsoft.com/windows/win32/direct3d12/direct3d-12-structures)
