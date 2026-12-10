---
author: sdgmiller
title: "D3D12_RAYTRACING_PIPELINE_FLAGS (Xbox Series consoles)"
description: "Defines constants that specify configuration flags for a raytracing pipeline."
kindex: D3D12_RAYTRACING_PIPELINE_FLAGS
ms.author: xgdev
ms.topic: reference
edited: 00/00/0000
ms.ghast.git.hash: d3f9c3c32d73331b5f1479977942140bf8f5dafc
ms.ghast.git.reporelativepath: sdk-api-src/content/d3d12/ne-d3d12-d3d12_raytracing_pipeline_flags.md
ms.ghast.git.repourl: https://github.com/MicrosoftDocs/sdk-api.git
ms.ghast.translator.version: 1
permissioned-type: secret
---

# D3D12_RAYTRACING_PIPELINE_FLAGS (Xbox Series consoles)  


Defines constants that specify configuration flags for a raytracing pipeline.



## Syntax

```cpp
typedef enum D3D12_RAYTRACING_PIPELINE_FLAGS
{
    D3D12_RAYTRACING_PIPELINE_FLAG_NONE = 0,
    D3D12_RAYTRACING_PIPELINE_FLAG_SKIP_TRIANGLES = 256,
    D3D12_RAYTRACING_PIPELINE_FLAG_SKIP_PROCEDURAL_PRIMITIVES = 512
} D3D12_RAYTRACING_PIPELINE_FLAGS
```

## Constants

| Constant | Description |
| --- | --- |
| D3D12_RAYTRACING_PIPELINE_FLAG_NONE | Specifies no option.  |
| D3D12_RAYTRACING_PIPELINE_FLAG_SKIP_TRIANGLES | Specifies that for any **TraceRay** call within this raytracing pipeline, the [RAY_FLAG_SKIP_TRIANGLES](../../d3d12_xs/enums/d3d12_ray_flags.md) ray flag should be added in. The resulting combination of ray flags must be valid. The presence of this flag in a raytracing pipeline config doesn't show up in a **RayFlags** call from a shader. Implementations might be able to optimize pipelines knowing that a particular primitive type need not be considered.  |
| D3D12_RAYTRACING_PIPELINE_FLAG_SKIP_PROCEDURAL_PRIMITIVES | Specifies that for any **TraceRay** call within this raytracing pipeline, the [RAY_FLAG_SKIP_PROCEDURAL_PRIMITIVES](../../d3d12_xs/enums/d3d12_ray_flags.md) ray flag should be added in.  |

## Remarks

## Requirements

**Header:** d3d12_xs.h  
**Library:** d3d12_xs.lib  
**Supported Platforms**: Xbox Series consoles

## See Also
