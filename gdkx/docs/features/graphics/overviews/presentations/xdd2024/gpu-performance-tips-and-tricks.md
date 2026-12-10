---
title: "GPU performance tips and tricks 2024 overview"
description: "Describes new GPU performance tips."
ms.topic: overview
ms.date: 08/22/2024
permissioned-type: private
---

# GPU performance tips and tricks 2024 overview

> [!NOTE]
> This article is based on the ["GPU performance tips and tricks"](https://developer.microsoft.com/en-us/games/events/devdays/en-dev-days-2024/gpu-performance-tips-and-tricks/) presentation given at Xbox Dev Days 2024. This information was current as of May 2024. Several features might have changed or been updated since then.

This article covers common GPU performance issues that can happen during game development.

## Recent Microsoft Game Development Kit updates

The Xbox Advanced Technology Group (ATG) recommends that you update to the latest Microsoft Game Development Kit (GDK) for the best performance. Here are some highlights from recent GDKs.

* Enhanced barriers (March 2023)
* Oversubscription for mesh shaders (March 2023 Update 6)
* Change to default swizzle mode for 3D textures (October 2023)
* New `XGSuggestSwizzleMode` API (October 2023)
* ROV support (March 2024)
* Xbox Series S memory savings (March 2024)

The March 2023 GDK introduced enhanced barriers. This feature includes a translation layer so that legacy barriers run as enhanced barriers. This can result in performance improvements without changing the game code. A recorded presentation titled Enhanced Barriers on Xbox Series, provides more details on enhanced barriers. You can find it on the [GDK downloads site](https://www.microsoft.com/software-download/gdk) under 2023.07 - GFX Enhanced Barriers for Xbox Series.

In the March 2023 Update 6 GDK, the late allocation register settings for mesh shaders were changed to enable oversubscription. This change gives up to three times more occupancy for mesh shaders, depending on factors like VGPR usage or if other shaders are running. The [Mesh Shaders tales from the trenches](https://developer.microsoft.com/en-us/games/events/devdays/en-dev-days-2024/mesh-shaders-tales-from-the-trenches/)  presentation in the Xbox Dev Days 2024 graphics track covers this topic in more detail.

The October 2023 GDK changed the swizzle mode for 3D textures that aren't used as render targets from `SW_64KB_R_X`  to `SW_4KB_S`. This results in memory savings because of decreased alignment padding. This change leads to better performance when you're sampling through a volume because it uses a 3D swizzle pattern. The change has resulted in 25 - 300 MB in memory savings across six recent games. 

There is also a new API called XGSuggestSwizzleMode for choosing between optimizing textures for size or speed.

The March 2024 GDK added support for using rasterizer ordered views (ROVs). A new GDK sample called SimpleROV demonstrates how to use them. 

There are also significant memory savings for Xbox Series S in the March 2024 GDK. The Xbox Dev Days 2024 presentation [Memory Optimization for Series S](https://developer.microsoft.com/en-us/games/events/devdays/en-dev-days-2024/memory-optimization-for-xbox-series-s/) in the technical track covers this topic in more detail.

## Parameter cache bottlenecks

This section covers specific GPU performance issues and recommendations by addressing parameter cache bottlenecks.

### Parameter cache writes

The Xbox Series X GPU can write 64 `DWORDS` of parameters per clock cycle.  On Xbox Series S, the GPU can write 32 `DWORDS` of parameters per clock cycle. On Xbox Series X, the export rate is four vertices per clock cycle. On Xbox Series S, it's two vertices per clock cycle. Exporting more than four `float4` values from the vertex shader (VS) causes parameter cache writes to become a bottleneck on either console.

Parameter cache space is allocated in multiples of two `float4s`. An odd number of parameters has allocated an extra unused `float4`. This doesn't affect the export rate, but it does affect shader occupancy. Longer shaders that perform more work are more affected by the decrease in occupancy.

**Figure 1.  PIX parameter cache benchmark.**

![PIX parameter cache benchmark](xdd24-gr08-s08x.png)

Figure 1 shows a PIX capture of the parameter benchmark from the GPUBench GDK sample. The light green line in the bottlenecks graph is the parameter cache bottleneck, which is a new feature in the March 2024 GDK version of PIX.

Figure 1 shows the effects of increasing the number of parameters exported from the VS starting from zero parameters. From zero to three parameter exports, vertices and primitives are the bottleneck. At four parameters, vertices, primitives, and parameter cache are approximately equal as bottlenecks because Xbox Series X can export four vertices and 64 `DWORDS` of parameters per clock cycle. 

When there are more than four parameter exports, the parameter cache becomes a bottleneck. Occupancy decreases as more parameters are exported. Because parameter cache space is allocated in multiples of two `float4s`, occupancy decreases after every two additional parameter exports.

### Remove unused vertex exports

To reduce the parameter cache bottleneck, remove any unused interpolators from the VS. These interpolators take up space in the parameter cache and are written even if they aren't read by the pixel shader (PS). The PIX Checklist view shows draws where VS exports don’t match PS imports. Removing unused vertex exports can sometimes cause an increase in the number of shader permutations. This can lead to an increase in context rolls if the number of interpolators changes frequently. As a result, it is important to profile your changes when removing unused interpolators.

**Figure 2.  PIX Checklist: The VS exports only parameters which are needed by the PS.**

![PIX Checklist: The VS exports only parameters which are needed by the PS](xdd24-gr08-s09x.png)

Figure 2 shows the PIX Checklist item that flags mismatches between the set of VS outputs and PS inputs. 

### Parameter packing rules

The compiler follows these rules when packing parameters. 

* Doesn't pack attributes of different base types like `int`, `float`, or `float16_t`, into the same interpolator. 
* Multiple attributes of the same base type are packed together in the same interpolator. For example, two `float2s` or one `uint` and a `uint3` could be packed together.
* Different interpolation modifiers aren't packed together. For example, `centroid` and `noperspective`.
* A single attribute can't be split across multiple interpolators. For example, four `float3s` can't be packed into three interpolators because the last `float3` can't be split and fill in the remaining slot of each of the first three `float3s`.

In a real-world scenario, capturing a game's geometry pass revealed a significant parameter cache bottleneck. ATG looked into reducing the size of the interpolant structure.

**Figure 3.  Geometry pass capture and high parameter cache bottleneck.**

![Geometry pass capture and high parameter cache bottleneck](xdd24-gr08-s11x.png)

Figure 3 shows the geometry pass capture and a high parameter cache bottleneck. 

Here are the vertex exports for the PIX capture shown in figure 3.

* `float4` `gl_Position`;
* `float3` `v_bitangent`;
* `float4` `v_color0`;
* `float4` `v_fog`;
* `float2` `v_lightmapUV`;
* `float3` `v_normal`;
* `nointerpolation` `int` `v_pbrTextureId`;
* `float3` `v_tangent`;
* `centroid` `float2` `v_texcoord0`;
* `float3` `v_worldPos`;

The vertex exports in the list map to the parameter cache space in the chart in figure 4. In this scenario, the parameter cache allocates 10 `float4s`, even though the last one is unused. This is because, as previously mentioned, parameter cache space is allocated in increments of two `float4s`.

**Figure 4.  Parameter cache space chart.**

![Parameter cache space chart](xdd24-gr08-s12x.png)

Figure 4 shows the parameter cache space chart.

Because of packing rules, there are several unused slots in the parameter cache. For example, v_pbrTextureID is an int so it can't be packed into the unused w slot of any of the float3 parameters. Therefore, it requires an entire row for itself. Although `v_lightmapUV` and `v_texcoord0` are both `float2s`, they can’t be packed together because one uses the `centroid` modifier and the other doesn’t. Attributes can't be split across multiple entries in the parameter cache. As a result, `v_lightmapUV` can't fill the unused `W` slots of `v_bitangent` and `v_normal`. In this capture, `v_fog` isn't used by the PS. This triggers a PIX Checklist warning. The `W` attribute of `v_color0` is also unused. Because it's a single component of an attribute, it isn't flagged by the PIX Checklist.

### Manual packing

Manually packing the interpolant structure can result in a much smaller output. The example described here began by removing `v_fog` and the `W` attribute of `v_color0` because they were unused. Then, `v_bitangent` was removed because it could be derived in the PS from `v_normal` and `v_tangent`. Next, `v_pbrTextureId` was changed to a type of `float` and the `nointerpolation` modifier was removed so that it could be packed together with `v_color0`. This is safe to do when the value isn't greater than 16 million because integer values up to 16 million can be represented as exactly `floats`.

Finally, the `centroid` modifier was removed from `v_texcoord0` so that it could be packed together with `v_lightmapUV`. In this case, the `centroid` modifier wasn't relevant because the capture didn’t use multisample anti-aliasing (MSAA). These changes still leave some unused slots. However, the total size in the parameter cache is much smaller. This translates into faster draws by reducing the parameter cache bottleneck because it now writes 20 `DWORDs` of parameters instead of 36 `DWORDs`.

**Figure 5. Parameter cache with manual packing changes.**

![Parameter cache with manual packing changes](xdd24-gr08-s13x.png)

Figure 5 shows the parameter cache space after the manual packing changes.

* Changed `v_pbrTextureId` to float and removed `nointerpolation`
* Removed `centroid` modifier from `v_texcoord0`
* Removed unused attributes

### FP16 attributes

You can reduce the parameter cache allocation even further by using `fp16` attributes when precision loss is acceptable. 16-bit floats have a 10-bit mantissa. This causes imprecision near 1.0. In this case, the positions and PBR texture ID remain at 32-bit precision, while the texture coordinates, color, normal, and tangent attributes are changed to 16-bit types. 

Using 16-bit types requires the compiler flag `-enable-16bit-types`. By default, the compiler places only one 16-bit value into an interpolant slot. The compiler define `__XBOX_ENABLE_SIGNATURE_PACKING` is required to pack two 16-bit values into one 32-bit interpolant slot. Shader Model 6.2 or later is required to use 16-bit types.

**Figure 6. Parameter cache with FP16 attributes.**

![Parameter cache with FP16 attributes](xdd24-gr08-s14x.png)

Figure 6 shows the parameter cache with some attributes changed to use FP16 types (in bold).

### Parameter packing strategies

Strategies for parameter packing include the following:

* Manually split attributes to fill in gaps. Because the compiler can’t split attributes across interpolators, you need to manually create a packed version of your vertex exports. Assign individual components of attributes to interpolator slots to fill in gaps.
* Manually pack multiple small values into one interpolator. For example, if you have several small `uint` values that are each 8 bits, you can pack them together into one `uint`. This method can also be used to pack four components of a color into one `uint`.
* Use 16-bit types when precision isn't an issue. Use the `-enable-16bit-types` compiler flag and the `__XBOX_ENABLE_SIGNATURE_PACKING` compiler define.
* Pass integer values as `floats` to enable packing with other `floats`. Using a `float` instead of an `integer` for the attribute type means it can be packed with other `float` attributes in one interpolator. You can also use the `asfloat` intrinsic unless the values fall into the INF or NaN range.
* Remove attributes that can be computed in the PS. For example, if `normal` and `tangent` are interpolators, you can compute `bitangent` from those values instead of passing it as an interpolator. It can also be useful to fetch per-primitive attributes directly in the PS by passing the primitive ID and using it to fetch the attributes, rather than fetching them in the VS.

## Back-to-back copies and clears

This section covers the issues that arise when back-to-back copies and clears are performed. 

### Memory buffer copy

Buffer copies are often considered a trivial operation. However, there are performance issues in some usage scenarios.

For example, the following memory buffer copy operation.

**Figure 7.  Memory buffer copy operation.**

![Memory buffer copy operation](xdd24-gr08-s17x.png)

Figure 7 shows a source buffer and a destination buffer. The source buffer contains a number of purple-colored `DWORD` elements to be copied into the destination buffer blue-colored locations. There are several ways to accomplish this operation. 

* Use a custom copy shader (cross-platform).
* Use the `CopyBufferRegion` Direct3D 12 API on PC or Xbox.
* Use `CopyMemoryToMemoryX` Direct3D 12 API extension on Xbox.

### Multiple non-overlapped memory buffer copies

In practice, there's rarely only one memory copy per frame. In this scenario, it's necessary to support copies from multiple source buffers into multiple destination buffers.

**Figure 8.  Multiple non-overlapped memory buffer copy operation.**

![Multiple non-overlapped memory buffer copy operation](xdd24-gr08-s18bx.png)

Figure 8 shows a memory buffer copy operation where multiple non-overlapping copies from any source buffer are copied into various locations within any destination buffer.

### API choices

As requirements become more complex, and there are potentially tens, hundreds, or even thousands of non-overlapping copies per frame, selecting the appropriate API becomes less straightforward.

* Option A: For Xbox, the easiest approach is to not do the copy. Many copies typically done on PC to upload data from CPU-visible memory to GPU-local memory can be avoided on Xbox by writing data directly to the appropriate locations from the CPU.
* Option B: `CopyBufferRegion` on PC or Xbox. Calling the `CopyBufferRegion` API multiple times has some caveats.
  * On PC, `CopyBufferRegion` calls can’t overlap because of an implicit requirement of the Direct3D 12 specification for legacy barriers.
  * On Xbox, overlap is possible but isn't guaranteed because the driver implementation relies on the command processor’s direct memory access (DMA) engine for copies of less than 32 KB. All copies that are done by the DMA engine are synchronous. When a copy is larger than 32 KB, the driver copies the data via a compute shader (CS), and these copies can overlap. Additionally, a sequence of Compute copies followed by DMA copies can overlap. 
* Option C: `CopyMemoryToMemoryX` API on Xbox. This API controls whether to make a copy via a CS or the command processor’s DMA. If your game uses a custom copy with a CS and calls a dispatch for each copy, `CopyMemoryToMemoryX` will likely provide the same or better performance.
  * Use `COPY_FLAG_NONE` to run via CS.
  * Use `COPY_FLAG_USE_CP_DMA` to run via the command processor’s DMA engine.

### Performance choice

To compare the performance of these APIs, consider the following test on Xbox Series X using data based on an actual game.

**Figure 9.  Xbox Series X test.**

![Xbox Series X test](xdd24-gr08-s20x.png)

Figure 9 shows the test copies on Xbox Series X using CopyBufferRegion, CopyMemoryToMemoryX with CS copies, and CopyMemoryToMemoryX with DMA copies.

The test executes 193 copies. 180 are smaller than 32 KB, and 13 are larger than 32 KB. The total size of copied memory is 2,383 KB.

When copies are executed by using multiple `CopyBufferRegion` API calls on Xbox Series X, they take approximately 103 microseconds, achieving a throughput of about 48 Gbps.

Copies executed by using multiple `CopyMemoryToMemoryX` API calls, where each call launches a `Compute` dispatch internally, improve execution time to approximately 62 microseconds, achieving a throughput of about 126 Gbps.

DMA copies executed by using multiple `CopyMemoryToMemoryX` API calls by using the `DMA` flag take approximately 132 microseconds, achieving only 36 GB/s of copy throughput. However, as mentioned earlier, this might be beneficial if there is other compute work that overlaps the DMA copies.

All these options achieve much lower throughput than the Xbox Series X memory bandwidth of 560 Gbps.

### Custom multi-copy shader for improved performance

You can improve the throughput by using a custom copy shader.

Previously, using the `CopyMemoryToMemoryX` API without `COPY_FLAG_NONE` took 62 microseconds, achieving a throughput of about 126 Gbps on Xbox Series X.

A custom multi-copy shader can complete the copies in approximately 10 microseconds, achieving a memory throughput of about 440 Gbps. This is much closer to the maximum memory bandwidth on Xbox Series X.

### Create a custom multi-copy shader

Use the following steps to create a custom multi-copy shader.

#### Custom multi-copy shader high-level shader language (HLSL) code example (part one)

1. Declare a constant buffer with two constants: one that specifies the number of threads needed to complete all copy requests and one that specifies the number of copy requests. 
2. Declare a buffer that stores the source and destination addresses for each copy request.
3. Declare a buffer that stores the first thread index that starts the copy for each copy request. 

Here’s a code example that demonstrates the previous steps.

``` cpp
#define COPY_ELEM_SIZE_PER_THREAD_IN_BYTES 32
struct Constants
{
  uint copyThreadCount;
  uint copyRequestCount;
};
ConstantBuffer<Constants> Constants : register(b0);

struct CopyRequest
{
  uint64_t dstAddr;
  uint64_t srcAddr;
};
// for each of N requests: contains source and destination addresses of the copy request
StructuredBuffer<CopyRequest> Requests : register(t0);

// for each of N requests: contains a uint storing the threadId that should start the copy request
StructuredBuffer<uint> RequestFirstThreadIds : register(t1);
```

#### Custom multi-copy shader HLSL code example (part two)

4. Disable threads that don't execute any copies. This occurs only within the last dispatched thread group.
1. Each thread ID performs a binary search across all copy requests to determine the request it should handle.

Here’s a code example that demonstrates the previous steps.

``` cpp
[numthreads(64, 1, 1)]
void main(uint threadId : SV_DispatchThreadID)
{
  // disable all lanes in last active wave/threadgroup that don't participate in the copy
  if (threadId >= Constants.copyThreadCount)
    return;
  uint currRequestIdx = 0;
  uint currRequestCnt = Constants.copyRequestCount;
  // binary search for copy request index to assign current threadId to
  while (copyRequestCnt > 1)
  {
    const uint copyRequestOfs = copyRequestCnt >> 1;
    const uint nextRequestIdx = currRequestIdx + copyRequestOfs;
    currRequestIdx = threadId < RequestFirstThreadIds[nextRequestIdx] ? 
      currRequestIdx : nextRequestIdx;
    copyRequestCnt -= copyRequestOfs;
  }
  …
}
```

#### Custom multi-copy shader HLSL code example (part three)

6. Each thread uses the request index to fetch the source and destination addresses. It then computes the byte offset for the copy based on the size of the copied element.
1. Each thread executes the copy based on the defined element size. Xbox intrinsics are used for convenience, but you can also use a buffer object on PC.

Here’s a code example that demonstrates the previous steps.

```cpp
{
  …    
  CopyRequest request = Requests[currRequestIdx];
  const uint copyElemOffsetInBytes = (threadId - RequestFirstThreadIds[currRequestIdx]) 
    * COPY_ELEM_SIZE_PER_THREAD_IN_BYTES;

#if COPY_ELEM_SIZE_PER_THREAD_IN_BYTES == 32
  const uint4 dataDword_0_3 = __XB_global_load_dwordx4(request.srcAddr + 
    copyElemOffsetInBytes, 0, 0);
  const uint4 dataDword_4_7 = __XB_global_load_dwordx4(request.srcAddr + 
    copyElemOffsetInBytes, 16, 0);
  __XB_global_store_dwordx4(request.dstAddr + copyElemOffsetInBytes, dataDword_0_3, 0, 0);
  __XB_global_store_dwordx4(request.dstAddr + copyElemOffsetInBytes, dataDword_4_7, 16, 0);
#else
  …
#endif
}
```

### Create the CPU-side code to set up the shader

Use these steps to create the CPU-side code to set up the shader.

1. For each copy request, calculate the start addresses of the source and destination by using the buffer addresses and applying the offsets.
1. Based on the minimal copy granularity, calculate the number of threads that are needed for the copy. In the following example, each thread copies 32 bytes of data. All copy requests must be multiples of that size. You can support other granularities, down to 4 bytes per thread, but it's best practice to have at least 8–16 bytes per thread to maximize memory bandwidth use.
1. Store the index of the starting thread for the copy. 
1. Compute the next starting thread by adding the number of threads that are needed to process the current request. Essentially, this is computing a prefix sum of the number of threads for each request.

<!--- ### Custom multi-copy shader CPU setup example --->

Here’s a code example that demonstrates the previous steps.

```cpp
uint32_t currentFirstThreadId = 0;
static const uint32_t kCopyElemSizeBytesPerThread = 32;
for (uint32_t i = 0; i < copyRequestCount; ++i)
{
  requests[2 * i + 0] = copyRequests[i].dst->GetGPUVirtualAddress() + copyRequests[i].dstOffset;
  requests[2 * i + 1] = copyRequests[i].src->GetGPUVirtualAddress() + copyRequests[i].srcOffset;

  const uint32_t copySizeInBytes = copyBufferSizes[i];
  // request size must be a multiple of what each thread can copy
  assert(copySizeInBytes % kCopyElemSizeBytesPerThread == 0);

  const uint32_t threadCountPerCopy = copySizeInBytes / kCopyElemSizeBytesPerThread;

  requestFirstThreadIds[i] = currentFirstThreadId;
  currentFirstThreadId += threadCountPerCopy;
}
```

### Use DriverHintX to overlap

The previous sections specifically discussed buffer copies. Games often include texture copies and clears. They face the same limitations of not being able to overlap as specified by the Direct3D specification.  

> [!NOTE]
> The term *overlap* refers to the ability of different operations, like rendering, copying, or clearing, to execute simultaneously or in parallel.

One option is to use the `D3D12XBOX_CMDLIST_DRIVER_HINT_DONT_SYNC_ON_CLEAR_OR_COPY` driver hint to indicate to the graphics driver that it's safe to overlap any copy or clear calls until the driver hint is turned off. Here's an example:

`cmdList->DriverHintX(D3D12XBOX_CMDLIST_DRIVER_HINT_DONT_SYNC_ON_CLEAR_OR_COPY, 1);`

When you enable this hint, the driver performs some up-front synchronization. It's best practice to use this hint when there are enough copies or clears to outweigh the synchronization cost.

The Xbox Dev Days 2024 [Fine-Tuned Load Out](https://developer.microsoft.com/en-us/games/events/devdays/en-dev-days-2024/optimizing-call-of-duty-rendering-for-xbox/) presentation gives an example of how this was used in Call of Duty<sub>®</sub>.

### Move copies to asynchronous compute

Another option is to move the copies to asynchronous compute and overlap them with other tasks. Often, games have a series of small copies at the beginning of the frame that aren't needed until later. Moving these copies to asynchronous compute can hide the cost because they have minimal effect on GPU usage. Figure 10 shows that the copies are so small they're barely visible on the PIX Occupancy graph.

**Figure 10. Moving copies to asynchronous compute.**

![Moving copies to asynchronous compute](xdd24-gr08-s27x.png)

## Geometry

Here are some problems that are related to the geometry used in a game.

### Too many small triangles

ATG still sees games that use meshes that have many small triangles. They get culled by the small primitive filter. It culls any triangle that doesn't overlap a pixel sample location. It's important to use less detailed level of details (LODs) when further from the camera. You need to adjust LOD selection appropriately when you change resolution to reduce the number of triangles that don't overlap any sample locations. Additionally, small triangles often have poor quad utilization, resulting in extra PS threads that don't write any pixels. Another way to address this issue is to use mesh shaders for more fine-grained culling, reducing the number of triangles submitted.

The Xbox Dev Days 2024 presentation [Mesh Shaders: tales from the trenches](https://developer.microsoft.com/en-us/games/events/devdays/en-dev-days-2024/mesh-shaders-tales-from-the-trenches/) provides more details on this topic.

**Figure 11.  PIX Output view.**

![PIX Output view](xdd24-gr08-s29ax.png)

Figure 11 shows the Output view in PIX. The box outlined in blue on the left side is the view frustum in the VS Output view for a draw call. The mesh being rendered occupies a small part of the frustum but contains over 1 million primitives. In Figure 11, the zoomed-in view of the mesh, outlined in purple, is on the right. In this case, almost half of the triangles are so small that they're culled by the small primitive filter, resulting in a lot of wasted vertex and primitive processing.

**Figure 12.  Screenshot showing quad efficiency information.**

![Screenshot showing quad efficiency information](xdd24-gr08-s29bx.png) 

Many of the triangles that aren't culled are still very small. Figure 12 shows that the resulting quad efficiency is only about 32%. This means there are many extra helper PS threads that don't write pixels.

### Completely culled draws

Another issue is completely culled draws. When many triangles are outside the view frustum, it can slow down a draw call that is bottle-necked by vertex or primitive rate. Implementing CPU-side frustum culling (or GPU frustum culling using `ExecuteIndirect`) is crucial because the GPU processes fewer vertices and primitives that don't contribute to the final frame.

**Figure 13.  VS Output view for a draw call.**

![VS Output view for a draw call](xdd24-gr08-s30ax.png)

Figure 13 shows the VS Output view for a draw call. The blue-outlined box (upper left) represents the view frustum. The red-outlined box (lower right) indicates the mesh's bounding box.

**Figure 14.  Checklist view highlighting fully frustum culled draws.**

![Checklist view highlighting fully frustum culled draws](xdd24-gr08-s30bx.png)

Figure 14 shows the PIX Checklist view, highlighting draws that were fully frustum culled.

### Many triangles outside the view frustum

Large meshes make it difficult to cull the draw on the CPU because parts of the mesh might still be within the view frustum. The PIX Checklist can identify when a significant number of primitives in the draw call are frustum culled. This often occurs with large terrain pieces or scenery objects. Splitting large meshes into smaller ones can enable parts of the mesh to be frustum culled on the CPU.

**Figure 15.  View frustum and most of the mesh culled.**

![View frustum and most of the mesh culled](xdd24-gr08-s31x.png)

Figure 15 shows the view frustum in the blue-outlined box (on the left) and that most of the mesh is culled.

## Variable rate shading

Variable rate shading (VRS) is available on Xbox Series X|S consoles. Here are some performance recommendations for using VRS.

### VRS savings

VRS can improve and enhance the performance of costly PSs by reducing the shading rate, either per draw call or through a shading rate image. Several games have seen 10%–15% improved speeds when using a shading rate image. 

The time saved by using VRS can often be used to increase dynamic resolution, enhancing overall quality. The increased speed is usually less on Xbox Series S because it often renders at a lower resolution.

**Figure 16.  VRS Screenspace Tests.**

![VRS screenspace tests](xdd24-gr08-s33x.png)

Figure 16 shows the Dr. PIX VRS Screenspace Tests, demonstrating the change in draw time by forcing selected draws to a specific shading rate. This shows the estimated potential savings by using VRS. 

### VRS tips

Here are some tips for getting the most out of using VRS. 

* Use a 2 × 2 shading rate for translucent draws. For soft translucent effects like smoke, the coarser shading rate is usually not noticeable. Using VRS instead of a quarter-resolution translucent buffer offers more flexibility because VRS can be easily turned on or off per draw call and doesn't require a separate pass to upscale and composite the quarter-resolution buffer. 
* When using VRS and temporal anti-aliasing (TAA), use `RSSetShadingRateX` with `D3D12XBOX_SHADING_RATE_SETTINGS_TYPE_PIXEL_CENTER_OFFSETS` and `D3D12XBOX_SHADING_RATE_SETTINGS_PIXEL_CENTER_OFFSETS` to bias the pixel center toward the ground truth pixel for the frame.
* Use `wave32` on PSs that use VRS.
* Using AMD FidelityFX Super Resolution (FSR) for upscaling can help eliminate VRS square artifacts that might appear at low shading rates.

### Computing shading rate image

Computing a shading rate image is an important part of getting the most out of VRS. Consider setting the screen's border pixels to a flat 2 × 2 rate, and compute the shading rates only for the inner tiles. This is similar to foveated rendering. For example, by using a 16-pixel border on Xbox Series X and an 8-pixel border on Xbox Series S.

When changing dynamic resolution, avoid rescaling the shading rate image. Rescaling forces you to choose between the minimum or maximum shading rate when upscaling. Instead, create the new shading rate image by bi-linearly sampling the previous frame image. This approach leads to better quality.

Compute the shading rate by using a source image in perceptual color space, not linear color space. The eye perceives more details in darker areas. If a tone-mapped image isn't available, use a simple 2× Reinhard curve on the luma values. This approach moderately boosts the shading rate in dark areas and reduces it in bright areas.

For an example of how to compute a shading rate image using these techniques, see the GDK sample VRSAndSparseLighting. 

### VRS accidentally disabled

Ensure VRS isn't unintentionally disabled by reading from `SV_POSITION.zw`. Use `__XBOX_SV_POS_ZW_VIA_ATTRIBUTE` to pass these values as an attribute instead. Alternatively, use `__XBOX_SV_POS_ZW_VIA_UNPACKED_ATTRIBUTE` if the PS imports don't exactly match the VS exports. Exporting depth also disables VRS. The PIX Checklist view flags any cases where VRS was unintentionally turned off.

**Figure 17.  PIX Checklist and VRS confirmation.**

![PIX Checklist and VRS confirmation](xdd24-gr08-s36x.png)

Figure 17 shows the PIX Checklist view confirming that VRS wasn't accidentally turned off.

## Display planes

Here are some suggestions about how to use display planes effectively.

### Display plane information

Xbox Series consoles offer two display planes for game use. The display hardware can composite the planes without any performance or latency cost to the game. Each display plane can render at a different resolution and refresh rate. They can also use different color and gamma spaces and High Dynamic Range (HDR) support.

### UI compositing recommendation

One use case we recommend for display planes is to render the main scene in one display plane and the UI in another. The hardware then composites them. Rendering the UI separately from the main scene by using display planes can save performance in several ways.

For example, because display planes can render at different resolutions and refresh rates, the UI can be rendered in full 4K while the main scene is rendered at a lower resolution. The UI could be updated at 30 frames per second (FPS) while the main scene is updated at 60 FPS. Compositing the display planes has no cost to the game. This approach saves a manual composite step at the end of the frame and avoids the need to upscale the main scene buffer to 4K if it was rendered at a lower resolution than the UI.

**Figure 18.  UI compositing example.**

![UI compositing example](xdd24-gr08-s39x.png)

Figure 18 shows an example where the hardware composites a UI plane and the main scene plane.

### Display planes and HDR

Before the March 2024 GDK, the only supported use case for HDR and display planes was to place the HDR scene in display plane 0. Optionally, the game could provide a Standard Dynamic Range (SDR) tone-mapped GameDVR image in display plane 1. Display planes support HDR compositing beginning with the March 2024 GDK.

To enable compositing, place the HDR scene buffer in display plane 1. Place the UI to be composited on top in display plane 0. It can be either SDR or HDR. When you use display planes for compositing or if the game doesn't provide an SDR GameDVR image, the GameDVR image can be created by using auto-tonemapping.

The new HWDisplayPlaneCompositing GDK sample demonstrates how to use display planes for these different use cases.

### Code setup

Here's some example code that shows how to set up the display planes for compositing in an SDR scenario and an HDR scenario.

#### SDR compositing

```cpp
planeParameters[0].ppResources = sdrSceneSwapBuffer;
planeParameters[0].ColorSpace = DXGI_COLOR_SPACE_RGB_FULL_G22_NONE_P709;
planeParameters[1].ppResources = uiSwapBuffer;
planeParameters[1].ColorSpace = DXGI_COLOR_SPACE_RGB_FULL_G22_NONE_P709;
```

#### HDR compositing

```cpp
planeParameters[0].ppResources = uiSwapBuffer;
planeParameters[0].ColorSpace = DXGI_COLOR_SPACE_RGB_FULL_G22_NONE_P709;
planeParameters[1].ppResources = hdrSceneSwapBuffer;
planeParameters[1].ColorSpace = DXGI_COLOR_SPACE_RGB_FULL_G10_NONE_D65P3;
```

The order of assigning the UI and scene buffer to planes is reversed in the SDR and HDR scenarios. As mentioned earlier, to support both compositing and GameDVR scenarios for HDR, you must place the HDR scene buffer in display plane 1. Otherwise, the second display plane is treated as the SDR GameDVR image.

## AMD FidelityFX Super Resolution (FSR)

FSR is an upscaling technique used by many games. Here are some Xbox-specific tips for when you use FSR.

### Performance numbers

ATG worked closely with AMD to bring the FSR 2 sample to Xbox. As part of this effort, ATG optimized the shader code for better code generation using the Xbox shader compiler. Use the ATG optimized version, AMDFidelityFX_SuperResolution in the GDK samples, instead of the publicly available version.

**Figure 19.  FSR performance charts for Xbox Series consoles.**

![FSR performance charts for Xbox Series](xdd24-gr08-s43x.png)

Figure 19 shows the performance numbers for running FSR 2.2.1 on the optimized AMDFidelityFX_SuperResolution sample and the 16-bit and 32-bit variants of the baseline version. These numbers were captured by using the October 2023 Update 3 GDK. On Xbox Series X the frame was upscaled from 1440p to 4K, and on the Xbox Series S the frame was upscaled from 960p to 1440p. Using the ATG optimized version of FSR 2.2.1 on both Xbox Series X and Xbox Series S provides about a 0.2 ms savings over the baseline 16-bit version when using these settings.

### Suggestions for using FSR 

Here are a few suggestions for using FSR effectively.

* Consider upscaling to a lower resolution, like 1800p, and let the display hardware upscale to 4K. Because FSR usually runs before some post-processing passes, upscaling to less than 4K reduces the cost of these passes. The display hardware can automatically upscale from 1800p to 4K at no cost. Some games have achieved 1–2 ms savings by using this upscaling strategy, combined with the recommendation to render the UI to a display plane and let the display hardware handle the compositing.
* If you’re implementing a custom integration of FSR,  you can move passes like `ComputeAutoExposure` and `reconstruct_dilated_velocity_and_previous_depth` to asynchronous compute. Depending on your setup, if Motion Vectors and Depth aren't modified in the frame after G-buffer rendering, `reconstruct_dilated_velocity_and_previous_depth` can start earlier in the frame than the rest of FSR.
* AMD has released FSR 3. There is an Xbox ATG optimized version of FSR 3 in [GDK samples](gdk-samples-list.md#graphics) called AMDFidelityFX_FSR3FrameInterpolation. 

## Xbox Series S scaling

Here are some scenarios that are related to scaling performance for Xbox Series S consoles.

**Figure 20.  Xbox Series X|S console comparisons.**

![Xbox Series X|S console comparisons](xdd24-gr08-s46x.png)

Figure 20 shows a few of the key differences between the Xbox Series consoles. The Xbox Series S GPU has a slower clock speed than the Xbox Series X GPU. The Xbox Series S also processes geometry and pixels about 2.3 times slower. This difference requires scaling down render resolution, geometric complexity, and texture resolution on Xbox Series S. Fitting into the memory budget on Xbox Series S requires various optimization strategies.

### Geometry processing: Xbox Series S vs. Xbox Series X

**Figure 21.  Xbox Series X|S geometry processing captures.**

![Xbox Series X|S geometry processing captures](xdd24-gr08-s47x.png)

Figure 21 shows captures of the same scene running on Xbox Series S and Xbox Series X consoles.  In this case, the game used the same mesh LOD for both consoles. The vertex and primitive counts are the same in both cases, but the total draw-call time is much longer on Xbox Series S than on Xbox Series X. In this case, the draw is fully frustum-culled, making it a good way to compare geometry processing speeds between Xbox Series S and Xbox Series X.

The draw times differ by a factor of 2.3. This aligns with the theoretical difference in geometry processing speeds between the two consoles. Consider dropping LOD 0 on Xbox Series S because it often involves too much geometry to render. It's important to adjust LOD switching distances appropriately for Xbox Series S because it often renders at lower resolutions. As mentioned earlier, having triangles that are too small can be a performance bottleneck.

### Offline pipeline state objects

To save memory on Xbox Series S, use offline (serialized) pipeline state objects (PSOs) and derived PSOs, and strip DirectX Intermediate Language (DXIL) and root signatures from the PSO. Switching to offline PSOs has saved memory up to 300 MB on some games.

The Advanced PSO GDK sample shows how to set up offline and derived PSOs. 

**Figure 22.  PSO memory usage.**

![PSO memory usage](xdd24-gr08-s48ax.png)

Figure 22 shows the memory usage for each type of PSO.

**Figure 23.  PIX Pipeline States view.**

![PIX Pipeline States view](xdd24-gr08-s48bx.png)

Figure 23 shows the PIX Pipeline States view. This view displays all PSOs in the capture. The Type column indicates whether the PSO is serialized, derived, or runtime. This column shows the breakdown of PSO types that are used in a frame.

### Other Xbox Series S memory savings

Here are some tips for saving memory on Xbox Series S.

* Use lower resolution for render targets. Rendering at a lower resolution, like 1440p instead of 4K, saves memory for render-target allocations and improves performance by reducing the number of pixels to render.
* Adjust LOD distances on Xbox Series S by considering pixel size when you determine which LOD to use. Because Xbox Series S typically runs at a lower resolution, using appropriate LOD computations often means LOD 0 or MIP 0 aren't loaded, saving memory. If they aren't loaded for certain assets, consider dropping LOD 0 for geometry and MIP 0 from textures. Include them only in the Xbox Series X package to save hard drive space, because the largest LOD and MIP won't be present on disk.
* See the [Memory Optimization for Series S](https://developer.microsoft.com/en-us/games/events/devdays/en-dev-days-2024/memory-optimization-for-xbox-series-s/) presentation in the Xbox Dev Days 2024 technical track for more details on saving memory on Xbox Series S, both on the graphics and CPU sides.

## Asynchronous compute

Here are some suggestions about how to use asynchronous compute effectively. 

### Asynchronous compute suggestions

* The Xbox Series X|S GPU has a wide architecture. Use asynchronous processing to fully utilize the GPU. 
* Move copies and simulation updates to asynchronous compute. GPU utilization is often low at the start of the frame. Occasionally, copies or small compute updates can be moved to asynchronous compute to overlap processing geometry .
* At the beginning of the frame, overlap post-processing from the previous frame with the beginning of the next frame. On Xbox, you can call `PresentX` from the asynchronous compute queue. The GDK sample PipelinedPostprocess demonstrates this technique.
* Build acceleration structures and run raytraced shadows on asynchronous compute.
* Decompress depth and run ambient occlusion on asynchronous compute.

See the HTile Decode sample for an implementation of manual decompression in a CS. 

### Use multiple asynchronous compute pipes

It's possible to use more than one asynchronous compute pipe if there are several smaller independent compute passes that can run at the same time. 

**Figure 24.  Two asynchronous pipes running at the same time.**

![Two asynchronous pipes running at the same time](xdd24-gr08-s52bx.png)

Figure 24 shows two asynchronous pipes running at the same time. The second asynchronous pipe dispatch shows lime-green waves running concurrently with the blue PS waves and cyan asynchronous compute waves. Use a second asynchronous compute pipe instead of a second asynchronous compute queue on the same pipe. Multiple queues on the same pipe will be time-sliced. Queues on different pipes can fully overlap.

### Shader limits

When using asynchronous compute, ensure that the asynchronous queue isn't blocking the graphics queue from progressing, and vice versa. Use the `SetComputeShaderLimitsX` and `SetGraphicsShaderLimitsX` APIs to adjust the maximum number of waves or threads per compute unit (CU). You can also set these limits in the PSO. If you use the API functions, call them after setting the pipeline state, because they override the values in the pipeline state.

**Figure 25.  Asynchronous compute waves starve graphics waves.**

![Asynchronous compute waves starve graphics waves](xdd24-gr08-s53bx.png)

Figure 25 shows that asynchronous compute waves can *starve* graphics waves (prevent them from progressing) for a portion of the pass. Using shader limits to control the maximum number of asynchronous waves can help balance the work.

## Delta color compression and texture compatibility

Xbox Series X|S hardware supports delta color compression (DCC) and Texture Compatibility (TC). These features can significantly boost performance.

### DCC and TC usage

Using DCC can lower bandwidth for read and write operations. To use DCC, you first need to clear the surface to initialize the metadata. To enable DCC, use the `D3D12XBOX_RESOURCE_FLAG_ALLOW_DCC` flag.

**Figure 26.  PIX Checklist: D3D12XBOX_RESOURCE_FLAG_ALLOW_DCC.**

![PIX Checklist: D3D12XBOX_RESOURCE_FLAG_ALLOW_DCC](xdd24-gr08-s55ax.png)

Figure 26 shows the PIX Checklist view and the `D3D12XBOX_RESOURCE_FLAG_ALLOW_DCC` item.

 For render targets where clears aren't needed, like some gbuffers or full-screen draws, using DCC might not be beneficial because an extra clear is required. Be sure to measure the change to determine if it improves performance.

 DCC can be used with TC to read directly from the compressed texture. This eliminates the need for a DCC Eliminate when transitioning to a shader resource view (SRV) state. Transitioning a resource to the common state still triggers a DCC Eliminate. Try to avoid this transition when possible.

Use the `D3D12XBOX_RESOURCE_FLAG_FORCE_TEXTURE_COMPATIBILITY` flag to enable TC.

**Figure 27.  PIX Checklist: D3D12XBOX_RESOURCE_FLAG_FORCE_TEXTURE_COMPATIBILITY.**

![PIX Checklist: D3D12XBOX_RESOURCE_FLAG_FORCE_TEXTURE_COMPATIBILITY](xdd24-gr08-s55bx.png)

Figure 27 shows the PIX Checklist view and the `D3D12XBOX_RESOURCE_FLAG_FORCE_TEXTURE_COMPATIBILITY` item. 

You can also use DCC on swap chains; however, TC isn't necessary because swap chains aren't usually used in the SRV state.

Enable TC on depth resources to avoid depth decompresses when transitioning to an SRV state. This reduces the number of depth planes from 16 to 4. Zoomed-in shadow maps that have less geometric complexity typically have better results with TC compared to other types of depth resources because they often require fewer than 4 planes per tile.

The PIX Checklist identifies resources that might benefit from using DCC or TC.

## Context rolls

A game can use seven contexts that are available on the GPU. Changing certain GPU states associated with the PSO, like the number of PS inputs or other global GPU states like stencil values, causes a new context to be allocated. This process is called a *context roll*. 

**Figure 28.  Context roll information.**

![Context roll information](xdd24-gr08-s57x.png)

Figure 28 shows context roll information. For a given draw, you can see any state that changed the context in the PIX GPU State view by checking the Context field. After all seven contexts are in use by draws, the next draw that requires a new context can't start until another draw finishes and frees up a context. The Active Contexts lane in the Timeline view shows the number of contexts that are currently in use. Red areas indicate that all contexts are in use. This could cause stalls.

### Dr. PIX tool: Experiments for context rolls

After identifying a part of the frame that has many context rolls, there are several Dr. PIX experiments to determine how to address these rolls.

**Figure 29.  Dr. PIX Bottlenecks experiment.**

![Dr. PIX Bottlenecks experiment](xdd24-gr08-s58ax.png)

Figure 29 shows the Bottlenecks experiment in the CP ME Bottlenecks section. There is an entry (outlined in purple) that estimates how much time in the pass was spent stalled on context rolls. If this number represents a significant portion of the total time for the pass, minimizing context rolls will likely improve performance.

**Figure 30.  Context Roll Cause Analysis view.**

![Context Roll Cause analysis](xdd24-gr08-s58bx.png)

Figure 30 shows the Dr. PIX Context Roll Cause Analysis view. This view lists the causes of context rolls in the pass, sorted by frequency. The view shows how many times each cause was non-redundant. While it might not always be possible to eliminate non-redundant context rolls, removing redundant causes is very important because they didn't need to cause a context roll at all.

### Ways to reduce context rolls

Here are a few suggestions to minimize context rolls.

* Track state values on the CPU. Avoid setting the same state values repeatedly when they haven’t changed. For example, don't set stencil reference values before each draw unless the value changes.
* Group draws by state. For example, games can group draws based on the stencil reference they use if there are only a few unique stencil reference values. This helps minimize non-redundant context rolls.
* To minimize context rolls for passes where draw order isn’t important, like opaque passes, sort the draws by the `ContextHash` field of `D3D12XBOX_DESCRIPTOR_PIPELINE_STATE` of the PSO.
* When the order of draws can't be changed (for example, in a pass using alpha blending), you can minimize context rolls by using the `__XBOX_PRESERVE_ALL_INPUTS` compiler define. This prevents the compiler from stripping unused inputs to the shader, because changing the number of PS inputs can cause context rolls.

## Additional suggestions

Here are various performance scenarios and suggestions on how to address them.

### Match viewport and render target size

Ensure the viewport matches the render target size to avoid making full target operations, like clearing, more expensive. Instead, use placement creation to generate a smaller render target for tasks like dynamic resolution.

**Figure 31.  1080p viewport rendering into a 4K texture.**

![1080p viewport rendering into a 4K texture](xdd24-gr08-s61x.png)

Figure 31 shows an example where we’re using a 1080p viewport to render into a 4K texture. Using this setup, the fast clear eliminate takes much longer compared to using a 1080p render target for the same scene. 

### Use 2 MB pages for depth buffers

Use 2 MB pages for depth resources because they tend to perform better by reducing pressure on the *translation lookaside buffer* (TLB). The TLB is a memory cache that stores recent translations of virtual memory to physical memory. 

Allocate resources with 2 MB pages by using the `MEM_2MB_PAGES` flag and `XMemVirtualAlloc`, followed by placement resource creation with `ID3D12Device::CreatePlacedResourceX`.

**Figure 32.  PIX Pipeline view and GPU Page Info section.**

![PIX Pipeline view and GPU Page Info section](xdd24-gr08-s62x.png)

Figure 32 shows the PIX Info panel in the Pipeline view. You can check if a depth resource was allocated with 2 MB pages in the GPU Page Info section.

### Perform math on values from a constant buffer on the CPU

It's more efficient to perform math on values from a constant buffer on the CPU, rather than running the same computation for every thread in a shader. Although values in the constant buffer are loaded into scalar registers, there are no floating-point scalar instructions. As a result, the constants must be moved to vector registers and use the vector arithmetic logic unit (VALU) instructions. Tasks like computing a reciprocal or multiplying two matrices are better performed on the CPU and then passed into the constant buffer.

**Figure 33.  Example: Multiplying two matrices.**

![Example: Multiplying two matrices](xdd24-gr08-s63x.png)

Figure 33 shows an example where multiplying two matrices in the shader, instead of passing the pre-multiplied matrix in the constant buffer, results in 16 extra VALU instructions and 12 extra VGPRs.

### Convert full-screen quad PS to CS

On Xbox Series X, the shader arrays have varying numbers of Work Group Processors (WGPs). When pixels are evenly distributed across the shader arrays for a full-screen quad, the arrays that use seven WGPs complete faster, leading to a drop in GPU utilization at the end of the draw. This doesn't always happen because it depends on what the GPU is bottle necked on. Converting to a CS prevents this drop-off because writes to an unordered access view (UAV) don't have this limitation. This also provides the opportunity to move the work to asynchronous compute if appropriate. 

**Figure 34.  Optimizing full-screen graphics performance on Xbox Series X.**

![Optimizing full-screen graphics performance on Xbox Series X](xdd24-gr08-s64x.png)

Figure 34 shows a comparison between the performance of full-screen pixel shaders and compute shaders on the Xbox Series X. It demonstrates that converting full-screen draws to compute shaders can lead to better performance and efficiency in rendering full-screen graphics.

Instead of converting to a CS, you can keep the shaders as a PS and run other tasks on asynchronous compute simultaneously to fill the gap. Keeping the shader as a PS also means you can use VRS which may be more beneficial than avoiding the small performance drop at the end of the shader.

## Contact us 

Contact your Microsoft representative to schedule a GPU performance review or a tech art content review for your game.
We are also available to answer questions in the [Xbox forums](https://forums.xboxlive.com).

## Xbox Dev Days 2024 related presentations

* [Fine-Tuned loadout: optimizing Call of Duty<sub>®</sub> rendering for Xbox](https://developer.microsoft.com/en-us/games/events/devdays/en-dev-days-2024/optimizing-call-of-duty-rendering-for-xbox/)
* [Mesh Shaders: Tales from the Trenches](https://developer.microsoft.com/en-us/games/events/devdays/en-dev-days-2024/mesh-shaders-tales-from-the-trenches/)
* [Memory Optimization for Series S](https://developer.microsoft.com/en-us/games/events/devdays/en-dev-days-2024/memory-optimization-for-xbox-series-s/)

## Next steps

If you'd like to review the presentation materials related to this article, download the following files from [Xbox Developer Download Secure Data Storage (SDS)](https://www.microsoft.com/en-us/software-download/gdk).

* PowerPoint presentation: G08.EN_GPU_Performance_Tips_and_Tricks.XboxDevDays2024.pptx in Dev Days 2024 (en) Graphics Track Presentations (DD.EN.2024.05) 
* Video presentation: G08US.EN_GPUPerformanceTipsAndTricks.XDD2024.mp4 in DevDays2024-enGraphicsTrackVideos-DD.EN.2024.05

### Download the Microsoft PowerPoint presentations and videos 

1. Go to [Game Development Kit (GDK) downloads](https://www.microsoft.com/software-download/gdk).

1. Under **Select file type**, select **Conference Materials**, and then select **Confirm**.

1. Under **Select build/version number**, choose the following graphics presentations.

   * Dev Days 2024 (en) Graphics Track Presentations (DD.EN.2024.05)

   * Dev Days 2024 (en) Graphics Track Video (DD.EN.2024.05)

   * Dev Days 2024 (ja) Graphics Track Presentations (DD.JA.2024.05)

1. Select **Download Now**, and then wait for the .zip file to finish downloading.

1. Go to your local Downloads folder, and unzip (extract) the files from the compressed folder.

## See also

[rlc: Any suggestions for this section?]