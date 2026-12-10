---
author: sdgmiller
title: "D3D12_RAYTRACING_GEOMETRY_FLAGS (Xbox Series consoles)"
description: "Specifies flags for raytracing geometry in a D3D12_RAYTRACING_GEOMETRY_DESC structure."
kindex: D3D12_RAYTRACING_GEOMETRY_FLAGS
ms.author: xgdev
ms.topic: reference
edited: 00/00/0000
ms.ghast.git.hash: d3f9c3c32d73331b5f1479977942140bf8f5dafc
ms.ghast.git.reporelativepath: sdk-api-src/content/d3d12/ne-d3d12-d3d12_raytracing_geometry_flags.md
ms.ghast.git.repourl: https://github.com/MicrosoftDocs/sdk-api.git
ms.ghast.translator.version: 1
permissioned-type: secret
---

# D3D12_RAYTRACING_GEOMETRY_FLAGS (Xbox Series consoles)  


Specifies flags for raytracing geometry in a [D3D12_RAYTRACING_GEOMETRY_DESC](../structs/d3d12_raytracing_geometry_desc_public.md) structure.



## Syntax

```cpp
typedef enum D3D12_RAYTRACING_GEOMETRY_FLAGS
{
    D3D12_RAYTRACING_GEOMETRY_FLAG_NONE = 0,
    D3D12_RAYTRACING_GEOMETRY_FLAG_OPAQUE = 1,
    D3D12_RAYTRACING_GEOMETRY_FLAG_NO_DUPLICATE_ANYHIT_INVOCATION = 2
} D3D12_RAYTRACING_GEOMETRY_FLAGS
```

## Constants

| Constant | Description |
| --- | --- |
| D3D12_RAYTRACING_GEOMETRY_FLAG_NONE | No options specified.  |
| D3D12_RAYTRACING_GEOMETRY_FLAG_OPAQUE | When rays encounter this geometry, the geometry acts as if no any hit shader is present.  It is recommended that apps use this flag liberally, as it can enable important ray-processing optimizations.  Note that this behavior can be overridden on a per-instance basis with [D3D12_RAYTRACING_INSTANCE_FLAGS](./d3d12_raytracing_instance_flags_public.md) and on a per-ray basis using ray flags in <b>TraceRay</b>.  |
| D3D12_RAYTRACING_GEOMETRY_FLAG_NO_DUPLICATE_ANYHIT_INVOCATION | By default, the system is free to trigger an any hit shader more than once for a given ray-primitive intersection. This flexibility helps improve the traversal efficiency of acceleration structures in certain cases.  For instance, if the acceleration structure is implemented internally with bounding volumes, the implementation may find it beneficial to store relatively long triangles in multiple bounding boxes rather than a larger single box. However, some application use cases require that intersections be reported to the any hit shader at most once. This flag enables that guarantee for the given geometry, potentially with some performance impact.  This flag applies to all geometry types. |

## Requirements

**Header:** d3d12_xs.h  
**Library:** d3d12_xs.lib  
**Supported Platforms**: Xbox Series consoles

