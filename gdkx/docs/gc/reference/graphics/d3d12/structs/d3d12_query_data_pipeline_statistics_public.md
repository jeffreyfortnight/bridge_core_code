---
author: sdgmiller
title: "D3D12_QUERY_DATA_PIPELINE_STATISTICS"
description: "Query information about graphics-pipeline activity in between calls to BeginQuery and EndQuery."
kindex: D3D12_QUERY_DATA_PIPELINE_STATISTICS
ms.author: xgdev
ms.topic: reference
edited: 00/00/0000
ms.ghast.git.hash: '0797841e74f7d55cba99a08948b601604799ef07'
ms.ghast.git.reporelativepath: sdk-api-src/content/d3d12/ns-d3d12-d3d12_query_data_pipeline_statistics.md
ms.ghast.git.repourl: https://github.com/MicrosoftDocs/sdk-api.git
ms.ghast.translator.version: 1
permissioned-type: secret
---

# D3D12_QUERY_DATA_PIPELINE_STATISTICS


Query information about graphics-pipeline activity in between calls to [BeginQuery](../interfaces/id3d12graphicscommandlist/methods/id3d12graphicscommandlist_beginquery_public.md) and [EndQuery](../interfaces/id3d12graphicscommandlist/methods/id3d12graphicscommandlist_endquery_public.md).



## Syntax

```cpp
typedef struct D3D12_QUERY_DATA_PIPELINE_STATISTICS
{
    UINT64 IAVertices;
    UINT64 IAPrimitives;
    UINT64 VSInvocations;
    UINT64 GSInvocations;
    UINT64 GSPrimitives;
    UINT64 CInvocations;
    UINT64 CPrimitives;
    UINT64 PSInvocations;
    UINT64 HSInvocations;
    UINT64 DSInvocations;
    UINT64 CSInvocations;
} D3D12_QUERY_DATA_PIPELINE_STATISTICS
```

### Members
*IAVertices*  
Type: UINT64

Number of vertices read by input assembler.


*IAPrimitives*  
Type: UINT64

Number of primitives read by the input assembler. This number can be different depending on the primitive topology used. For example, a triangle strip with 6 vertices will produce 4 triangles, however a triangle list with 6 vertices will produce 2 triangles.


*VSInvocations*  
Type: UINT64

Specifies the number of vertex shader invocations. Direct3D invokes the vertex shader once per vertex.


*GSInvocations*  
Type: UINT64

Specifies the number of geometry shader invocations. When the geometry shader is set to NULL, this statistic may or may not increment depending on the graphics adapter.


*GSPrimitives*  
Type: UINT64

Specifies the number of geometry shader output primitives.


*CInvocations*  
Type: UINT64

Number of primitives that were sent to the rasterizer. When the rasterizer is disabled, this will not increment.


*CPrimitives*  
Type: UINT64

Number of primitives that were rendered. This may be larger or smaller than CInvocations because after a primitive is clipped sometimes it is either broken up into more than one primitive or completely culled.


*PSInvocations*  
Type: UINT64

Specifies the number of pixel shader invocations.


*HSInvocations*  
Type: UINT64

Specifies the number of hull shader invocations.


*DSInvocations*  
Type: UINT64

Specifies the number of domain shader invocations.


*CSInvocations*  
Type: UINT64

Specifies the number of compute shader invocations.


## Remarks

Use this structure with [D3D12_QUERY_HEAP_TYPE](../../d3d12_x/enums/d3d12_query_heap_type.md) and [CreateQueryHeap](../interfaces/id3d12device/methods/id3d12device_createqueryheap_public.md).

## Requirements

**Header:** d3d12_xs.h or d3d12_x.h  
**Library:** d3d12_xs.lib or d3d12_x.lib  
**Supported Platforms**: Xbox Series consoles and Xbox One family

## See Also

[Core Structures](https://learn.microsoft.com/windows/desktop/direct3d12/direct3d-12-structures)
