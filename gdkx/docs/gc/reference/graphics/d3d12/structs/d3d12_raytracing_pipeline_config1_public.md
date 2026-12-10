---
author: sdgmiller
title: "D3D12_RAYTRACING_PIPELINE_CONFIG1 (Xbox Series consoles)"
description: "A state subobject that represents a raytracing pipeline configuration, with flags."
kindex: D3D12_RAYTRACING_PIPELINE_CONFIG1
ms.author: xgdev
ms.topic: reference
edited: 00/00/0000
ms.ghast.git.hash: 8f2547f96c61b4c1950a8bcfe2bc98739dc6f3b3
ms.ghast.git.reporelativepath: sdk-api-src/content/d3d12/ns-d3d12-d3d12_raytracing_pipeline_config1.md
ms.ghast.git.repourl: https://github.com/MicrosoftDocs/sdk-api.git
ms.ghast.translator.version: 1
permissioned-type: secret
---

# D3D12_RAYTRACING_PIPELINE_CONFIG1 (Xbox Series consoles)  


A state subobject that represents a raytracing pipeline configuration, with flags.

**D3D12_RAYTRACING_PIPELINE_CONFIG1** requires Tier 1.1 raytracing support (see [D3D12_RAYTRACING_TIER](../enums/d3d12_raytracing_tier_public.md)).



## Syntax

```cpp
typedef struct D3D12_RAYTRACING_PIPELINE_CONFIG1
{
    UINT MaxTraceRecursionDepth;
    D3D12_RAYTRACING_PIPELINE_FLAGS Flags;
} D3D12_RAYTRACING_PIPELINE_CONFIG1
```

### Members
*MaxTraceRecursionDepth*  
Type: UINT

Limit on ray recursion for the raytracing pipeline. It must be in the range of 0 to 31. Below the maximum recursion depth, shader invocations such as closest hit or miss shaders can call **TraceRay** any number of times. At the maximum recursion depth, **TraceRay** calls result in the device going into removed state.


*Flags*  
Type: D3D12_RAYTRACING_PIPELINE_FLAGS

Configuration flags for the raytracing pipeline.


## Remarks

A raytracing pipeline needs one raytracing pipeline configuration. If multiple pipeline configurations are present, then they must all match in content. But there's no benefit to such duplication. For example, defining it once per collection doesn't help drivers do early shader compilation before a raytracing pipeline is created. This is unlike [D3D12_RAYTRACING_SHADER_CONFIG](./d3d12_raytracing_shader_config_public.md), which *does* benefit from duplication per collection.

## Requirements

**Header:** d3d12_xs.h  
**Library:** d3d12_xs.lib  
**Supported Platforms**: Xbox Series consoles

## See Also

