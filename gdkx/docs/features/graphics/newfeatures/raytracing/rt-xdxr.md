---
author: sdgmiller
title: "XDXR (Xbox DXR)"
description: "Describes the implementation details about how DirectX Raytracing (DXR) is implemented on Xbox Series X&#124;S."
kindex:
- DXR, Implementation Details
- XDXR, Implementation Details
- Raytracing, Implementation Details
ms.author: adamile
ms.topic: article
edited: 02/21/2020
ms.date: '08/01/2022'
permissioned-type: private
---

# XDXR (Xbox DXR)

XDXR is the Xbox implementation of the DirectX Raytracing (DXR) API on Xbox Series X&#124;S. With the exception (as of November 2019) of callable shaders, XDXR represents a superset of the functionality that's provided by the DXR API on Windows PCs as of the Windows 10 November 2019 Update.

For this topic, we assume that you're familiar with DXR. We strongly recommend that you read the [DXR documentation](https://microsoft.github.io/DirectX-Specs/d3d/Raytracing.html) and the [Windows DXR Spec](../features\graphics/directx-specs.md).

## Differences from DXR on Windows

When creating a global root signature, an extra flag must be set on the root signature description: **D3D12XBOX_ROOT_SIGNATURE_FLAG_RAYTRACING**. This flag can't currently be set in a root signature that's specified in high-level shader language (HLSL) and must be set in code before the root signature is serialized.

XDXR does not fully support the DXR 1.1 RayQuery.TraceRayInline() functionality, however we provide a header file (XDXRStandaloneTraverse) that mimics the RayQuery API and should allow a very simple porting experience for most RayQuery code. Specific differences are noted in [XDXR Standalone Traverse](./rt-standalone.md).

XDXR does not currently support `RAY_FLAG_SKIP_TRIANGLES`, `RAY_FLAG_SKIP_PROCEDURAL_PRIMITIVES`, or the `D3D12_RAYTRACING_PIPELINE_FLAGS` system. This may be revised in the future. Currently, batched TLAS builds can be extremely fast on Xbox, and building separate TLASes in this case will provide better traversal performance than skipping over the nodes.

XDXR supports several extensions for querying state directly from the BVH or traversal without needing to use payload data for storage.

To use these extensions, forward-declare one or more of the following functions at the top of your raytracing shader.

```cpp
float XDXR_RayTCurrent();
float XDXR_RayTMin();â€‹

// Extension -- retrieve the hit triangle vertex positions.
// Outparams are unchanged if there is no hit.
// Returns false if there is no hit.
bool XDXR_GetHitTriangleVertexPositions(
    out float3 v0,
    out float3 v1,
    out float3 v2,
    uint instanceNodePtr,
    uint leafNodePtr);

// Extension -- retrieve the committed hit triangle vertex positions.
// Use this after traversal to get the final hit triangle.
// Outparams are unchanged if there is no hit.
// Returns false if there is no hit.
bool XDXR_GetCommittedHitTriangleVertexPositions(
    out float3 v0,
    out float3 v1,
    out float3 v2);

// Extension -- retrieve the pending hit triangle vertex positions.
// Use this inside an AHS to get the candidate triangle.
// Outparams are unchanged if there is no hit.
// Returns false if there is no hit.
bool XDXR_GetPendingHitTriangleVertexPositions(
    out float3 v0,
    out float3 v1,
    out float3 v2);
â€‹
uint XDXR_GetPendingBlasLeafNodePtr();
uint XDXR_GetPendingInstanceNodePtr();â€‹

â€‹uint XDXR_GetCommittedBlasLeafNodePtr();
uint XDXR_GetCommittedInstanceNodePtr();â€‹

// Extension -- set leaf node to immediately run closest hit shader on.
// Use `rayFlags = RAY_FLAG_FORCE_OPAQUE | RAY_FLAG_FORCE_NON_OPAQUE` to force "short-circuit" traversal, immediately hitting this node.
void XDXR_SetShortCircuitIntersectNodes(uint instanceNode, uint blasLeafNodePtr);

// Example
{
    float maxT = 1E9;â€‹

    RayDesc desc = { rayOrigin, minT, rayDir, maxT };â€‹
    TraceRay(TLAS, flags, â€¦, myRay, payload);â€‹

    // No payload or Closest-Hit Shader required!â€‹
    bool inShadow = XDXR_RayTCurrent() < 1E9;â€‹

    // No need to fetch from your own vertex buffer.
    // Can use XDXR_GetPendingHitTriangleVertexPositions in AHS tooâ€‹.
    float3 v0, v1, v2;â€‹
    XDXR_GetCommittedHitTriangleVertexPositions(v0, v1, v2);

    // Perform shading logic.
    â€¦
}
```

## Design of XDXR

At a high level, the implementation of XDXR can be thought of as being split into two parts: a Traversal Core and the "Scheduler."

### Traversal Cores

A Traversal Core is the bounding volume hierarchy (BVH) traversal implementation of XDXR. Its responsibility is for handling traversal and high-level decisions such as which shaders (for example, closest-hit and any-hit) to call. It doesn't deal with the actual mechanics of calling the shader. That's the responsibility of the Scheduler.

XDXR uses a BVH4 representation to store its acceleration structures. While other formats of BVH could have been chosen, this format matches the one for which Xbox Series X&#124;S has custom hardware for performing ray/axis-aligned bounding box (AABB) intersection testing. For more details, see [Raytracing hardware design](./rt-hardware-design.md).

### Traversal

XDXR doesn't currently implement any form of ray repacking, sorting, or reordering. From the moment a ray generation shader is invoked, any thread that isn't actively tracing a ray is an "inactive lane" in the wave and is wasting opportunities to do useful work. Conceptually, a ray is spawned on a given thread. Any subsequent invocations of any shaders or recursive rays live on that same thread. If a ray generation shader spawns two rays on lane 0 and no rays on all other lanes in a wave, thread 0 must sequentially complete its two rays while all other threads remain inactive.

XDXR currently exposes two algorithms for BVH traversal. The default algorithm is called "Divergent" traversal and is the most generic solution, good for divergent workloads such as glossy reflections. For `TraceRayInline()` the equivalent header is `XDXRStandaloneTraverseShortStack.hlsli`. For highly coherent workloads, like shadow rays, or non-glossy reflections, the June 2022 GDK provides a new "Hybrid" traversal algorithm. This algorithm performs the TLAS traversal using scalar branching, only diverging when entering a BLAS. Hybrid traversal may provide significantly improved performance on some content and raytracing workloads.

To enable "Hybrid" traversal, add `XBOX_RAY_FLAG_COHERENT_RAYS_HINT` to your DXR 1.0 `TraceRay()` ray-flags. Ray-flags and TLAS pointer must be uniform to enable this traversal type. For `TraceRayInline()` the equivalent header is `XDXRStandaloneTraverseHT.hlsli`.  


### Scheduler

The Scheduler has the responsibility of driving the DXR "main loop." The design of DXR is such that support for function calls by pointer (also known as *indirect calls*) are required&mdash;a concept not typically associated with GPU architectures. In the future, the ability to make function calls outside the DXR/XDXR will be exposed for more general use.

When considering how to best use XDXR, it's important to consider the performance impact of relying too heavily on making repeated function calls. Calls to TraceRay and other DXR shaders necessitate saving and reloading the register state of each thread before jumping to a new piece of code. Saving the state of each thread/ray into memory and reloading them again later consumes a considerable amount of bandwidth each time that it occurs.

At higher resolutions, should each ray need to write and read its register state even once, this could end up consuming hundreds of megabytes of memory if not properly handled. The bandwidth requirements of saving/restoring ray-state very quickly dwarfs the cost of actually reading the BVH and associated material information such as textures. Total raytracing memory access must include reading the BVH, textures, indices, vertices, writing some unordered access view (UAV)-based output, and reading/writing ray state to facilitate function calls. It's for these reasons that we recommend avoiding recursion and any-hit shaders as much as possible.

### Shader compilation

Shader compilation to machine code happens on a per-collection basis. All functions that can be fully resolved are compiled to machine code and used by pointer inside the Scheduler. The Traversal Cores (traversal functions) are only compiled on demand based on the maximum attribute size and whether intersection shaders are present. This helps to keep memory size down, compilation speed up, and improves instruction cache utilization. 

Shader precompilation is possible, but precompiled raytracing shaders will only work with the matching version of the Scheduler and Traversal Cores. This is due to a specific function calling convention that XDXR is using, which is subject to change at any time. Our Xbox recommendation here is still under consideration.  


### DispatchRays

Considering the amount of memory required to run the XDXR Scheduler (in some cases, a kilobyte per ray!) and pretending for the moment that per-ray scratch size was the only occupancy limiting factor, then to maintain an occupancy of 1, we need to run approximately 3,584 lanes on Xbox Series X. At any time, we need to have several megabytes of scratch memory in use for each batch of rays.  

An obvious choice for using that memory is system scratch. Its utility is, however, limited on Xbox One&mdash;it needs a complete flush to reprogram the scratch size. Therefore, it isn't supported on Async Compute pipes. The Shader Processor Interpolator (SPI) doesn't support more than one view of scratch, so that's not going to work.  

As a result, DispatchRays uses multiple dispatches to process the entire set of rays. The driver uses a custom scratch buffer that rolls through the small DispatchRays dispatches. The available scratch size will govern the number of concurrent dispatches and therefore the raytracing performance. Regular fences are used to prevent dispatches from overwriting the custom scratch being used by other waves already in flight.  

[DispatchRaysX](/gaming/xbox-nda-docs/_content/gc/reference/graphics/d3d12_xs/interfaces/id3d12graphicscommandlist6/methods/id3d12graphicscommandlist6_dispatchraysx) allows specifying a custom scratch buffer. This is required when running raytracing workloads on async compute. Note that inline [XDXR Standalone Traversal](./rt-standalone.md) does not require scratch and as-such can be run on async compute as a normal compute shader without special handling.

## See also

[Raytracing (and DXR) overview](rt-overview.md)


