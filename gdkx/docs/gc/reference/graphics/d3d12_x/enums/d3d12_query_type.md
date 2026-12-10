---
author: sdgmiller
title: "D3D12_QUERY_TYPE (Xbox One family)"
description: "Specifies the type of a query."
kindex: D3D12_QUERY_TYPE
ms.author: mattbron
ms.topic: reference
edited: 07/25/2019
ms.date: '08/01/2022'
permissioned-type: secret
---

# D3D12_QUERY_TYPE (Xbox One family)  

Specifies the type of a query.  

## Syntax  
  
```cpp
typedef enum D3D12_QUERY_TYPE
{  
    D3D12_QUERY_TYPE_OCCLUSION = 0,  
    D3D12_QUERY_TYPE_BINARY_OCCLUSION = 1,  
    D3D12_QUERY_TYPE_TIMESTAMP = 2,  
    D3D12_QUERY_TYPE_PIPELINE_STATISTICS = 3,  
    D3D12_QUERY_TYPE_SO_STATISTICS_STREAM0 = 4,  
    D3D12_QUERY_TYPE_SO_STATISTICS_STREAM1 = 5,  
    D3D12_QUERY_TYPE_SO_STATISTICS_STREAM2 = 6,  
    D3D12_QUERY_TYPE_SO_STATISTICS_STREAM3 = 7,  
    D3D12XBOX_QUERY_TYPE_PREDICATION_STATUS = 12  
} D3D12_QUERY_TYPE  
```  
  
## Constants  
  
| Constant | Description |
| --- | --- |
| D3D12_QUERY_TYPE_OCCLUSION | Indicates that the query is for depth occlusion and stencil occlusion counts. |  
| D3D12_QUERY_TYPE_BINARY_OCCLUSION | Indicates that the query is for binary depth occlusion and stencil occlusion statistics. A query of this type functions like **D3D12_QUERY_TYPE_OCCLUSION** but returns a binary 0/1 result: 0 indicates that no samples passed depth and stencil testing, and 1 indicates that at least one sample passed depth and stencil testing. This prevents occlusion queries from interfering with any GPU-performance optimization associated with depth and stencil testing. |  
| D3D12_QUERY_TYPE_TIMESTAMP | Indicates that the query is for high-definition GPU and CPU timestamps. |  
| D3D12_QUERY_TYPE_PIPELINE_STATISTICS | Indicates that the query type is for graphics pipeline statistics. For more information, see [D3D12_QUERY_DATA_PIPELINE_STATISTICS](https://learn.microsoft.com/windows/desktop/api/d3d12/ns-d3d12-d3d12_query_data_pipeline_statistics). |  
| D3D12_QUERY_TYPE_SO_STATISTICS_STREAM0 | Output statistics for stream 0. Direct3D 12 has no single stream output (SO) overflow query for all output streams. Apps need to issue multiple single-stream queries and then correlate the results.<br/><br/> Stream output is the ability of the GPU to write vertices to a buffer. The stream output counters monitor progress. |  
| D3D12_QUERY_TYPE_SO_STATISTICS_STREAM1 | Output statistics for stream 1. |  
| D3D12_QUERY_TYPE_SO_STATISTICS_STREAM2 | Output statistics for stream 2. |  
| D3D12_QUERY_TYPE_SO_STATISTICS_STREAM3 | Output statistics for stream 3. |  
| D3D12XBOX_QUERY_TYPE_PREDICATION_STATUS | Predication performance statistics. |  
  
## Requirements  
  
**Header:** d3d12_x.h
  
**Supported platforms:** Xbox One family  
  
## Remarks

The following functions use this enumeration:

* [BeginQuery](https://learn.microsoft.com/windows/desktop/api/d3d12/nf-d3d12-id3d12graphicscommandlist-beginquery)
* [EndQuery](https://learn.microsoft.com/windows/desktop/api/d3d12/nf-d3d12-id3d12graphicscommandlist-endquery)
* [ResolveQueryData](https://learn.microsoft.com/windows/desktop/api/d3d12/nf-d3d12-id3d12graphicscommandlist-resolvequerydata)

The Microsoft Game Development Kit (GDK) for Xbox One defines the **D3D12XBOX_QUERY_TYPE_PREDICATION_STATUS** extension member. For the non-Xbox&ndash;specific version of this enumeration, see [D3D12_QUERY_TYPE](https://learn.microsoft.com/windows/desktop/api/d3d12/ne-d3d12-d3d12_query_heap_type).
  
## See also

[d3d12_x](../gc\reference\graphics\d3d12_x/d3d12_x_members.md)

