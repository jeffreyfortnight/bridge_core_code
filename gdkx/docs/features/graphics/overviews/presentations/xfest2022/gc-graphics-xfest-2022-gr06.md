---
title: "XF22: Xbox Series X&#124;S common graphics problems and solutions"
description: "Describes Xbox Series X&#124;S common graphics problems and their solutions"
kindex:
- Xfest summaries
- Xfest 2022
- Xbox Series X|S graphics problems and solutions
- Xbox Series X|S optimizations
- Xbox Series X|S performance
- Xbox Series X|S graphics modes
- Xbox Series X|S memory problems and solutions
- Xbox Series X|S performance problems and solutions
- Xbox Series X|S troubleshooting
- dynamic resolution scaling
- DRS
- GPU
- Async compute
- Variable-rate shading
- VRS
- CPU software raster occlusion culling
- occlusion culling
- relaxed cone step mapping
- RCSM
- Parallax occlusion mapping
- POM
- LODs
ms.topic: article
permissioned-type: private
ms.date: 02/05/2025
---

# Xbox Series X&#124;S common graphics problems and solutions

This topic describes some common graphics problems that have been encountered when developing titles for Xbox Series X&#124;S and provides their solutions. The goal is to help you build the best Xbox Series X&#124;S games possible.

> [!NOTE]
> This information was current as of April 2022. Several features have changed or been updated since then. 
<!---
## In this topic

* [Xbox Series S performance issues](#lockhart-performance)
* [Xbox Series S RAM: Problems and solutions](#lockhart-ram)
* [Xbox Series X performance issues](#anaconda-performance)
* [Conclusion](#conclusions)
* [Next steps](#next-steps)
* [See also](#see-also)
--->
<a id="lockhart-performance"></a>

## Xbox Series S performance issues

<a id="lockhart-performance-01"></a>

### Trim mesh level of details for Xbox Series S

In Xbox Series consoles title performance reviews, mesh level of details (LODs) selection is a common issue.  
Xbox Series X has more than twice the geometry throughput of Xbox Series S because Xbox Series X has twice the hardware units that are running at a higher clock speed. 
In addition, Xbox Series S typically runs at a lower resolution. 
The Advanced Technology Group (ATG) frequently sees problems with geometry throughput, small-area culling, and rasterization efficiency because of over-tessellated meshes on Xbox Series S. 
Variable-rate shading (VRS) doesn't benefit single pixel triangles. 
Dropping the top mesh LOD, when possible, helps considerably with RAM use. 
Similarly, tune the LOD selection for DirectX Raytracing (DXR) so lower levels of detail are used more often.

### Software tone mapping and a second display plane

A second display plane shouldn't be overlooked on Xbox Series consoles games, despite requiring more RAM. 
Fixed hardware, including TVs, can do tone mapping. 
A custom tone mapper might have higher visual quality, but the GPU and memory gains from using the hardware might offer a better choice on Xbox Series S, and possibly Xbox Series X. 
A second display plane can be used for the UI on Xbox Series consoles, even with High Dynamic Range (HDR). 
Gamma-correct blending is another tone-mapping option on Xbox Series X and Xbox Series S consoles. 

For more information, download and review the following presentations from [Xbox Developer Download Secure Data Storage (SDS)](https://www.microsoft.com/en-us/software-download/gdk). 

* Harnessing the Power of the Xbox Series X&#124;S HDR and Display Hardware (Xfest 2022) 
* Xbox Series X&#124;S GPUs Best Practice (Game Stack Live 2021) 

For download instructions, see [Download the Microsoft PowerPoint presentations and videos](#gdk-graphics-presentations). 

For more information about tone mapping, see the HDRAutoToneMapping sample in the [Microsoft GDK console samples](gdk-samples-list.md#graphics).

### 4K output on Xbox Series S

Software upscale from 1080&ndash;1440p to 2160p can cause issues. 
This is expensive on Xbox Series S in memory and GPU compute power for little visual benefit.
We recommend 1440p maximum dynamic resolution with software upscale to 1440p when needed. 
Let the hardware do the upscale to 2160p when a game is connected to a 4K TV, or downscale from 1440p to 1080p when connected to a 1080p TV. 
It's often possible to achieve a 0.75 millisecond (ms) or more savings by lowering the output resolution to 1440p versus 4K on Xbox Series S.

A 1080p heads up display (HUD) can be sufficient. 
Some TVs have a native resolution of 1080p. 
On a 4K TV, the hardware upscale produces a satisfactory result by exactly doubling the resolution.  
Consider having your UX team work on source assets at 1920 &#215; 1080p. 

3D rendering at a higher resolution than the HUD isn't an issue if a second display plane is used,  
but again, there is an increased memory cost to using a second display plane.

### Half/quarter rate HUD update?

When your title renders at 60 Hertz (Hz) or 120 Hz on Xbox Series S, consider rendering the HUD to a second display plane at 30 Hz. 

### Bank rotation is a bigger benefit on Xbox Series S than Xbox Series X 

Bank rotation by using multiple render targets dates back to the Xbox One era, but it isn't a significant optimization on Xbox Series X. 
However, for Xbox Series S, it's something to consider, for example, for rendering to geometry buffers (g-buffers). 
The API is the same as on Xbox One, so consider reviewing the Bank Rotation sample at [Microsoft GDK console samples](gdk-samples-list.md#graphics). 

### Don't assume that your Xbox Series X DRS regulator settings also work for Xbox Series S

Dynamic resolution scaling (DRS) regulators are often tuned for Xbox Series X. 
However, these regulators might behave differently on Xbox Series S. 
Tune and check your DRS scaling for the two different GPUs. 
You might not be dropping frames on Xbox Series S, but you also want to ensure that you aren't wasting GPU resources.

### Drop settings before you reduce resolution

Consider dynamically dropping settings before reducing resolution on Xbox Series S, particularly for a 60 Hz mode. Xbox Series S is typically already at a lower resolution of 1440p or less.

A resolution drop from 1440p to 1080p on Xbox Series S is more noticeable than dropping from 4K to 1600p on Xbox Series X. 
Additionally, the higher the resolution is kept, the more that VRS can help. 
VRS gives much better average scene performance at 1440p than if the resolution drops to 1080p or lower.

For more information, download the Forza Horizon 5 case study in GR06_Xbox Series X&#124;S Common Graphics Pitfalls and Solutions on Xbox Series X&#124;S in the Xfest 2022 Graphics Track PowerPoints from [Xbox Developer Download Secure Data Storage (SDS)](https://www.microsoft.com/en-us/software-download/gdk). 

### Oversubscribed GPU, undersubscribed CPU?

The CPU cores on Xbox Series S are powerful, almost at the same level as those on Xbox Series X. 
This is different from the previous Xbox One family consoles. 
They had comparatively weak CPU cores. 
The Xbox Series S CPU has been optimized by moving some CPU tasks to the GPU. 
Now that the CPU is more powerful, consider moving these tasks back to the CPU.

By using advanced vector extensions (AVX/AVX2) 128-bit and 256-bit instructions, the CPU is capable of updating particle systems, frustum calling, and occlusion culling. 
If you're creating your own raytracing system, consider doing the acceleration structure update on the CPU along with CPU skinning. 

### AMD FSR 2 and VRS

We have observed that AMD FSR 2 technology does a good job of cleaning up the VRS *squares* artifact, allowing titles to be more aggressive with VRS and improved performance without a noticeable drop in quality.

### CPU software raster occlusion culling 

At the 2013 Game Developers Conference, Intel presented a talk and demo on software occlusion culling. 
Since then, new articles about masked occlusion culling from Intel have superseded the earlier presentation. 
These articles are as follows. 

* [Masked Occlusion Software Culling](https://www.intel.com/content/www/us/en/developer/articles/technical/masked-software-occlusion-culling.html)
* [Merging Masked Occlusion Culling Hierarchical Buffers for Faster Rendering](https://www.intel.com/content/www/us/en/developer/articles/technical/merging-masked-occlusion-culling-hierarchical-buffers-for-faster-rendering.html)

The source code for both articles is licensed under Apache 2.0 and is available on GitHub at <https://github.com/GameTechDev/MaskedOcclusionCulling>. 

We recommend this implementation for its easy integration and a clean and simple API.

<a id="lockhart-ram"></a>

## Xbox Series S RAM: Problems and solutions

### Unnecessary resources for mip or top mesh LOD

Consider not loading the top mipmap and/or your top mesh LOD.
These consume considerable memory. 
The top mipmap in particular might not be referenced on Xbox Series S because of the lower rendering resolution.
Because Xbox Series S has half the vertex throughput that Xbox Series X does, removing the top mesh LOD and trimming the LOD swap distances for the lower resolution is a good idea.

In addition, ensure that assets that are specific to Xbox Series X are packaged separately. 
For information, see [Intelligent Delivery](../features\common\packaging\overviews/intelligentdelivery.md). 

### Refine your shadow maps

Consider using one less shadow cascade and reduce the shadow distance slightly. 
Another option is to use lower resolution maps. 

### RAM as a cache? Are titles effectively leveraging the NVM Express drive speed?

Consider using just-in-time streaming and Sampler Feedback to reduce texture memory. 
A test on how much RAM a title on Xbox Series S uses showed that for a 60 Hz game, the theoretical maximum that Xbox Series S can address is 3.7 GB per frame. 
This is less than half the available RAM. 

Most of the 60 Hz games that we tested showed that they access less than 2 GB per frame, with much of this bandwidth used to access the same render targets.  
Some g-buffers and lit result buffers were accessed multiple times. 

The result of this test showed that a maximum of about 15 percent of available RAM is accessed in a 60 Hz frame.

### Aliasing render targets

We recommend aliasing render target physical pages, the same as was done on Xbox One S, to obtain maximum benefit from ESRAM.
PIX has a memory timeline of available physical pages that function the same as an ESRAM viewer does.

### Prefer relaxed cone step mapping and parallax occlusion mapping to real geometry

Based on our experience with Gears 5 and other titles, we recommend that you use relaxed cone step mapping (RCSM) and parallax occlusion mapping (POM) as a best practice for the Xbox Series consoles. 
These techniques provide the illusion of increased geometric fidelity that can be accelerated by VRS. 
A BC4/BC5 compressed texture for RCSM consumes less RAM than real geometry vertices. 
In addition, this representation can be shared between raster and raytrace, unlike geometry that requires two different versions of geometry and RAM. 
This is also convenient for LOD creation. 

For more information on our case studies, download GR06_Xbox Series X&#124;S Common Graphics Pitfalls and Solutions on Xbox Series X&#124;S in the Xfest 2022 Graphics Track PowerPoints from [Xbox Developer Download Secure Data Storage (SDS)](https://www.microsoft.com/en-us/software-download/gdk).

### Double-buffered swap chain use

A double-buffered swap chain is an excellent technique for helping with RAM and drop performance. 
If you find you need three buffers to ensure smooth frame pacing, then there may be a problem elsewhere.
Ensure that everything else is correct, like a late transition of the swap-chain buffer. 

For more information, see the Understanding Frame Pacing and Latency with the GDKX Presentation APIs presentation from Xfest 2022 from [Xbox Developer Download Secure Data Storage (SDS)](https://www.microsoft.com/en-us/software-download/gdk). 

For download instructions, see [Download the Microsoft PowerPoint presentations and videos](#gdk-graphics-presentations). 

### Trimming driver allocations

We recommend that you trim your driver allocations on device creation because the performance savings can be substantial. 
For more information about `CREATE_DEVICE`, see [D3D12XBOX_CREATE_DEVICE_PARAMETERS](https://developer.microsoft.com/games/xbox/docs/gdk/d3d12xbox_create_device_parameters_xs). 

The driver uses different defaults for Xbox Series S and Xbox Series X. 
RAM can be reclaimed by disabling DirectX Raytracing (DXR), scratch, tessellation, and geometry shaders (GS). 
Frequently, games don't change the defaults.
As a result, they miss a significant opportunity for memory reduction. 
It's easy to determine how much RAM is being allocated on device creation by checking the debug output.

We recommend that your shaders don't use scratch RAM. 
Instead, use the shader compiler to define the scratch limit to 0 bytes and remove the scratch allocation at device creation. 
As a result, a compile error occurs if you try to use scratch. 
In addition, you might consider using the [SPILL_TO_LDS](../tools\tools-console\shadercompiler/dxc-xbox-defines.md) flag. 

[__XBOX_ENABLE_SPILL_TO_LDS](../tools\tools-console\shadercompiler/dxc-xbox-defines.md)

[__XBOX_PER_THREAD_SCRATCH_SIZE_LIMIT_IN_BYTES = 0 ](../tools\tools-console\shadercompiler/dxc-xbox-defines.md)

<a id="anaconda-performance"></a>

## Xbox Series X performance issues

This section covers performance issues and their effect on Xbox Series X. 
Some of these issues are also applicable to Xbox Series S and previous Xbox consoles. 

**Figure 1.  Xbox GPU power across all consoles.**

![Xbox GPU power across all consoles](gr06-s33.png)

Figure 1 compares the clock speed of GPU power in MHz to gigaflops for all the Xbox consoles. 
The blue lines indicate the console's clock speed in MHz with a steady increase over time. 
The orange lines indicate the theoretical maximum gigaflops on the consoles. 
These lines show a more dramatic increase with the Xbox One X and Xbox Series X consoles. 
The gigaflop increase is because of increased clock speed and  more cores. 
The challenge of Xbox Series X is to keep all the GPU cores busy doing useful work. 
If they aren't, the player isn't getting the full benefits of the hardware.

**Figure 2.  A low-performance graphics capture.**

![A low-performance graphics capture.](gr06-s34.png)

Figure 2 shows a graphics capture from an anonymous first-party publisher. 
For the majority of games, downtime occurs when only some processes are running on the GPU, and what is running isn't well used. 
This occurs at the beginning or the middle of a frame. 
Figure 2 shows this in the graphics capture.

* Almost no threads are running for 0.6 ms. 
* Both vector arithmetic logic unit (VALU) and texture unit usage is about one-third of the maximum.
* A large number of segments. In this case, these are individual command buffers. 
* Many partial flushes and cache flushes with the GPU waiting to go idle.
* 1.5 ms of shader engines idle time for the entire frame or 9 percent of a 60 Hz frame.
 
The cumulative effect of these small events, insignificant by themselves, results in situations where the GPU isn't sufficiently utilized, and compute units remain idle. 

The following section covers the common causes for poor GPU utilization.

### Small dispatches and similar low utilization work

Small dispatches are a well-known issue that occurs as GPUs have got wider with more cores. 
For example, on Xbox Series S, a small dispatch of just one wave uses 0.025 percent of the Work Group Processors (WGPs). 
On Xbox Series X, only 0.009 percent of the WGPs are used.

In addition, the GPU is designed to concurrently run a lot of waves with lots of threads. 
This design is efficient at hiding memory latency. 
If you're running only a small number of waves, the GPU's ability to hide memory latency is diminished.

Frequently, these are general-purpose computing on graphics processing units (GPGPU) tasks that occur at the beginning of the frame. 
Prior to the Xbox One family, these tasks traditionally ran on the CPU, raising the possibility that they could return to the CPU in the Xbox Series consoles. 

Alternatively, if you want to remain on the GPU, run these tasks on async compute, particularly in the time leading up to, and possibly overlapping the presentation call. 

### GPU utilization and copy operations

The driver inserts its own hidden synchronization after each `Copy` or `Clear` operation, such as [CopyBufferRegion](/gaming/xbox-nda-docs/_content/gc/reference/graphics/d3d12/interfaces/id3d12graphicscommandlist/methods/id3d12graphicscommandlist_copybufferregion_public), [CopyTextureRegion](/gaming/xbox-nda-docs/_content/gc/reference/graphics/d3d12/interfaces/id3d12graphicscommandlist/methods/id3d12graphicscommandlist_copytextureregion_public), or [CopyResource](/gaming/xbox-nda-docs/_content/gc/reference/graphics/d3d12/interfaces/id3d12graphicscommandlist/methods/id3d12graphicscommandlist_copyresource_public). 
This is because the driver doesn't have any knowledge of data dependencies or possible hazards, and so it opts to be safe. 
However, this caution  causes significant serialization of GPU work and the WGPs don't have enough work. 
However, 99 percent of the time the work is safe to execute in parallel.

We frequently see calls using only a fraction of the console's bandwidth, and the WGPs are idle. 
The GPU could be doing 3,000&ndash;6,000 floating-point operations instead of waiting on a 4-byte copy to finish. 

For copies, there are two solutions.

1. Write your own compute shader where every threadgroup has a different copy operation reading from the buffer. 
If you have a large copy, you can split it into several buffer entries by using multiple threadgroups.

1. Move the task to direct memory access (DMA) on the copy queue.

### ClearRTV/DSV/UAV and DiscardResource

Clear calls are another situation where the driver must complete the operation before allowing a queue to proceed. 
On Xbox One, there is also a heavy cache flush. 

As a solution, write your own clears directly, ideally with DMA or async compute. 
For example, if you have long runs of [ClearUnorderedAccessViewUint](/gaming/xbox-nda-docs/_content/gc/reference/graphics/d3d12/interfaces/id3d12graphicscommandlist/methods/id3d12graphicscommandlist_clearunorderedaccessviewuint_public) calls, you could have a compute shader (CS) where every threadgroup performs a different clear. 
Break large clears into multiple buffer entries to use all the bandwidth. 

### Small draw calls

Small draw calls can occur when a game doesn't issue enough vertices and draw calls to keep all the compute units busy. 
They might also occur when the command process is limited because there are too many bindings per draw call.

Solutions include the following:

* Interleave the small draw calls with draws that take a long time.
* Run something else on async compute at the same time.
* Decrease the number of descriptor tables set per draw calls.
* Optimize your frame, increasing internal resolution, because this increases the number of pixels each draw call outputs 

### Vertex throughput is limited

If your vertex throughput is limited, you should do one or more of the following:

* If this is your depth pre-pass, evaluate if it's advantageous on the Xbox Series consoles. 
You might also consider downgrading from a full depth pre-pass to a partial pre-pass or consider investing CPU cycles on front-to-back ordering by splitting the scene into several depth partitions. 
However, you should still avoid small draw calls. For example, if you have four depth partitions, and one or more of these has a very low instance count, consider merging them into less than four draw calls.

* Ensure your vertex shaders (VSs) are as simple as possible for depth-only rendering. 
Don't use a pixel shader unless it's for alpha testing and then only if it does the minimum of work. 
Ensure that the vertex shader isn't exporting unused parameters.

* Consider if you could do better occlusion culling. 

* Consider using mesh shaders to remove an input assembler bottleneck and perform enhanced culling. 

* Consider using async compute to run a task that puts unused WGP resources to good use. 
For example, by rendering the g-buffer or depth pre-pass first, you can do other work, like screen space ambient occlusion (SSAO) on async compute, while the graphics queue renders shadows. 

### Suboptimal batching

Try to improve batching resource transitions, particularly [ResourceBarrier](/gaming/xbox-nda-docs/_content/gc/reference/graphics/d3d12/interfaces/id3d12graphicscommandlist/methods/id3d12graphicscommandlist_resourcebarrier_public) and [ResolveQueryData](/gaming/xbox-nda-docs/_content/gc/reference/graphics/d3d12/interfaces/id3d12graphicscommandlist/methods/id3d12graphicscommandlist_resolvequerydata_public), by batching as much as you can. 

### ExecuteIndirect(0)

[ExecuteIndirect](/gaming/xbox-nda-docs/_content/gc/reference/graphics/d3d12/interfaces/id3d12graphicscommandlist/methods/id3d12graphicscommandlist_executeindirect_public) with a zero-count is a common problem. 

This is usually due to GPU culling. 
WGPs are frequently drained of work when the GPU encounters multiple consecutive zero-count draws.
The following can help resolve this issue.

* Typically, the best solution, but only on Xbox, is to build an indirect buffer that contains pipeline state object (PSO) sets and their descriptor tables. 
When all objects are culled you can compact the indirect buffer, to remove the PSO set, resource bindings and draw call.
For more information, see the [Build your own bundles](gdk-samples-list.md#graphics) sample. 

* Consider moving some or all of the culling back to the CPU. 
For example, a hybrid approach where frustum-culling runs on the CPU while occlusion runs on the GPU.

* Exploit the temporal coherence of frames by using a frame's count to order the next frame's draws. 
For example, if you know the count from the last frame and you generated zero number of visible instances for that frame, it will probably also be zero for the next frame. 
As a result, you can interleave the non-zero and zero counts.

### Context rolls

A context roll is generated when one or more context registers need to change. 
A stall occurs when a state change is needed and there is no free context because all contexts are still used by previous draw calls.
In PIX, a counter was added that shows the time that was taken when the draw couldn't proceed because it was waiting on a free context. 
This doesn't mean that the counter is non-zero, you are wasting performance. 
You need check the WGPs to see if they are becoming under-utilized during such times as a context roll stall occurs.

**Figure 3.  Context rolls.**

![Context Rolls](gr06-s44.png)

Figure 3 shows a context stall in PIX.

In figure 3, blue items indicate a changed register. 
Red items indicate that the register is set but hasn't changed. 
Look for a context roll by checking the GPU state and follow the blue items under context. 

Common situations that cause context rolls include the following:

* A change in the supplied shader variable (SV). In figure 3, this is 'SV_POS.xy'. 
* A change to the number of interpolators. 
* A change to back-face culling or setting stencil references. Note that stencil references aren't filtered. You need to filter out redundant calls on Xbox in the title code that might be different to some PC drivers. 

Solutions for context rolls include the following:

* Sorting CPU submission by using `pso->m_Packet.Descriptor.ContextHash`. If the context register hashes match, the command processor won't roll a context. 
* Use interpolators instead of SVs. 
* Minimize change in the interpolator count by packing them. 
* Prevent the shader compiler from stripping unused interpolators. 

### CopySource and common state with delta color compression surfaces

Avoid using `CopySource` and going into common state with delta color compression (DCC) surfaces. 
This is because the driver must assume that a copy might use the DMA. 
This forces a decompression, even when textures are compatible.

The solution is to use your own copy shader to make a copy by using the Unordered Access View (UAV) or Shader Resource View (SRV) state as the source. 
There won't be a DCC decompression when the textures are compatible. 

### Prefer to stay in UAV state instead of UAV to SRV transition

You will need to use a UAV barrier, to ensure two dispatches with a data dependency don't overlap in time.
When one dispatch finishes, the next one is started. 
There's no cache action.

### Wave64 mode

Wave64 is the default mode for the Xbox Series consoles in part because it eases porting from Xbox One. 
However, unless you're exploiting a cross-lane intrinsic or local data-store (LDS), you might prefer Wave32 for the following reasons. 

* Sometimes the GPU has enough resources for an odd number of Wave32s, but only an even number of Wave64s. 
For example, the GPU could run four Wave64s or nine Wave 32s.
* Wave32 can perform better in divergent workflows than Wave64. 
If 32 threads take the same branch, but 64 threads diverge, wave32 is a benefit.
* Wave32 might be more efficient for a given render target size. 
With DRS, you might have several odd sizes that can't be divided by 8. 
In this case, running 8 &#215; 4 threads will have fewer dead threads when compared with Wave64. 
For example, threads that are processing pixels outside of the render target areas.

Consider making [__XBOX_ENABLE_WAVE32](../tools\tools-console\shadercompiler/dxc-xbox-defines.md) the default for at least VS and PS, and then look carefully at your compute shaders. 
Are they safe to run as Wave32? 
If so, try Wave32 and see if there is a performance benefit. 
Ensure that you trim your thread group sizes to match the render target dimensions, with the minimum number of off-render target threads.

### What is this Pixel Shader doing?

**Figure 4.  A unique step in pixel shader wave occupancy in PIX for Xbox Series X.**

![A unique step in pixel shader wave occupancy in PIX for Xbox Series X](gr06-s48.png)

Figure 4 shows a unique step in pixel shader occupancy in PIX. 
This only occurs on the Xbox Series X console. 
In addition, it only happens with full screen, VALU-limited PS, where none of the pixels have failed their pretests. 

**Figure 5.  Imbalanced shader arrays.**

![Imbalanced shader arrays](gr06-s49.png)

This unique step is caused by imbalanced shaders arrays.

Figure 5 shows this imbalance. 

Xbox Series X has four shader arrays (SAs). 
Two of these have seven WGPs, while the other two have six.
The screen area is divided into four parts with one-quarter for each SA. 
The two SAs that have more compute units finish before the other two, producing this step in pixel shader wave occupancy seen in PIX.

A solution to this unique step is to run something else at the same time by using async compute. 
You could combine your pixel shader with another shader that isn't VALU limited. 
You might also consider turning the full screen pass into a compute shader. 

VRS can also help because different portions of the screen with run at different shading rates with different pixel shader loads.

### Depth Decompress

A depth decompress can cause the WGPs to idle while the fixed hardware does the decompress operation.

One attractive solution is to use a compute shader to read compressed depth, and then write it to another surface. 
The shader can run on async compute, freeing up time on the graphics queue. 
The decompression shader can also perform additional actions on depth, for example:

* Transform reverse Z to linear forward Z.
* Write out half resolution Z.
* Compute the Z range of light tile culling.

Doing this task in one pass with one shader removes the memory round trip. 
You can also leave the depth compressed for subsequent rendering and save bandwidth for things like transparencies.

For the source code for this solution, see the [VRSandSparseLighting](gdk-samples-list.md#graphics) or [HiZDecode](gdk-samples-list.md#graphics) samples . 

A second solution, new to AMD RDNA 2 and the Xbox Series consoles, is texture-compatible depth. 
The driver doesn't issue a decompress for texture-compatible depth unless you specify `COPY_SOURCE/COMMON`, when it must assume you might use the DMA for the copy. 

Texture-compatible depth limits the number of depth planes to four, therefore it can be a disadvantage on any complex surface, like main scene depth, or your most zoomed-out shadow cascade. 
However, it can be an advantage in low complexity shadow maps that have less detail or local lights. 
For this reason, you should always time your changes.

You can use both solutions as needed. 
For example, you can use compute shaders when you have high complexity depth or use texture compatible depth when you have low geometric complexity. 

### Fast clear eliminate

Fast clearing of the color surface is achieved by only clearing a small meta-data surface, the [CMask](../features\graphics\overviews/cmask-decoding.md). 
When a triangle is first rendered to a tile, the color block fills in non-covered pixels in that tile with the clear color. 

When rendering is finished and the surface is going to be read, a Fast Clear Eliminate (FCE) is performed to propagate the clear color to any tiles the rasterizer didn't access, for example, the sky. 
The cost of the FCE varies, depending on how many tiles were untouched, but there is also a constant cost of traversing the `CMask`.

You can avoid FCE use  by using texture-compatible DCC. 
You'll still get a fast-clear. 
However, there's no decompression cost for SRV/UAV state transition except if you use `COPY_SOURCE/COMMON`. 

Although you have a texture-compatible DCC, you might prefer using `CMask` because it also works on Xbox One. By manually decoding `CMask` you can achieve a bigger saving in bandwidth and possible VALU as well.

To do this, skip the FCE by using the preserve color compression flag. 
A compute shader then processes `CMask` and builds two `ExecuteIndirect` calls. 
The computer shader generates a list of tiles that the rasterizer touched, and a list of tiles that are clear. These are consumed by two different shaders using `ExecuteIndirect` with the two different tile counts.
The advantage here is that one shader can skip reading the clear tiles, and therefore also skip any processing that would have been done on the value read, which is the clear color. 
This achieves not only a bandwidth saving, but a saving on VALU, which texture-compatible DCC doesn't achieve, but the *CMask technique* requires more work on the part of the developer.

The [CMaskDecode sample](gdk-samples-list.md#graphics) can help you with this technique.

### Too much metadata?

Too much metadata can be a problem. 
For example, if you have a `CMask` for each g-buffer or DCC per g-buffer, you can exceed the limited out of cache memory for metadata.
This is best avoided. 

Typically, `CMask` is effective on sparse targets where you don't write to every pixel. 
For example, the game's UI. 
We recommend checking that DCC benefits you. 
Most g-buffers don't require clearing unless you're using DCC or multisample antialiasing (MSAA), in which case you must clear them.

If you're using `CMask`, use just one `CMask` for multiple g-buffers. 
Ensure that you time your changes. 
Especially if DCC is used on Xbox Series S where lower resolution often means higher per-pixel variance. 
As such, DCC might not be as effective on Xbox Series S as it was on Xbox Series X.

### Bloom pyramids

Bloom pyramids are typically implemented by many small draw calls and dispatches that are doing a single downsize per iteration. 
This results in a number of memory round trips when the L2 cache size is exceeded and synchronization leads to downtime.

For Xbox One and the Xbox Series consoles, there's a [MipMapCS sample](gdk-samples-list.md#graphics) for Xbox devices that computes up to four mips in a single pass and doesn't use LDS. 
This sample uses ds_swizzle_b32 by way of the __XB_LaneSwizzle intrinsic on Xbox One and the Xbox Series consoles. 
However, the sample isn't portable to PCs, and it only computes to RGBA. 
Adapt it from RGBA to RGB as needed.

You can also use the AMD FidelityFX Single Pass Downsampler (SPD) that's available at <https://github.com/GPUOpen-Effects/FidelityFX-SPD>. 
The SPD provides an AMD RDNA-optimized solution for generating up to 12 mip levels of a texture. 
This version uses `QuadReadAcross` instructions for shader model 6 (SM6) wave operations and LDS. 
The SPD also has a fallback for older GPUs.

#### On-chip reduction

The following table shows that a single Wave64 can go from a 4K resolution to 135p on-chip without using group-shared memory. 

| Mip | Resolution | Computation |
|--------|-----------|----------------------------------------------------------------|
| Mip 0  | 3840 &#215; 2160 | Source image loaded in memory.                                 |
| Mip 1  | 1920 &#215; 1080 | Computed by using a bilinear filter. All 64 threads have unique values.|
| Mip 2  | 960 &#215; 540   | 8 x 8 threads averaged with a crossbar. 4 x 4 threads write.      |
| Mip 3  | 480 &#215; 270   | 4 x 4 threads averaged with a crossbar. 2 x 2 threads write.      |
| Mip 4  | 240 &#215; 135   | 2 x 2 threads averaged with a crossbar. Only one thread writes.|

Mip 1 is computed by using a bilinear filter.
Subsequent mip levels are computed by using the crossbar to share data, and each wave does progressively fewer writes. 
This eliminates 10.5 MB in data loaded. 
You get four less `ResourceBarrier` calls. 
One more mip level can be produced when using a 8 x 8 threadgroup with Wave64, compared to a 8 x 4 threadgroup that is using Wave32. 
It's possible, of course, to use an 8 x 8 threadgroup with Wave32, but the shader becomes more complicated.

Because the MinMip map shader is bandwidth-limited, consider using Morton ordering of waves within a threadgroup.

For more information about 2 x 2 CS quads from ThreadIndex, see Martin Fuller's blog post [Compute Shader thread index to 2D coordinate](https://martinfullerblog.wordpress.com/2023/02/01/compute-shader-thread-index-to-2d-coordinate/) or download GR06_Xbox Series X&#124;S Common Graphics Pitfalls and Solutions on Xbox Series X&#124;S in the Xfest 2022 Graphics Track PowerPoints from [Xbox Developer Download Secure Data Storage (SDS)](https://www.microsoft.com/en-us/software-download/gdk).

For more information about compute shaders, see the [Optimizing Compute Shaders for L2 Locality using Thread-Group ID Swizzling](https://developer.nvidia.com/blog/optimizing-compute-shaders-for-l2-locality-using-thread-group-id-swizzling/) presentation from NVIDIA.

<a id="conclusions"></a>

## Conclusion

Consider these key points when you develop a game for the Xbox Series consoles.

**Take full advantage of the GPU.** 

* Keep the WGP units productive and performing useful tasks.

* **Take full advantage of the CPU cores**
  * Potential for helping the GPU by moving processes back to the CPU.
  * CPU raytrace acceleration structure update.
  * Software occlusion culling.

**Xbox Series S isn't just a lower resolution version of Xbox Series X.** 

* Tune your graphics settings and DRS regulator for Xbox Series S.
* Player feedback indicates that the 30 Hz 1080-1440p DRS range works well.
* Sub-1080p resolution in 60 Hz mode works well.
* Don't load the top mesh LOD and top mip. Ideally, store these Xbox Series X only packages to avoid wasting drive space on Xbox Series S.
* Take advantage of  the powerful Xbox Series S CPU.

* **Async compute is increasingly important.**
  * As GPU bandwidth increases on consoles and desktops, async compute becomes increasingly important to keep processes running efficiently and the compute units busy. 
  * Overlapping frames is difficult, but it can improve performance. 

* **Small work items have higher performance costs, with more Single Instruction Multiple Data units going idle.** 
  * Take time to address the following potential issues.
    * Small dispatches and draw calls.
    * Occluded geometry and zero-count `ExecuteIndirect` calls.
    * Cache flushes and partial flushes/per command list overhead.

* **You can do clears and copies better than the driver does them.**
  * One CS dispatch for multiple copies or clears.
  * Use DMA and async compute.

<a id="next-steps"></a>

## Next steps

If you'd like to review information from the presentation materials that are related to this overview, download the following files from [Xbox Developer Download Secure Data Storage (SDS)](https://www.microsoft.com/en-us/software-download/gdk).

* Slide deck: GR06_Xbox Series X&#124;S Common Graphics Pitfalls and Solutions on Xbox Series X&#124;S.pptx in Xfest 2022 Graphics Track PowerPoints (Xfest2022GfxPPTs.zip)
* Video presentation: GR06.mp4 in Xfest 2022 Graphics Track Videos (Xfest2022GfxVids.zip)

<a id="gdk-graphics-presentations"></a>

### Download the Microsoft PowerPoint presentations and videos 

1. Go to [Game Development Kit (GDK) downloads](https://www.microsoft.com/en-us/software-download/gdk).

1. Under <b>Select file type</b>, select **Conference Materials**, and then select **Confirm**.

1. Under <b>Select build/version number</b>, choose one of the following graphics presentations.

   * Xfest 2022 Graphics Track PowerPoints

   * Xfest 2022 Graphics Track Videos

1. Select <b>Download Now</b>, and then wait for the .zip file to finish downloading.

1. Go to your local Downloads folder, and then unzip (extract) the files from the compressed folder.

<a id="gdk-graphics-samples"></a>

### Download the GDK console samples mentioned in this topic

1. Go to [Game Development Kit (GDK) downloads](https://www.microsoft.com/en-us/software-download/gdk).

1. Under <b>Select file type</b>, select **GDK**, and then select **Confirm**.

1. Under <b>Select build/version number</b>, choose the most recent **Microsoft GDKX (Sample only)** option.

1. Select <b>Download Now</b>, and then wait for the .zip file to finish downloading.

1. Go to your local Downloads folder, and then unzip (extract) the files from the compressed folder.

1. Select **GDKSamples** > **Graphics**. Search for the sample.


<a id="see-also"></a>

## See also

[Xbox Series X&#124;S graphics feature overviews](../features\graphics\overviews/gpu-overview.md) 

[D3D12 Enhanced Barriers](../features\graphics\overviews/enhanced-barriers.md)


