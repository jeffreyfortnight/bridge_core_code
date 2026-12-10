---
author: sdgmiller
title: "D3D12_QUERY_HEAP_TYPE (Xbox One family)"
description: "Specifies the type of query heap to create."
kindex: D3D12_QUERY_HEAP_TYPE
ms.author: xgdev
ms.topic: reference
edited: 00/00/0000
quality: good
ms.date: '08/01/2022'
permissioned-type: secret
---

# D3D12_QUERY_HEAP_TYPE (Xbox One family)  

Specifies the type of query heap to create.  

## Syntax  
  
```cpp
typedef enum D3D12_QUERY_HEAP_TYPE
{  
    D3D12_QUERY_HEAP_TYPE_OCCLUSION = 0,  
    D3D12_QUERY_HEAP_TYPE_TIMESTAMP = 1,  
    D3D12_QUERY_HEAP_TYPE_PIPELINE_STATISTICS = 2,  
    D3D12_QUERY_HEAP_TYPE_SO_STATISTICS = 3,  
    D3D12_QUERY_HEAP_TYPE_COPY_QUEUE_TIMESTAMP = 5,  
    D3D12XBOX_QUERY_HEAP_TYPE_DMA_TIMESTAMP = 7,  
    D3D12XBOX_QUERY_HEAP_TYPE_OCCLUSION_NO_SYNC = 9,  
    D3D12XBOX_QUERY_HEAP_TYPE_TIMESTAMP_NO_SYNC = 10,  
    D3D12XBOX_QUERY_HEAP_TYPE_DMA_TIMESTAMP_NO_SYNC = 11,  
    D3D12_QUERY_HEAP_TYPE_MAX_VALID = 13  
} D3D12_QUERY_HEAP_TYPE  
```  
  
## Constants  
  
| Constant | Description |
| --- | --- |
| D3D12_QUERY_HEAP_TYPE_OCCLUSION | This returns a binary 0/1 result: 0 indicates that no samples passed depth and stencil testing, 1 indicates that at least one sample passed depth and stencil testing. This enables occlusion queries to not interfere with any GPU performance optimization associated with depth/stencil testing. |  
| D3D12_QUERY_HEAP_TYPE_TIMESTAMP | Indicates that the heap is used for high-performance timing data. |  
| D3D12_QUERY_HEAP_TYPE_PIPELINE_STATISTICS | Indicates that the heap contains pipeline data. Refer to **D3D12_QUERY_DATA_PIPELINE_STATISTICS**. |  
| D3D12_QUERY_HEAP_TYPE_SO_STATISTICS | Indicates that the heap is to contain stream output data. Refer to **D3D12_QUERY_DATA_SO_STATISTICS**. |  
| D3D12_QUERY_HEAP_TYPE_COPY_QUEUE_TIMESTAMP | Indicates that the heap is to contain copy queue timestamp data. |  
| D3D12XBOX_QUERY_HEAP_TYPE_DMA_TIMESTAMP | Indicates that the heap is used for high-performance timing data on the Xbox One&ndash;specific DMA functionality. |  
| D3D12XBOX_QUERY_HEAP_TYPE_OCCLUSION_NO_SYNC | Uses **D3D12_QUERY_HEAP_TYPE_OCCLUSION** queries but performs no synchronization between query-end and ResolveQueryData operations. Before attempting to resolve queries, the user must ensure that they have been completed. |  
| D3D12XBOX_QUERY_HEAP_TYPE_TIMESTAMP_NO_SYNC | Uses **D3D12_QUERY_HEAP_TYPE_TIMESTAMP** queries but performs no synchronization between query-end and ResolveQueryData operations. Before attempting to resolve queries, the user must ensure that they have been completed. |  
| D3D12XBOX_QUERY_HEAP_TYPE_DMA_TIMESTAMP_NO_SYNC | Uses **D3D12XBOX_QUERY_HEAP_TYPE_DMA_TIMESTAMP** queries but performs no synchronization between query-end and ResolveQueryData operations. Before attempting to resolve queries, the user must ensure that they have been completed. |  
| D3D12_QUERY_HEAP_TYPE_MAX_VALID | A value that marks the exclusive upper bound of valid values represented by this enumeration. |  

## Requirements  
  
**Header:** d3d12_x.h
  
**Supported platforms:** Xbox One family  
  
## Remarks

The [D3D12_QUERY_HEAP_DESC](https://learn.microsoft.com/windows/desktop/api/d3d12/ns-d3d12-d3d12_query_heap_desc) structure uses this enumeration.

The Microsoft Game Development Kit (GDK) for Xbox One defines the extension members in this enumeration, starting with **D3D12XBOX_QUERY_HEAP_TYPE_DMA_TIMESTAMP**. For the non-Xbox&ndash;specific version of this enumeration, see [D3D12_QUERY_HEAP_TYPE](https://learn.microsoft.com/windows/desktop/api/d3d12/ne-d3d12-d3d12_query_heap_type).

## See also

[d3d12_x](../gc\reference\graphics\d3d12_x/d3d12_x_members.md)

