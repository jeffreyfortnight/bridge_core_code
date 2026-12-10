---
author: sdgmiller
title: "D3D12_RAYTRACING_PIPELINE_CONFIG (Xbox Series consoles)"
description: "A state subobject that represents a raytracing pipeline configuration."
kindex: D3D12_RAYTRACING_PIPELINE_CONFIG
ms.author: xgdev
ms.topic: reference
edited: 00/00/0000
ms.ghast.git.hash: a270707ca29a74eab004e3b97c88eae52ddc209e
ms.ghast.git.reporelativepath: sdk-api-src/content/d3d12/ns-d3d12-d3d12_raytracing_pipeline_config.md
ms.ghast.git.repourl: https://github.com/MicrosoftDocs/sdk-api.git
ms.ghast.translator.version: 1
permissioned-type: secret
---

# D3D12_RAYTRACING_PIPELINE_CONFIG (Xbox Series consoles)  


A state subobject that represents a raytracing pipeline configuration.



## Syntax

```cpp
typedef struct D3D12_RAYTRACING_PIPELINE_CONFIG
{
    UINT MaxTraceRecursionDepth;
} D3D12_RAYTRACING_PIPELINE_CONFIG
```

### Members
*MaxTraceRecursionDepth*  
Type: UINT

Limit on ray recursion for the raytracing pipeline. It must be in the range of 0 to 31. Below the maximum recursion depth, shader invocations such as closest hit or miss shaders can call **TraceRay** any number of times. At the maximum recursion depth, **TraceRay** calls result in the device going into removed state.


## Remarks

A raytracing pipeline needs one raytracing pipeline configuration. If multiple pipeline configurations are present, then they must all match in content. But there's no benefit to such duplication. For example, defining it once per collection doesn't help drivers do early shader compilation before a raytracing pipeline is created. This is unlike [D3D12_RAYTRACING_SHADER_CONFIG](./d3d12_raytracing_shader_config_public.md), which *does* benefit from duplication per collection.

## Requirements

**Header:** d3d12_xs.h  
**Library:** d3d12_xs.lib  
**Supported Platforms**: Xbox Series consoles

## See Also

