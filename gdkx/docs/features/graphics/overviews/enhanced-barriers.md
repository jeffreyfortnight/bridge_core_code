---
title: "D3D12 Enhanced Barriers"
description: "Explains the implementation of Enhanced Barriers for Xbox Series X&#124;S, and provide examples and best practices."
kindex:
- GPU, Enhanced Barriers
- GPU, Barriers
- GPU, Synchronization
- GPU, Hardware
- GPU, Cache
ms.author: josrosen/magagiu
ms.topic: article
ms.date: 02/16/2023
permissioned-type: private
---

# D3D12 Enhanced Barriers

This document aims to explain the implementation of Enhanced Barriers for Xbox Series X&#124;S and provide in-depth examples of how to best take advantage of them. This feature is not supported on Durango.

## List of Contents

1.  [Introduction](#introduction)

2.  [GPU synchronization on Xbox Series X&#124;S](#gpu-synchronization-on-scarlett)

3.  [Barriers in depth](#barriers-in-depth)

4.  [Setting things up](#setting-things-up)

5.  [Differences with the PC spec](#differences-with-the-pc-spec)

6.  [Enhanced Barrier examples](#enhanced-barrier-examples)

7.  [Compatibility with legacy Resource Barriers](#compatibility-with-legacy-resource-barriers)

8.  [Pix support and validation](#pix-support-and-validation)

<a id="introduction"></a>

## Introduction
----------------
*Enhanced Barriers* (EB) are a new set of D3D12 APIs designed to address some of the issues introduced by the legacy Resource Barrier's API (confusing concepts like resource state promotion and decay, design concerns with Aliasing Barriers, Excessive flush operations, etc), while also giving developers independent control over GPU work synchronization. They offer a more expressive barrier type than what was possible with legacy Resource Barriers.

Enhanced Barriers features include:

-   Reduce sync latency and excessive cache flushes.
-   No mysterious Promotion and Decay rules.
-   Fast, flexible resource aliasing.
-   Discard during barrier transition.
-   Concurrent read/write and self-copy.

A link to the Enhanced Barrier's DirectX Spec can be found [here](https://microsoft.github.io/DirectX-Specs/d3d/D3D12EnhancedBarriers.html).


<a id="gpu-synchronization-on-scarlett"></a>

## GPU synchronization on Xbox Series X&#124;S
----------------

Before proceeding with Enhanced Barriers, an introduction to synchronization on Xbox Series X&#124;S is needed. It is important to understand the concepts and mechanisms explained in that section, since they are the building blocks for Barriers.

[GPU Synchronization on Xbox Series X/S](./gpu-synchronization-scarlett.md) 

Now we can dive into Enhanced Barriers and explain how they work in more detail.


<a id="barriers-in-depth"></a>

## Barriers in depth
----------------

Enhanced Barriers introduces three useful concepts when deciding how to transition any given resource (or memory). These are **Sync**, **Access** and **Layout**. In a way, these replace the previous concept of **Resource State** used on Resource Barriers. They are not the same though, since it is always possible to express a resource state as a combination of Sync, Access, and Layout but it is not always possible to express a combination of Sync, Access, and Layout as a resource state. The new API is more expressive.

**Sync (Before-After)** is used to let the driver know which pipeline stage we need to wait for completion, and which engine should be blocked from running until we are done with the barrier operations.

-   The following table shows how some sync flags translate into requirements for stages to be drained or blocked (refer to the pipelining section). Something to note is that some Barrier sync flags refer to a broad stage (like copy), but internally, and based on the data provided by access and layout, are mapped to specific stages (copy source/copy destination) leading to more adequate drain/block requirements being generated. Also, the table below will look at the case for textures (for Buffer, some stages would differ).

| **Barrier Sync Flag**  |  **Stage(s) to be drained**  |  **Stage(s) to be blocked**    |
|-----------------------------|-------------------------|--------------|
| D3D12_BARRIER_SYNC_RENDER_TARGET |  Drain CB  |  BlockME |
| D3D12_BARRIER_SYNC_COMPUTE_SHADING |  Drain CS  |  BlockME |
| D3D12_BARRIER_SYNC_RAYTRACING |  Drain CS  |  BlockME |
| D3D12_BARRIER_SYNC_COPY (source) |  DrainCPDMA, DrainCS, DrainPS |  BlockME |
| D3D12_BARRIER_SYNC_COPY (destination) |  DrainCPDMA, DrainCS, DrainCB, DrainDB |  BlockME |
| D3D12_BARRIER_SYNC_DEPTH_STENCIL |  Drain DB  |  BlockME |
| D3D12XBOX_BARRIER_SYNC_EXECUTE_INDIRECT |  DrainME  |  BlockPFP, BlockCE  |

-   These requirements are later parsed and passed together with other primitives to the SyncBottomOfPipe/SyncTopOfPipe functions to determine the final synchronization actions (for example D3D12XBOX_SYNC_FLAG_PS_PARTIAL_FLUSH or D3D12XBOX_SYNC_FLAG_IDLE).
    These flags are not to be confused with the D3D12_BARRIER_SYNC flags, which are used for Enhanced Barrier calls.

-   These requirements are not aware of the mechanisms ultimately used to satisfy them, so they explicitly state which hardware piece needs draining/blocking. Later components might realize several drains can be accomplished by one EoP event, for example.

**Access (Before-After)** tells us which caches this resource might interact with before and after the barrier, which in turn translates into WB and invalidate requirements.

-   It's useful in the context of Barriers to know which resources maps to which caches. For instance, if we have an AccessBefore of D3D12_ACCESS_RENDER_TARGET and an access after of D3D12_ACCESS_SHADER_RESOURCE, we want to know what caches to invalidate and/or flush (if necessary). The following table shows some frequently used resource types and what memory they utilize.

-   Resource types won't be the only determining factor regarding which caches the resource uses. The type of operation (scalar vs vector) also matters, and this is something that the compiler decides. A fetch from a constant buffer for instance can go through the \$K-L2 path if it's a scalar operation (SMEM), vs the L0-L1-L2 if it's a vector operation (VMEM).

| **Access Name**  |  **Caches it uses** |  **Notes** |
|-----------------|----------------|-----------------------------------|
| Rendertarget  |  CB caches - L1, L2 |  |
| Depth/Stencil  |  DB caches - L1, L2 |  |
| ShaderResource  |  L0-L1, \$K, L2, LM |  |
| UnorderedAccess  |  L0-L1, \$K, L2, LM |  |
| ConstantBuffer  |  L0-L1, \$K, L2  |  Constant buffers are typically read via SMEM instructions, but if accessed via non uniform indices, the compiler will generate VMEM instructions.       |
| VertexBuffer  |  L0-L1, L2  |  Vertex buffers are read via VMEM instructions (through L0-L1-L2).  |
| IndexBuffer  |  L2  |  Index buffers are fetched from DRAM to L2 via the CPDMA triggered by the PFP.             |
| CopyDest  |  L0-L1, \$K, L2, LM, CB caches, DB caches |  |
| CopySource  |  L0-L1, \$K, L2, LM |  |
| Raytracing Acceleration Structure (read/write) |  L0-L1, \$K, L2  |  |

**Layout (before-after)** describes the memory layout of the resource. It will translate into whether resources will need to be decompressed/compressed in the barrier operation, as well as if metadata initialization is needed (for rendertargets and depthstencils). For instance, a DCC enabled rendertarget might need to perform a DCC-Eliminate when transitioned to SRV, thus undergoing a decompress.

-   Certain resource and barrier flags change the resulting requirements
    for compression/decompression:

    -   The driver keeps two tables that map the resource type to compress/decompress operations. One of these tables is for resources created with D3D12XBOX_RESOURCE_FLAG_FORCE_TEXTURE_COMPATIBILITY, while the other is for non-TC resources.

    -   EB introduces the D3D12_TEXTURE_BARRIER_FLAG_DISCARD that when passed as an argument to the Barrier method, forces metadata initialization. Before EB, this could be done with a clear operation performed before first-time use of the resource.

    -   Rendertargets and depthstencils have to be created with the D3D12_RESOURCE_FLAGS_ALLOW_RENDER_TARGET and D3D12_RESOURCE_FLAGS_ALLOW_DEPTH_STENCIL respectively for the correct allocations of metadata surfaces.

    -   If you want to use DCC, the resource needs to be created with the D3D12XBOX_RESOURCE_FLAG_ALLOW_DCC flag. DCC will imply decompress operations when transitioning from a write to a read state, but not when also creating the resource with the D3D12XBOX_RESOURCE_FLAG_FORCE_TEXTURE_COMPATIBILITY.

-   The following table, which maps layout flags with compression state flags, helps better understand how transitioning in and out can cause compressions/decompressions: For example, going from rendertarget (rt) to shader resource (sr) on non-TC resources needs a decompress, since rt has several compression flags while the sr is marked as *uncompressedAll*. But the same transition for a TC resource would not trigger a decompress, given sr having a superset of the rt compression state flags.

| **Layout Flag**           |  **Non-TC**        |  **TC**               |
|---------------------------|-------------------|----------------------|
| D3D12_BARRIER_LAYOUT_COMMON |  uncompressedAll  |  uncompressedAll |
| D3D12_BARRIER_LAYOUT_GENERIC_READ |  uncompressedAll  |  uncompressedAll |
| D3D12_BARRIER_LAYOUT_RENDER_TARGET  |  CompressedColor CompressedDcc ScatteredFmask IndirectColorClear | CompressedColor CompressedDcc ScatteredFmask IndirectColorClear |
| D3D12_BARRIER_LAYOUT_UNORDERED_ACCESS  | uncompressedAll | CompressedColor CompressedDepth CompressedStencil CompressedDcc ScatteredFmask |
| D3D12_BARRIER_LAYOUT_SHADER_RESOURCE  |  uncompressedAll  |  CompressedColor CompressedDcc ScatteredFmask CompressedDepth CompressedStencil |
| D3D12_BARRIER_LAYOUT_COPY_SOURCE  |  CompressedColor CompressedDcc  | CompressedColor CompressedDcc ScatteredFmask IndirectColorClear CompressedDepth CompressedStencil |
| D3D12_BARRIER_LAYOUT_COPY_DEST  |  CompressedColor CompressedDcc  | CompressedColor CompressedDepth CompressedStencil CompressedDcc ScatteredFmask IndirectColorClear  |

Defining before and after for **layout**, **access** and **sync** gives us great flexibility to do things we could not when using ResourceBarriers (except split barriers, more on that later), while also improving on the cases where Resource Barriers could result in unnecessary Partial Flushes (UAV barriers) and worst case, could lead to memory corruption (Aliasing barriers, when trying a decompress without being sure of the current layout of the memory). It also matches better with the way synchronization works on the GPU, thus giving more fine-grained control to the developer.

### The spec also defines three types of barriers:

-   Global Barriers:
    -   Applies to all memory. Definition does not take a resource pointer.
    -   No layout info passed as an argument.

-   Buffer Barriers
    -   As the name indicates, Buffer Barriers are used to transition buffer resources.
    -   No layout or subresources specified as parameters (since buffers do not use either).

-   Texture Barriers
    -   Transition for texture resources (rendertargets, depthstencils, srv textures, uav textures etc).
    -   Layout is required, so this barrier can trigger decompressions and compressions.
    -   Can specify a specific subresource or a range.
        -   For subresources, there are limitations in terms of decompression since we can't decompress only part of a resource.

Below is the D3D12 API definition for the three barrier types:

```cpp
struct D3D12_BUFFER_BARRIER 
{ 
    D3D12_BARRIER_SYNC SyncBefore; 
    D3D12_BARRIER_SYNC SyncAfter; 
    D3D12_BARRIER_ACCESS AccessBefore; 
    D3D12_BARRIER_ACCESS AccessAfter; 
    ID3D12Resource *pResource;     
    UINT64 Offset;  // Must be 0 
    UINT64 Size;    // UINT64_MAX or size in bytes 
};  
```
```cpp
struct D3D12 _GLOBAL_BARRIER 
{ 
    D3D12_BARRIER_SYNC SyncBefore; 
    D3D12_BARRIER_SYNC SyncAfter; 
    D3D12_BARRIER_ACCESS AccessBefore; 
    D3D12_BARRIER_ACCESS AccessAfter; 
}  
```
```cpp
struct D3D12_TEXTURE_BARRIER 
{ 
    D3D12_BARRIER_SYNC SyncBefore; 
    D3D12_BARRIER_SYNC SyncAfter; 
    D3D12_BARRIER_ACCESS AccessBefore; 
    D3D12_BARRIER_ACCESS AccessAfter; 
    D3D12_BARRIER_LAYOUT LayoutBefore; 
    D3D12_BARRIER_LAYOUT LayoutAfter; 
    ID3D12Resource *pResource; 
    D3D12_BARRIER_SUBRESOURCE_RANGE Subresources; 
    D3D12_TEXTURE_BARRIER_FLAGS Flags; 
};
```

-   **LayoutBefore, LayourAfter** memory layout before and after the barrier. Will determine what we will be compressing/decompressing. Only used by D3D12_TEXTURE_BARRIER.

-   **SyncBefore, SyncAfter** stage to wait until drained and stage to block before proceeding.

-   **AccessBefore, AccessAfter** Informs of which caches we will be transitioning out of using and which we'll be transitioning into using.

-   **Subresource range** -- Allows to define a range of subresources the barrier will transition. Only used by D3D12_TEXTURE_BARRIER.

-   **Resource** -- The owner of the memory we are transitioning. Used by D3D12_TEXTURE_BARRIER and D3D12_BUFFER_BARRIER.

-   **Texture Barrier flags** -- Values can be D3D12_TEXTURE_BARRIER_FLAG_NONE and D3D12_TEXTURE_BARRIER_FLAG_DISCARD. Only used by D3D12_TEXTURE_BARRIER.

    -   We use the discard flag when activating a resource, so its metadata is initialized correctly.

    -   Using this flag also allows batching resource initialization. Clears are allowed to overlap, and the barrier sync operations are bundled together.


<a id="setting-things-up"></a>

## Setting things up
----------------

To use enhanced barriers, you need the following:

-   March 2023 GDK or newer.
-   ID3D12GraphicsCommandList7: Needed to call the [Barrier](/windows/win32/api/d3d12/nf-d3d12-id3d12graphicscommandlist7-barrier) method. Takes a D3D12_BARRIER_GROUP struct and the group number.

(**Optional**) ID3D12Device10 gives access to the new resource creation definitions: **CreatePlacedResource2**, **CreateCommitedResource3** and **CreateReservedResource2**. These take a D3D12_BARRIER_LAYOUT as a param instead of the D3D12_RESOURCE_STATE.

-   As per the spec, interop between enhanced Barrier API\'s and legacy D3D12_RESOURCE_STATES is supported. However, subresources in any legacy state other than D3D12_RESOURCE_STATE_COMMON must be transitioned to D3D12_RESOURCE_STATE_COMMON before being referenced using an enhanced Barrier.

(**Optional**) ID3D12Device11 gives access to new extension APIS for resource creation: **CreatePlacedResourceX1** and **CreateComponentPlacedResourceX2**. These take a D3D12_BARRIER_LAYOUT as a param instead of the D3D12_RESOURCE_STATE.

**Testing with Legacy Resource Barriers**

We have a mechanism which can be used to turn off EB and go back to the previous implementation of Resource Barriers. If at any point developers come across a hang or see Barriers acting in unexpected ways (like taking more time than usual for a given transition, or generating the wrong synchronization/decompression flags), it might be worth to go back and check if the issue persists. 
The steps needed are:

-   Create an empty file in the Loose folder (deployment directory) and name it **D3D\_\_DisableLegacyResourceBarrierTranslation**.
-   Deploy the game and make sure the file got deployed into the console.
    -   **Note**, when running in this mode, the driver does not support mixing legacy barriers with enhanced barriers.

Developers are **highly** encouraged to reach out to us via the [Xbox Developer Forums](https://forums.xboxlive.com/) if they find any such issues with Enhanced Barriers.


<a id="differences-with-the-pc-spec"></a>

## Differences with the PC spec
----------------

1.  **On Xbox, the ExecuteCommandList boundary flush** is not issued, so there is no support of barrier-free access.
    -  This is due to performance, since a complete GPU flush is expensive.
    -  [Barrier-free access in spec](https://microsoft.github.io/DirectX-Specs/d3d/D3D12EnhancedBarriers.html#barrier-free-access)
2.  **Subresources**. PC tracks metadata on a subresource basis while we do not. This means that compression state per subresource cannot be tracked. Due to this, layout changes that involve compression or decompression will have different results if the resource range covers (or not) the whole resource.
    -  If a resource in a compressed layout has one or more (but not all) subresources transition into an uncompressed layout, the whole resource will be uncompressed.
    -  If a resource in an uncompressed layout has one or more (but not all) subresources transition into a compressed layout, the whole resource remains uncompressed.
    -  We do support independent compression states for depth/stencil, meaning that we can have compressed depth and uncompressed stencil or viceversa.
3.  **Split barriers** work, but they are not implemented as split barriers on the driver. Rather, they are converted to immediate barriers. We do this conversion because split barriers, as defined by D3D12, impose a per-resource memory tax and are needlessly inefficient on our hardware. However, the conversion to immediate barriers is not quite as efficient as it could be.
    -  This is due to the driver not receiving complete information regarding before and after sync. The conversion to immediate barrier happens on the near side of the barrier (the far side is ignored) and so the driver must be pessimistic and block both the CE and PFP which may make split barriers slower than natively immediate barriers.
    -  Also historically, very few people use the split barriers on legacy.
    -  One way to solve the per-resource memory tax in the future, might be to allow developers to provide this memory themselves.
    -  There are future plans to revisit the split barrier implementation.

Although not a difference, it is worth mentioning that **copies remain serialized** (spec mentions that with enhanced barriers, serialized copies might not be needed anymore). **Note**: Passing D3D12XBOX_CMDLIST_DRIVER_HINT_DONT_SYNC_ON_COPY as a command list hint allows for non-serialized clears and copies.
-   A recommendation is for users to implement their own texture copies on Compute Shaders. They will need to manage the dependencies of course, but it would allow for non-serialized, more efficient work.
    -   One reason texture copies managed by the driver can be less performant is that texture copies might use the CB/DB caches. This raises the need to do some extra WB plus invalidating of the CB and DB caches when transitioning in or out of copies for textures.


<a id="enhanced-barrier-examples"></a>

## Enhanced Barrier Examples
----------------

While automatic runtime performance improvements can be achieved through the driver's ability to translate Legacy Resource Barrier calls into Enhanced Barrier equivalents, further savings can be achieved using Enhanced Barriers directly. The expressiveness of the API provides opportunities for reducing synchronization latencies and eliminating unnecessary flushes. The following code examples show how to express legacy Resource Barrier calls with the Enhanced Barriers API to take advantage of these additional benefits.
- [Transition Resource Barriers](#transition-resource-barriers)
- [Unordered Access Resource Barriers](#unordered-access-resource-barriers)
- [Self-Copy](#self-copy)
- [Aliasing Resource Barriers](#aliasing-resource-barriers)

<a id="transition-resource-barriers"></a>

### **Transition Resource Barriers**

Memory resources in graphics applications are often accessed in different contexts---be it as render targets, shader resource views, vertex buffer views, or in other kinds of states. These motivate the frequent need for transition resource barriers to ensure correct synchronization and cache coherency. However, in some cases, transition resource barriers can introduce unnecessary performance slowdowns such as excessive pipeline flushing.

Consider the following legacy resource barrier code snippet that shows a resource's state transitioning from a shader resource view (SRV) to a render target view (RTV):

```cpp
auto barrier = CD3DX12_RESOURCE_BARRIER::Transition(renderTarget,
    D3D12_RESOURCE_STATE_NON_PIXEL_SHADER_RESOURCE,
    D3D12_RESOURCE_STATE_RENDER_TARGET);
commandList->ResourceBarrier(1, &barrier);
```

This example first draws into an RTV, transitions the resource into an SRV for compute shader use, and then transitions it back into an RTV for the next frame to perform the same usage pattern. Since there was no explicit way to describe how the resource was last accessed and what kind of GPU work needs to be synchronized, the driver needs to flush all pipeline stages where the resource could have had the D3D12_RESOURCE_STATE_NON_PIXEL_SHADER_RESOURCE state.

As seen in the PIX capture below, this transition causes the driver to expectedly invoke a compute shader partial flush to account for the last dispatch, but unnecessarily triggers a vertex shader partial flush. This resource was used in a prior draw call and a dispatch, and the driver does not know what state the resource was used in each case. It also does not know if the draws and dispatches have been completed at the point of barrier issuing. Thus, in prioritizing correct synchronization, it must assume all active non-pixel shader pipeline stages (vertex and compute) using the resource could be affected by the change in resource access type.

![Graphical user interface, application Description automatically generated](EnhancedBarriers_01.png)

The vertex shader partial flush costs 0 us since no other draws are executing currently, as seen in the PIX capture above. However, the resource barrier could take longer to complete if there were any prior vertex shader work from unrelated previous D3D events.

This can be avoided by additionally specifying the synchronization and layout states of the resource using the Enhanced Barrier API as indicated below by the highlighted arguments. The user can guarantee that no vertex shader work will be active during the time of the barrier call, and explicitly limit partial flushes to the compute shading stage, while only blocking work requesting to operate on an RTV.

```cpp
auto barrierSubresourceRange = CD3DX12_BARRIER_SUBRESOURCE_RANGE();

auto textureBarrier = CD3DX12_TEXTURE_BARRIER (
    D3D12_BARRIER_SYNC_COMPUTE_SHADING,
    D3D12_BARRIER_SYNC_RENDER_TARGET,
    D3D12_BARRIER_ACCESS_SHADER_RESOURCE,
    D3D12_BARRIER_ACCESS_RENDER_TARGET,
    D3D12_BARRIER_LAYOUT_SHADER_RESOURCE,
    D3D12_BARRIER_LAYOUT_RENDER_TARGET,
    renderTarget,
    barrierSubresourceRange
);

auto barrierGroup = CD3DX12_BARRIER_GROUP(1, &textureBarrier);
```

As shown below, the Enhanced Barrier now omits using a vertex shader partial flush. The Command Disassembly View and the Event Details View in PIX can also be used to view command packets and Barrier settings information respectively in more detail:

![Graphical user interface, text, application, email Description automatically generated](EnhancedBarriers_02.png)

![Graphical user interface, application, table Description automatically generated](EnhancedBarriers_03.png)

If the resource were a buffer instead of a 2D texture like in the previous case, and the buffer were to be used as streamed output instead of an RTV, a buffer barrier could be used similarly:

```cpp
auto bufferBarrier = CD3DX12_BUFFER_BARRIER (
    D3D12_BARRIER_SYNC_COMPUTE_SHADING,
    D3D12_BARRIER_SYNC_STREAM_OUTPUT,
    D3D12_BARRIER_ACCESS_SHADER_RESOURCE,
    D3D12_BARRIER_ACCESS_STREAM_OUTPUT,
    m_renderTarget.Get(),
    barrierSubresourceRange
);
```

<a id="unordered-access-resource-barriers"></a>

### **Unordered Access Resource Barriers**

Legacy Resource Barriers created for the purpose of synchronizing reads and writes to an unordered access view (UAV) also fall prey to superfluous GPU pipeline flushes for similar driver-related reasons that exist in legacy transition resource barriers. Consider a scenario where mip mapped textures are generated from a compute shader, all written into and read from a texture UAV, and the following unordered access resource barrier code is used to avoid hazards:

```cpp
auto barrier = CD3DX12_RESOURCE_BARRIER::UAV(texture0);
commandList->ResourceBarrier(1, &barrier);
```

Looking at the resulting hardware events generated in PIX, partial flushes are executed for the pixel shader, vertex shader, and compute shader stages. There are only compute work items dispatched until the barrier is run, so compute shader partial flushes are sufficient.

![Graphical user interface, application, table Description automatically generated](EnhancedBarriers_04.png)

The solution here, much like in the Transition Resource Barrier example, is to use a texture barrier where the synchronization states exclusively flush and block compute shader work. The following code modification causes the vertex and pixel shader partial flushes to vanish from the PIX capture.

```cpp
auto barrierSubresourceRange = CD3DX12_BARRIER_SUBRESOURCE_RANGE();

auto barrier = CD3DX12_TEXTURE_BARRIER (
    D3D12_BARRIER_SYNC_CLEAR_UNORDERED_ACCESS_VIEW,
    D3D12_BARRIER_SYNC_COMPUTE_SHADING,
    D3D12_BARRIER_ACCESS_UNORDERED_ACCESS
    D3D12_BARRIER_ACCESS_SHADER_RESOURCE,
    D3D12_BARRIER_LAYOUT_UNORDERED_ACCESS,
    D3D12_BARRIER_LAYOUT_SHADER_RESOURCE,
    texture0,
    barrierSubresourceRange
);

auto barrierGroup = CD3DX12_BARRIER_GROUP(1, &barrier);
```

![Graphical user interface, application, table Description automatically generated](EnhancedBarriers_05.png)


<a id="self-copy"></a>

### **Self-Copy**

Previously, a subresource could not be simultaneously written and read to since the legacy Resource Barrier design disallows read-only and write bits to be combined. This meant that moving data in a resource between two non-overlapping regions would require the creation of a temporary texture, more transition barriers to go between D3D12_RESOURCE_STATE_COPY_SOURCE and D3D12_RESOURCE_STATE_COPY_DEST, and more subresource copy operations. This is illustrated in the code example below of the work required to copy the top left quarter of a texture to its bottom right quarter.

```cpp
// Legacy resource barriers
{
    auto barrier = CD3DX12_RESOURCE_BARRIER::Transition(texture,
        D3D12_RESOURCE_STATE_UNORDERED_ACCESS,
        D3D12_RESOURCE_STATE_COPY_SOURCE
    );
    commandList->ResourceBarrier(1, &barrier);

    barrier = CD3DX12_RESOURCE_BARRIER::Transition(textureTmp,
        D3D12_RESOURCE_STATE_UNORDERED_ACCESS,
        D3D12_RESOURCE_STATE_COPY_DEST
    );
    commandList->ResourceBarrier(1, &barrier);
}

// Copy top left quarter to temp texture
{
    auto locationSrc = CD3DX12_TEXTURE_COPY_LOCATION(texture, 0);
    auto locationDst = CD3DX12_TEXTURE_COPY_LOCATION(textureTmp, 0);
    commandList->CopyTextureRegion(&locationDst, boxTopLeft.left,
        boxTopLeft.top, boxTopLeft.front, &locationSrc, &boxTopLeft);

    auto barrier = CD3DX12_RESOURCE_BARRIER::Transition(texture,
        D3D12_RESOURCE_STATE_COPY_SOURCE,
        D3D12_RESOURCE_STATE_COPY_DEST
    );
    commandList->ResourceBarrier(1, &barrier);

    barrier = CD3DX12_RESOURCE_BARRIER::Transition(textureTmp,
        D3D12_RESOURCE_STATE_COPY_DEST,
        D3D12_RESOURCE_STATE_COPY_SOURCE
    );
    commandList->ResourceBarrier(1, &barrier);
}

// Copy temp texture to bottom right quarter
{
    auto locationSrc = CD3DX12_TEXTURE_COPY_LOCATION(textureTmp, 0);
    auto locationDst = CD3DX12_TEXTURE_COPY_LOCATION(texture, 0);
    commandList->CopyTextureRegion(&locationDst, boxBottomRight.left,
        boxBottomRight.top, boxBottomRight.front, &locationSrc, &boxTopLeft);

    auto barrier = CD3DX12_RESOURCE_BARRIER::Transition(texture,
        D3D12_RESOURCE_STATE_COPY_DEST,
        D3D12_RESOURCE_STATE_UNORDERED_ACCESS
    );
    commandList->ResourceBarrier(1, &barrier);

    barrier = CD3DX12_RESOURCE_BARRIER::Transition(m_textureTmp.Get(),
        D3D12_RESOURCE_STATE_COPY_SOURCE,
        D3D12_RESOURCE_STATE_UNORDERED_ACCESS
    );
    commandList->ResourceBarrier(1, &barrier);
}
```

The enhanced barriers API now allows for self-copy, making the required code a lot easier to read and write while eliminating the need for an intermediate texture:

```cpp
// Self copy top left quarter to bottom right quarter
auto locationSrc = CD3DX12_TEXTURE_COPY_LOCATION(texture, 0);
auto locationDst = CD3DX12_TEXTURE_COPY_LOCATION(texture, 0);

commandList->CopyTextureRegion(&locationDst, boxBottomRight.left,
    boxBottomRight.top, boxBottomRight.front, &locationSrc, &boxTopLeft);
```

PIX's Events view can be used to visualize the difference in hardware events between the legacy Resource Barrier and Enhanced Barrier implementation of texture self-copying. Consider the following pair of screenshots from PIX captures, where the first contains only Legacy Resource Barriers and the second has Enhanced Barriers:

![Table Description automatically generated](EnhancedBarriers_06.png)

![Graphical user interface, text, application, email Description automatically generated](EnhancedBarriers_07.png)


<a id="aliasing-resource-barriers"></a>

### **Aliasing Resource Barriers**

As seen in the code below taken from the [public D3D12 MSDN documentation](/windows/win32/api/d3d12/ns-d3d12-d3d12_resource_aliasing_barrier), aliasing placed resources in the Legacy Resource Barrier API historically involved only specifying the two resources that shared heap memory. The Enhanced Barrier API can help avoid the necessity of blocking all GPU work and flushing all writes, while also providing explicit layout states to ensure the driver does not decompress uncompressed memory (refer to [this link](https://microsoft.github.io/DirectX-Specs/d3d/D3D12EnhancedBarriers.html#aliasing-barriers-are-very-expensive) for more information on the latter issue under "Aliasing Barriers Are Very Expensive").

```cpp
typedef struct D3D12_RESOURCE_ALIASING_BARRIER 
{
    ID3D12Resource *pResourceBefore;
    ID3D12Resource *pResourceAfter;
} D3D12_RESOURCE_ALIASING_BARRIER;
```

This code snippet demonstrates how texture barriers can be used to facilitate aliasing between two placed resources --pTex0 hosts data previously copied over from an upload heap, and pTex1 reuses that data to be copied back into another buffer.

```cpp
// Transition pTex0 to COPY_SOURCE
auto tex0Barrier = CD3DX12_TEXTURE_BARRIER (
    D3D12_BARRIER_SYNC_RENDER_TARGET,
    D3D12_BARRIER_SYNC_COPY,
    D3D12_BARRIER_ACCESS_RENDER_TARGET,
    D3D12_BARRIER_ACCESS_COPY_SOURCE,
    D3D12_BARRIER_LAYOUT_RENDER_TARGET,
    D3D12_BARRIER_LAYOUT_DIRECT_QUEUE_COPY_SOURCE,
    pTex0,
    CD3DX12_BARRIER_SUBRESOURCE_RANGE(0, 1, 0, 1)
);

// Barrier to affect an aliasing transition from pTex0 to
// pTex1 with a layout of COPY_SOURCE
auto tex1Barrier = CD3DX12_TEXTURE_BARRIER (
    D3D12_BARRIER_SYNC_RENDER_TARGET,
    D3D12_BARRIER_SYNC_COPY,
    D3D12_BARRIER_ACCESS_NO_ACCESS,
    D3D12_BARRIER_ACCESS_COPY_SOURCE,
    D3D12_BARRIER_LAYOUT_UNDEFINED,
    D3D12_BARRIER_LAYOUT_COPY_SOURCE,
    pTex1,
    CD3DX12_BARRIER_SUBRESOURCE_RANGE(0, 1, 0, 1)
);
```

<a id="compatibility-with-legacy-resource-barriers"></a>

## Compatibility with Legacy Resource Barriers
----------------

The previous barriers API (Resource Barriers) is still supported, but the driver **translates** them into Enhanced Barriers underneath. Several tests have been run on PIX captures to see the impact of the translation (vs using the previous implementation). The results have been that EB translation offers significant wins.

![Chart, line chart Description automatically generated](EnhancedBarriers_08.png)

The above shows single frame capture wins (in terms of % improvement in frame time) for a total of 115 captures. It's worth noting that the selection here is between game titles and samples, with samples showing the higher wins. Below is a list of AAA titles and the frame time improvement (%) we got from their PIX captures.

| Title                             | frame time improvement (%)        |
|-----------------------------------|-----------------------------------|
| Title A                           |  5.7%                             |
| Title B                           |  3.7%                             |
| Title C                           |  3.2%                             |
| Title D                           |  2.5%                             |
| Title E                           |  2.4%                             |
| Title F                           |  2.3%                             |
| Title G                           |  1.6%                             |

Worth noting, gains will be very dependent on the way the graphics engine is built in terms of synchronization and barrier placement.

Examples where translation has seen improvements with respect to legacy Resource Barriers:

###  **Example 1 - UAV barrier partial flush generation**

Legacy Resource Barrier  

![Graphical user interface](EnhancedBarriers_09.png)

Translated Resource Barrier

![Graphical user interface](EnhancedBarriers_10.png)

The translated barrier shows the correct sync steps. It does a PS, VS and CS partial flushes before invalidating, since it must prepare for the worst case (consider all stages that could be writing into the UAV). On the other hand, the legacy barrier triggers a PS and a CS partial flush before invalidating. This is not correct, since it assumes VS stages will be necessarily followed by PS, which is not always the case. **In this example, the translated barriers fix an issue present in UAV Resource Barriers**.

###  **Example 2 - Aliasing**

Legacy Resource Barrier 

![Graphical user interface](EnhancedBarriers_11.png)

Translated Resource Barrier

![Graphical user interface](EnhancedBarriers_12.png)

In this example the ResourceBarrier::Aliasing was generating some streamout flushes which were not necessary. The translated will do a fence wait for some BoP flushes and invalidations, followed by some ToP synchronization (this is identical to what the legacy did, without the packets related to streamout). **In this example, translated barriers get a performance win from the translation**.


>This is all showing what gains devs can get purely by having Enhanced Barriers without code changes. To see the potential gains when upgrading to the new Barrier API, see the [**Enhanced Barrier examples**](#enhanced-barrier-examples) section.


<a id="pix-support-and-validation"></a>

## Pix support and validation
----------------

**PIX** supports for both enhanced barriers and translated legacy Resource Barriers.

**For Enhanced Barriers**, a pix event named **Barrier** will be created, which holds the CP packets generated.

![Image of a SRV to UAV buffer barrier in pix](EnhancedBarriers_13.png)

In the Event Details view, you can get all the details of the Barrier API call, like the types, count of Barrier Groups, the before/after for sync, access and layout (if texture barrier), and also pResource (if not a Global Barrier).

![Graphical user interface, text Description automatically generated](EnhancedBarriers_14.png)

**For Resource Barriers (legacy)**, it will show the ResourceBarrier API name, and as a child node, the translated Barrier (\[Barrier\]).

![Graphical user interface, text, application, website Description automatically generated](EnhancedBarriers_15.png)

You can see Event Details for legacy when selecting the ResourceBarrier event (it is the same as the Resource Barrier's Event Detail view before Enhanced Barriers, except it for the Actions bits that show as D3D12XBOX_RESOURCE_BARRIER_ACTION_NONE).

![A screenshot of a computer Description automatically generated with medium confidence](EnhancedBarriers_16.png)

By selecting the \[barrier\] child node, you can see the Event Details for the translated barrier (as you would for an Enhanced Barrier).

![Graphical user interface, text, application Description automatically generated](EnhancedBarriers_17.png)

### **Validation**

Validation will be available for both **enhanced barriers** and for **legacy resource barriers going through the translation layer**. The validation you get will depend on which API you are using:

-   For Enhanced Barriers, the validation parity is in terms of what scenarios it covers. Enhanced Barriers are different from Resource Barriers, so validation will not replicate 1 to 1 what it did for legacy but guarantee all before and after properties are correct for the transition. For example:
    -   Making sure the resources are in the correct layout when starting a transition.
    -   Validating the API correctness (more on that below).
-   For legacy Resource Barriers (translated), the validation offers parity with the current validation for Resource Barriers.

Validation also checks that resources being transitioned from legacy to enhanced barriers are in the correct state (D3D12_RESOURCE_STATE_COMMON).

**For API validation**, the spec lists what is expected. The
debug layer validates the following during Barrier calls:
-   Underlying device supports enhanced barriers
-   Not bundle command list
-   Warn if any count (group or per\-group\-barriers) is zero
-   Verify texture barrier subresources match texture subresource bounds
-   Barrier type matches resource type
-   LayoutBefore and AccessBefore match known or assumed resource layout and access.
-   SyncBefore, AccessBefore and LayoutBefore are compatible.
-   SyncAfter, AccessAfter and LayoutAfter are compatible.
-   End\-split barriers match preceding Begin\-split barriers.
-   Buffer and D3D12_BARRIER_LAYOUT_COMMON split barriers do not cross ExecuteCommandLists boundaries.
    -   Probably a warning rather than an error due to legacy allowances


As for the validation output, it will follow the scheme shown below:

```cpp
TextD3D12 ERROR: [0xA7900038] ID3D12CommandQueue(Graphics)::ExecuteCommandLists: Resource is being transitioned from legacy to enhanced barriers but is not in the state D3D12_RESOURCE_STATE_COMMON as is required.
Current State is: D3D12_RESOURCE_STATE_RENDER_TARGET
|  -Group Index:   0
|  -Barrier Index: 0
|  -Barrier
|   |  -SyncBefore:   D3D12_BARRIER_SYNC_RENDER_TARGET
|   |  -SyncAfter:    D3D12_BARRIER_SYNC_COMPUTE_SHADING
|   |  -AccessBefore: D3D12_BARRIER_ACCESS_RENDER_TARGET
|   |  -AccessAfter:  D3D12_BARRIER_ACCESS_UNORDERED_ACCESS
|   |  -LayoutBefore: D3D12_BARRIER_LAYOUT_RENDER_TARGET
|   |  -LayoutAfter:  D3D12_BARRIER_LAYOUT_UNORDERED_ACCESS
|   |  -pResource:    (0x0000000200200C00) "<untitled>"
|   |  -Subresources
|   |    |  -IndexOrFirstMipLevel: 4294967295
|   |    |  -NumMipLevels:         0
|   |    |  -FirstArraySlice:      0
|   |    |  -NumArraySlices:       0
|   |    |  -FirstPlane:           0
|   |    |  -NumPlanes:            0
|   |  -Flags: D3D12_TEXTURE_BARRIER_FLAG_NONE (0x00000000)

```

