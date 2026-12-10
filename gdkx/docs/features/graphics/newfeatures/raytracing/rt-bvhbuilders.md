---
author: nicom1
title: "XDXR BVH Builders"
description: "Describes the BVH builder systems included in XDXR."
kindex:
- XDXR, BVH Builders
- XDXR, TAPU
- XDXR, Offline BVH
ms.author: nicomay
ms.topic: article
edited: 05/13/2024
ms.date: '08/01/2022'
permissioned-type: private
---

# BVH Builders  

XDXR currently utilizes the LBVH algorithm followed by treelet reconstruction for runtime BVH builds, and the Embree BVH builder for offline BVH builds.

## Offline Builder

XDXR allows BVHs to be built offline, optionally compressed, and loaded from disk at runtime. This can produce higher-quality BVHs for better traversal performance, and requires far less GPU-time compared to the runtime builder. The offline BVH builder currently supports only BLAS builds, including updatable BLASes as well as static-BLASes. A typical game is expected to build most BLASes offline, and perform only TLAS builds and BLAS updates during a frame at runtime.  

The offline builder can perform triangle-splitting to avoid the costs of long, thin, angled triangles which may have bounding boxes significantly larger than their surface area. Additionally, it can perform better "quadification" of triangles in leaf nodes, see the "Quads" section below.  

See the [OfflineRT](gdk-samples-list.md#graphics) sample for information on building BVHs offline, as well as serialization, deserialization, and compression of offline BVHs. Additionally, see the [XDXR BVH Compression](./rt-compression.md) page for more details.

Note that offline-built BVHs are only valid for the GDK version they were built against. BVHs will require rebuilds after updating GDK versions.

## Batched Builds

XDXR supports "batched" BVH builds. Building or updating multiple BVHs in parallel can be 10x-25x faster than sequentially.  

See [BuildRaytracingAccelerationStructureBatched2X](/gaming/xbox-nda-docs/_content/gc/reference/graphics/d3d12_xs/interfaces/ID3D12GraphicsCommandList6/methods/id3d12graphicscommandlist6_buildraytracingaccelerationstructurebatched2x).  

Additionally, consider using async compute to overlap BVH builds with workloads such as shadows. It may be possible to offset the entire build cost, or enable additional build-quality options for faster traversal.

## FP16

The RDNA2 BVH intersection test supports two types of AABB nodes:  32-bit and 16-bit float varieties. FP16 box nodes can only be used when the AABB extents fall within the range representable by FP16.  

To enable more memory-saving opportunities, geometry may be rescaled by powers of two to fit in the range of FP16. This feature may be enabled with `D3D12_RAYTRACING_ACCELERATION_STRUCTURE_BUILD_FLAG_MINIMIZE_MEMORY`. Though FP16 boxes are smaller, they may degrade traversal performance as precision is reduced, causing AABBs to inflate. A box inflation heuristic is used to determine when the inflation is acceptable. To override the default heuristic, specify `D3D12XBOX_BUILD_RAYTRACING_ACCELERATION_STRUCTURE_PARAMS1:: FP16BoxInflationThreshold`. A value greater than `10.0f` will force all AABBs to use FP16 and reduce pessimistic BVH allocations. A value less than `1.0f` will force all AABBs to use FP32. This can also be effected by specifying `D3D12_RAYTRACING_ACCELERATION_STRUCTURE_BUILD_FLAG_PREFER_FAST_TRACE` and not `D3D12_RAYTRACING_ACCELERATION_STRUCTURE_BUILD_FLAG_MINIMIZE_MEMORY`.

## TAPU

XDXR shares the same performance best-practices and pitfalls as most other two-level (TLAS + BLAS) BVH builders. One common area of concern is large BLAS bounding boxes full of empty-space, or heavily intersecting other BLAS instances. If two instances have intersecting bounding boxes, it may be impossible for the traversal to determine the closest hit position without traversing through both instances. This is made even worse when more instances overlap, or the ray origin is inside the bounding boxes, in which case no sorting can be performed. Examples of particularly bad objects are things like dangling power-lines, which likely have very large bounding boxes compared to the volume of the original mesh, and are likely to cover large areas of the scene. Another example is when several small objects are combined into a single BLAS, the bounds will be extended to contain each mesh, but there will likely be large areas of empty space between them.  

Sometimes the most appropriate solution to these issues is to split or combine objects during the content-creation or editing phases. However, this may be difficult or impossible when adding raytracing effects to existing titles, or later in the game-creation pipeline.

To allow some degree of control here, XDXR implements the "TAPU" (TLAS-Pull-Up) option in our BVH builder. This allows a user to mark individual instances as requiring "pull-up" into this TLAS. By specifying either the `D3D12XBOX_RAYTRACING_INSTANCE_FLAG_TAPU4` or `D3D12XBOX_RAYTRACING_INSTANCE_FLAG_TAPU16` flags on an instance desc, the builder will "pull-up" either the first (TAPU4) or second (TAPU16) level of the BLAS hierarchy, directly into the TLAS. This effectively allows splitting a large BLAS instance into 4 or 16 nodes, which can be more effectively partitioned into the TLAS hierarchy, and remove areas of empty space.

For information about "Instance Splitting" or "Rebraiding", which is an automated version of TAPU, see [D3D12XBOX_BUILD_RAYTRACING_ACCELERATION_STRUCTURE_PARAMS3](/gaming/xbox-nda-docs/_content/gc/reference/graphics/d3d12_xs/structs/d3d12xbox_build_raytracing_acceleration_structure_params3).

In addition to specifying the TAPU flag, extra nodes must be allocated in the TLAS. A code example follows.

```cpp
D3D12_RAYTRACING_INSTANCE_DESC desc[3] = {};
// This example enables TAPU4 on every instance, this probably will not help performance, and will have a memory cost.
// You'll want a more targeted solution, such as marking up problematic instances manually by name,
// or enabling based on world-space-size or volume.
for (unsigned i=0; i < _countof(desc); ++i)
{
    desc[i].AccelerationStructure = blas->GetGPUVirtualAddress();
    // Use TAPU16 to break up the object by a further level.
    desc[i].Flags = D3D12XBOX_RAYTRACING_INSTANCE_FLAG_TAPU4;
    desc[i].InstanceMask = 0xff;
    desc[i].InstanceContributionToHitGroupIndex = 0;
    desc[i].Transform[0][0] = desc[i].Transform[1][1] = desc[i].Transform[2][2] = 1.0f;
}

ComPtr<ID3D12Resource> pInstanceDescs;
UploadBuffer(desc, sizeof(desc), &pInstanceDescs);

// Set special options
struct
{
D3D12XBOX_BUILD_RAYTRACING_ACCELERATION_STRUCTURE_PARAMS1 params1;
D3D12XBOX_BUILD_RAYTRACING_ACCELERATION_STRUCTURE_PARAMS2 params2;
} options;
D3D12XboxMakeDefault_D3D12XBOX_BUILD_RAYTRACING_ACCELERATION_STRUCTURE_PARAMS1(&options.params1);
D3D12XboxMakeDefault_D3D12XBOX_BUILD_RAYTRACING_ACCELERATION_STRUCTURE_PARAMS2(&options.params2);

// Access via a batched build
D3D12XBOX_BUILD_RAYTRACING_ACCELERATION_STRUCTURE_BATCHED_DESC2 tlasBatchedBuild {};
tlasBatchedBuild.NumPostbuildInfoDescs = 0;
tlasBatchedBuild.pPostbuildInfoDescs = nullptr;
tlasBatchedBuild.ExtraOptions.SizeInBytes = sizeof(options);
tlasBatchedBuild.ExtraOptions.pXdxrStreamDesc = &options;

// Tell the builder that this is how many outputs slots it can rely on!
// This should be the total number of instance nodes in your build.
// E.G. instances without a TAPU flag take up 1 element, instances with TAPU4 take up 4 elements, and instances with TAPU16 take up 16 elements.
options.params2.NumberOfElementsAllocated = _countof(desc) * 4;

D3D12_BUILD_RAYTRACING_ACCELERATION_STRUCTURE_DESC buildDesc {};
D3D12_BUILD_RAYTRACING_ACCELERATION_STRUCTURE_INPUTS &topLevelInputs = buildDesc.Inputs;
topLevelInputs.DescsLayout = D3D12_ELEMENTS_LAYOUT_ARRAY;
topLevelInputs.Flags = D3D12_RAYTRACING_ACCELERATION_STRUCTURE_BUILD_FLAG_PREFER_FAST_TRACE;
// This is the number of instance descs, NOT multiplied by the TAPU factor.
topLevelInputs.NumDescs = _countof(desc); 
topLevelInputs.Type = D3D12_RAYTRACING_ACCELERATION_STRUCTURE_TYPE_TOP_LEVEL;
topLevelInputs.InstanceDescs = pInstanceDescs->GetGPUVirtualAddress();

// Get total size required including additional nodes for TAPU.
D3D12_RAYTRACING_ACCELERATION_STRUCTURE_PREBUILD_INFO topLevelPrebuildInfo;
m_pDxrDevice->GetRaytracingAccelerationStructurePrebuildInfoX(&topLevelInputs,
&tlasBatchedBuild.ExtraOptions,
&topLevelPrebuildInfo);

ComPtr<ID3D12Resource> pScratchResource;
ComPtr<ID3D12Resource> tlas;

AllocateRawUAVBuffer(topLevelPrebuildInfo.ScratchDataSizeInBytes, &pScratchResource);
auto tlasPointer = AllocateAccelerationStructureBuffer(topLevelPrebuildInfo.ResultDataMaxSizeInBytes, &tlas);

buildDesc.DestAccelerationStructureData = tlasPointer;
buildDesc.ScratchAccelerationStructureData = pScratchResource->GetGPUVirtualAddress();

// Make sure the number of incoming instances is clearly communicated!
tlasBatchedBuild.Desc = buildDesc;

// Build acceleration structure.
((ID3D12GraphicsCommandList6*)m_CommandList.Get())->BuildRaytracingAccelerationStructureBatched2X(1, &tlasBatchedBuild);
```

## Build Options and Flags

In addition to supporting the normal DXR builder flags such as `D3D12_RAYTRACING_ACCELERATION_STRUCTURE_BUILD_FLAG_PREFER_FAST_TRACE`, XDXR supports an API for specifying additional options to the BVH builders.

See [D3D12XBOX_BUILD_RAYTRACING_ACCELERATION_STRUCTURE_PARAMS1](/gaming/xbox-nda-docs/_content/gc/reference/graphics/d3d12_xs/structs/d3d12xbox_build_raytracing_acceleration_structure_params1), [D3D12XBOX_BUILD_RAYTRACING_ACCELERATION_STRUCTURE_PARAMS2](/gaming/xbox-nda-docs/_content/gc/reference/graphics/d3d12_xs/structs/d3d12xbox_build_raytracing_acceleration_structure_params2),
[D3D12XBOX_BUILD_RAYTRACING_ACCELERATION_STRUCTURE_PARAMS3](/gaming/xbox-nda-docs/_content/gc/reference/graphics/d3d12_xs/structs/d3d12xbox_build_raytracing_acceleration_structure_params3).

It may be valuable to trade off TLAS build-time for traversal performance, especially if TLAS build can be performed on async compute. See Example 1 in the Remarks section of [BuildRaytracingAccelerationStructureBatched2X](/gaming/xbox-nda-docs/_content/gc/reference/graphics/d3d12_xs/interfaces/ID3D12GraphicsCommandList6/methods/id3d12graphicscommandlist6_buildraytracingaccelerationstructurebatched2x) for a code sample of increasing the number of treelet iterations during the TLAS build. This can significantly improve traversal performance, at the cost of much longer TLAS build-times.

## Quads

XDXR BVH leaf-nodes contain up to two triangles. These triangles may have two separate bounding box AABB nodes, or they may be combined into a single bounding AABB and considered a "quad". Both the runtime and offline builders can generate quads by looking for neighboring triangles which share an edge and have a combined bounding box that is within an acceptable size inflation from each triangle's unique bounding box. Good "quadification" is desirable and improves memory usage and performance. The offline builder is able to produce more quads due to a larger search space for neighbors. The runtime builder can only pair the 1st and 2nd adjacent triangle in a tri-list, not the 2nd and 3rd.

The PIX BVH viewer described in [PIX BVH Viewer](../tools\tools-console\pix\gpu/pix-bvh-viewer.md) can display statistics about quads.

## k-DOP

When building a BLAS, it may improve traversal performance to construct a k-DOP. This is a trade off of memory for performance. The k-DOP acts as a lookup table to quickly construct conservative instance AABBs in world space. See the [k-DOP documentation](./rt-kdop.md) for more information.  

## BVH memory requirements

XDXR BVH memory requirements are higher than some PC vendors. Currently 120-140 bytes are required per-triangle when considering header, AABBs, Triangle Data, and Metadata. This is true of offline-built and post-compacted runtime-built BVHs, and unlikely to change significantly due to hardware node formats.  

To reduce the compacted memory size of BLASes built with the runtime builder, it is recommended that an index buffer be used and that it is optimized for "vertex cache reuse". This will order the triangles such that they consecutive triangles are more likely to share an edge. This facilitates quad formation, reducing both leaf count and internal node counts.  

To reduce size on disk, see [XDXR BVH Compression](./rt-compression.md). This can provide a **3.5x to 6.6x** reduction in disk size, and can be combined with ZLIB for further size reductions. This will not reduce in-memory size.  

## See also

[XDXR BVH Compression](./rt-compression.md)  
[D3D12XBOX_BUILD_RAYTRACING_ACCELERATION_STRUCTURE_PARAMS1](/gaming/xbox-nda-docs/_content/gc/reference/graphics/d3d12_xs/structs/d3d12xbox_build_raytracing_acceleration_structure_params1)  [D3D12XBOX_BUILD_RAYTRACING_ACCELERATION_STRUCTURE_PARAMS2](/gaming/xbox-nda-docs/_content/gc/reference/graphics/d3d12_xs/structs/d3d12xbox_build_raytracing_acceleration_structure_params2)  
[D3D12XBOX_BUILD_RAYTRACING_ACCELERATION_STRUCTURE_PARAMS3](/gaming/xbox-nda-docs/_content/gc/reference/graphics/d3d12_xs/structs/d3d12xbox_build_raytracing_acceleration_structure_params3)  
[BuildRaytracingAccelerationStructureBatched2X](/gaming/xbox-nda-docs/_content/gc/reference/graphics/d3d12_xs/interfaces/ID3D12GraphicsCommandList6/methods/id3d12graphicscommandlist6_buildraytracingaccelerationstructurebatched2x)  
[Raytracing (and DXR) overview](rt-overview.md)  


