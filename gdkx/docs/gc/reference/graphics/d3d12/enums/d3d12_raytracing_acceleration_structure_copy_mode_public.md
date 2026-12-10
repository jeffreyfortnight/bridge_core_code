---
author: sdgmiller
title: "D3D12_RAYTRACING_ACCELERATION_STRUCTURE_COPY_MODE"
description: "Specifies the type of copy operation performed when calling CopyRaytracingAccelerationStructure."
kindex: D3D12_RAYTRACING_ACCELERATION_STRUCTURE_COPY_MODE
ms.author: xgdev
ms.topic: reference
edited: 00/00/0000
ms.ghast.git.hash: d3f9c3c32d73331b5f1479977942140bf8f5dafc
ms.ghast.git.reporelativepath: sdk-api-src/content/d3d12/ne-d3d12-d3d12_raytracing_acceleration_structure_copy_mode.md
ms.ghast.git.repourl: https://github.com/MicrosoftDocs/sdk-api.git
ms.ghast.translator.version: 1
permissioned-type: secret
---

# D3D12_RAYTRACING_ACCELERATION_STRUCTURE_COPY_MODE


Specifies the type of copy operation performed when calling [CopyRaytracingAccelerationStructure](../interfaces/id3d12graphicscommandlist4/methods/id3d12graphicscommandlist4_copyraytracingaccelerationstructure_public.md).



## Syntax

```cpp
typedef enum D3D12_RAYTRACING_ACCELERATION_STRUCTURE_COPY_MODE    
{  
    D3D12_RAYTRACING_ACCELERATION_STRUCTURE_COPY_MODE_CLONE = 0x0,
    D3D12_RAYTRACING_ACCELERATION_STRUCTURE_COPY_MODE_COMPACT = 0x1,
    D3D12_RAYTRACING_ACCELERATION_STRUCTURE_COPY_MODE_VISUALIZATION_DECODE_FOR_TOOLS = 0x2,
    D3D12_RAYTRACING_ACCELERATION_STRUCTURE_COPY_MODE_SERIALIZE = 0x3,
    D3D12_RAYTRACING_ACCELERATION_STRUCTURE_COPY_MODE_DESERIALIZE = 0x4,

    // The following are deprecated and to be removed in June 2024
    D3D12XBOX_RAYTRACING_ACCELERATION_STRUCTURE_COPY_MODE_SERIALIZE_AND_COMPRESS = 0x80000005,
    D3D12XBOX_RAYTRACING_ACCELERATION_STRUCTURE_COPY_MODE_SERIALIZE_AND_COMPRESS_FOR_GPU = 0x80000006,
} D3D12_RAYTRACING_ACCELERATION_STRUCTURE_COPY_MODE  
```

## Constants

| Constant | Description |
| --- | --- |
| D3D12_RAYTRACING_ACCELERATION_STRUCTURE_COPY_MODE_CLONE | Copy an acceleration structure while fixing any self-referential pointers that may be present so that the destination is a self-contained copy of the source.  Any external pointers to other acceleration structures remain unchanged from source to destination in the copy.  The size of the destination is identical to the size of the source. <br/> **IMPORTANT** The source memory must be in state [**D3D12_RESOURCE_STATE_RAYTRACING_ACCELERATION_STRUCTURE**](../../d3d12_x/enums/d3d12_resource_states.md). The destination memory must be in state [**D3D12_RESOURCE_STATE_RAYTRACING_ACCELERATION_STRUCTURE**](../../d3d12_x/enums/d3d12_resource_states.md).  |
| D3D12_RAYTRACING_ACCELERATION_STRUCTURE_COPY_MODE_COMPACT | Produces a functionally equivalent acceleration structure to source in the destination, similar to the clone mode, but also fits the destination into a potentially smaller, and certainly not larger, memory footprint.  The size required for the destination can be retrieved beforehand from [EmitRaytracingAccelerationStructurePostbuildInfo](../interfaces/id3d12graphicscommandlist4/methods/id3d12graphicscommandlist4_emitraytracingaccelerationstructurepostbuildinfo_public.md).  This mode is only valid if the source acceleration structure was originally built with the [D3D12_RAYTRACING_ACCELERATION_STRUCTURE_BUILD_FLAG_ALLOW_COMPACTION](./d3d12_raytracing_acceleration_structure_build_flags_public.md)  flag, otherwise results are undefined.  Compacting geometry requires the entire acceleration structure to be constructed, which is why you must first build and then compact the structure.  <br/> **IMPORTANT** The source memory must be in state [**D3D12_RESOURCE_STATE_RAYTRACING_ACCELERATION_STRUCTURE**](../../d3d12_x/enums/d3d12_resource_states.md). The destination memory must be in state [**D3D12_RESOURCE_STATE_RAYTRACING_ACCELERATION_STRUCTURE**](../../d3d12_x/enums/d3d12_resource_states.md).  |
| D3D12_RAYTRACING_ACCELERATION_STRUCTURE_COPY_MODE_VISUALIZATION_DECODE_FOR_TOOLS | The destination is takes  the layout described in [D3D12_BUILD_RAYTRACING_ACCELERATION_STRUCTURE_TOOLS_VISUALIZATION_HEADER](../structs/d3d12_build_raytracing_acceleration_structure_tools_visualization_header_public.md).  The size required for the destination can be retrieved beforehand from [EmitRaytracingAccelerationStructurePostbuildInfo](../interfaces/id3d12graphicscommandlist4/methods/id3d12graphicscommandlist4_emitraytracingaccelerationstructurepostbuildinfo_public.md).  This mode is only intended for tools such as PIX, though nothing stops any app from using it.  The output is essentially the inverse of an acceleration structure build.  This overall structure with is sufficient for tools/PIX to be able to give the application some visual sense of the acceleration structure the driver made out of the app's input.  Visualization can help reveal driver bugs in acceleration structures if what is shown grossly mismatches the data the application used to create the acceleration structure, beyond allowed tolerances.  For top-level acceleration structures, the output includes a set of instance descriptions that are identical to the data used in the original build and in the same order.  For bottom-level acceleration structures, the output includes a set of geometry descriptions roughly matching the data used in the original build.  The output is only a rough match for the original in part because of the tolerances allowed in the specification for acceleration structures and in part due to the inherent complexity of reporting exactly the same structure as is conceptually encoded.  For example. axis-aligned bounding boxes (AABBs) returned for procedural primitives could be more conservative (larger) in volume and even different in number than what is actually in the acceleration structure representation.  Geometries, each with its own geometry description, appear in the same order as in the original acceleration, as shader table indexing calculations depend on this.   <br/> **IMPORTANT** The source memory must be in state [**D3D12_RESOURCE_STATE_RAYTRACING_ACCELERATION_STRUCTURE**](../../d3d12_x/enums/d3d12_resource_states.md). The destination memory must be in state [**D3D12_RESOURCE_STATE_UNORDERED_ACCESS**](../../d3d12_x/enums/d3d12_resource_states.md).  This mode is only permitted when developer mode is enabled in the OS.  |
| D3D12_RAYTRACING_ACCELERATION_STRUCTURE_COPY_MODE_SERIALIZE | Destination takes the layout and size described in the documentation for [D3D12_RAYTRACING_ACCELERATION_STRUCTURE_POSTBUILD_INFO_SERIALIZATION_DESC](../structs/d3d12_raytracing_acceleration_structure_postbuild_info_serialization_desc_public.md), itself a structure generated with a call to [EmitRaytracingAccelerationStructurePostbuildInfo](../interfaces/id3d12graphicscommandlist4/methods/id3d12graphicscommandlist4_emitraytracingaccelerationstructurepostbuildinfo_public.md).  This mode serializes an acceleration structure so that an app or tools can store it to a file for later reuse, typically on a different device instance, via deserialization.  When serializing a top-level acceleration structure, the bottom-level acceleration structures it refers to do not have to still be present or intact in memory.  Likewise, bottom-level acceleration structures can be serialized independent of whether any top-level acceleration structures are pointing to them.  In other words, the order of serialization of acceleration structures doesn't matter.  <br/> **IMPORTANT** The source memory must be in state [**D3D12_RESOURCE_STATE_RAYTRACING_ACCELERATION_STRUCTURE**](../../d3d12_x/enums/d3d12_resource_states.md). The destination memory must be in state [**D3D12_RESOURCE_STATE_UNORDERED_ACCESS**](../../d3d12_x/enums/d3d12_resource_states.md).  |
| D3D12_RAYTRACING_ACCELERATION_STRUCTURE_COPY_MODE_DESERIALIZE | The source must be a serialized acceleration structure, with any pointers, directly after the header, fixed to point to their new locations. For more information, see  [D3D12_RAYTRACING_ACCELERATION_STRUCTURE_POSTBUILD_INFO_SERIALIZATION_DESC](../structs/d3d12_raytracing_acceleration_structure_postbuild_info_serialization_desc_public.md).  The destination gets an acceleration structure that is functionally equivalent to the acceleration structure that was originally serialized.  It does not matter what order top-level and bottom-level acceleration structures are deserialized, as long as by the time a top-level acceleration structure is used for raytracing or acceleration structure updates the bottom-level acceleration structures it references are present.  Deserialization can only be performed on the same device and driver version on which the data was serialized. Otherwise, the results are undefined.  This mode is only intended for tools such as PIX, though nothing stops any app from using it, but this mode is only permitted when developer mode is enabled in the OS.   This copy operation is not intended to be used for caching acceleration structures, because running a full acceleration structure build is likely to be faster than loading one from disk.   <br/> **IMPORTANT** The source memory must be in state [**D3D12_RESOURCE_STATE_NON_PIXEL_SHADER_RESOURCE**](../../d3d12_x/enums/d3d12_resource_states.md). > The destination memory must be in state [**D3D12_RESOURCE_STATE_RAYTRACING_ACCELERATION_STRUCTURE**](../../d3d12_x/enums/d3d12_resource_states.md). |
| D3D12XBOX_RAYTRACING_ACCELERATION_STRUCTURE_COPY_MODE_SERIALIZE_AND_COMPRESS | **NOTE: This flag is deprecated and will be removed in the June 2024 GDK** <br> Copy an acceleration structure and compress it for use with XG's CPU-based BVH decompressor, DecompressBVH(). This compression is intended for use with offline-built BVHs. |
| D3D12XBOX_RAYTRACING_ACCELERATION_STRUCTURE_COPY_MODE_SERIALIZE_AND_COMPRESS_FOR_GPU | **NOTE: This flag is deprecated and will be removed in the June 2024 GDK** <br> Copy an acceleration structure and compress it for use with XG's GPU-based BVH decompressor, DecompressBVH_BatchedGPU(). This compression is intended for use with offline-built BVHs. |

## Requirements

**Header:** d3d12_xs.h
**Library:** d3d12_xs.lib
**Supported Platforms**: Xbox Series consoles


