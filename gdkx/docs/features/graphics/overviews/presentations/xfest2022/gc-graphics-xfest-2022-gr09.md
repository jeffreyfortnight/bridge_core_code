---
title: "XF22: Best practices for raytracing on Xbox Series X&#124;S"
description: "Describes best practices for raytracing on Xbox Series X&#124;S"
kindex:
- Xfest summaries
- Xfest 2022
- Best practices for raytracing on Xbox Series X&#124;S
- raytracing
- ray tracing
- DXR
- DirectX Raytracing
- XDXR
- BVH
- BVH builder
- BVH compression
- Treelet Reconstruction
- TAPU
- Occupancy
- RTPSO
- Raytracing Pipeline State Objects
- DXIL
- PIX
ms.topic: article
permissioned-type: private
ms.date: 02/05/2025
---

# Best practices for raytracing on Xbox Series X&#124;S

This topic describes the best practices for raytracing on Xbox Series X&#124;S.

Raytracing has been a viable rendering technique on Xbox Series X&#124;S for over a year, and a lot has been learned about achieving maximum performance with Xbox hardware. 
This topic summarizes the important things that we've learned and provides tips, tricks, and best practices to develop high-quality raytracing-enabled games on Xbox Series X&#124;S.

> [!NOTE]
> This information was current as of April 2022. Several features have changed or been updated since then. 
<!---
## In this topic

* [Raytracing on Xbox Series X&#124;S](#raytracing-on--term-scarlett)  
* [Runtime BVH builder](#runtime-bvh-builder)  
* [Offline BVH builder](#offline-bvh-builder)  
* [BVH compression](#bvh-compression)  
* [DXR 1.0 + extensions](#dxr-10--extensions)
* [Inline raytracing](#inline-raytracing)
* [Occupancy](#occupancy)
* [Offline RTPSO](#offline-rtpso)
* [PIX](#pix)
* [Summary](#summary)
* [Next steps](#next-steps)
* [See also](#see-also)
--->
<a id="raytracing-on--term-scarlett"></a>

## Raytracing on Xbox Series X&#124;S

We've seen great adoption of the raytracing functionality on the Xbox Series consoles. 
Today, more than 20 titles ship with raytracing support on Xbox Series X. 
Several of those titles have gone on to support raytracing on Xbox Series S. 
Simple effects like shadows and ambient occlusion are common and some titles have also implemented reflections and global illumination.

At Xfest 2019, the November 2019 GDK had just shipped and no titles were running with raytracing. 
At the end of 2020, there were only three titles running on the August 2020 GDK. 
Since then, a number of improvements have been made to the runtime. 
We now have a much better understanding of what it takes to get good raytracing performance on our consoles.

<a id="runtime-bvh-builder"></a>

## Runtime BVH builder

The *runtime BVH* (bounding volume hierarchy) *builder* runs on the GPU, so it's consuming GPU time that would otherwise be used for rasterization or raytracing. 
To date, all titles use the runtime BVH builder for building their Top-Level Acceleration Structure (TLAS). 
These do full rebuilds for every frame, so don't try to update a TLAS. 
For Bottom-Level Acceleration Structures (BLAS), about half the titles still use the runtime BVH builder for static geometry. 
The other half uses the offline BVH builder. 
For dynamic geometry, all titles continue to use the runtime BVH builder because it's the only option.

The build-time performance of the runtime BVH builder is excellent out of the box. 
It was benchmarked against NVIDIA and AMD GPUs on PC and yields great performance. 
Developers said that they wanted an explicitly batched build API where multiple acceleration structures are built concurrently for better GPU performance.
The feedback from developers is that performance has increased by at least 10 times if not 20 times. 
To understand where those speed increases come from, it's important to understand how the runtime BVH builder works.

Building a BVH isn't a single dispatch, or even two dispatches. 
It's a series of many dispatches, all running back-to-back with unordered access view (UAV) barriers in between them. 
By providing all your bottom-level builds in a single API call, they can be scheduled more efficiently and reduce the number of UAV barriers across that phase.

**Figure 1.  Slide 8.**

![Slide 8](GR09-S08.png)

Since Xfest 2019, we changed the way traversal works. 
Quads are the basis for how BLAS stores geometry. 
At the previous Xfest, triangle 2 (Tri2) and triangle 3 (Tri3) from the AMD node were still being used and were provided in the hardware as shown in figure 1. 
Some sideband metadata was stored within the BVH that was loaded explicitly during traversal. 
By forgoing the use of Tri2 and Tri3, vertex 4 can now store geometry metadata. 
Now, when access to this data is needed, it's more likely to be in the cache and gives better performance.

This was primarily a performance optimization, but it came at the expense of slightly larger BLAS in memory than if Tri2 and Tr3 were used. 
The runtime builder forms quads from pairs of adjacent triangles in the list. 
The first thread checks if the first and second triangles form a quad, the second thread checks the third and fourth triangles, the third thread checks the fifth and sixth triangles, and so on. 
Each thread is checking whether the *N*th and *N*th+1 triangles can form a quad and therefore make use of Tri0 and Tri1 in a leaf node.

**Figure 2.  Slide 10.**

![Slide 10](GR09-S10.png)

In the diagram on the left in figure 2, the two triangles don't share an edge, so they don't form a quad. 
In the middle, there are two triangles that form a quad. 
They approximate a rectangle and it's a suitable quad. 
On the right side, the two triangles form a quad. 
However, the inflation of the containing AABB is too significant. 
This would be rejected as a quad and instead would, have a single triangle in each node.

The allowable box inflation tolerance is controlled by the quad-forming threshold. 
The larger the threshold, the more aggressively the attempt is to form quads from those two triangles. 
This produces smaller BVHs because there are fewer triangle nodes, but it comes at the expense of lower performance traversal. 
Conversely, if you set the threshold low, you will only quadify two triangles. 
If they approximate the shape of a rectangle or a quad, that produces larger BVHs but does potentially improve traversal performance.

Using async compute for building your BVHs isn't required, but it's a great performance win. 
Many of these builds, top-level in particular, don't use the full width of the GPU, especially on Xbox Series X with its 26 WGPs/52 CUs. 
By running the batch build API and async compute, you can effectively hide the cost of most of your BVH building. 
In the case of one title, the developers built a 1.5 millisecond TLAS, almost for free, by moving it to async compute. 
If it is possible to start building acceleration structures much sooner than they are needed in the frame, they could be ideal candidates for asynchronous compute.

The top-level and bottom-level builds have a series of flags on them that you'll be familiar with from working on PC. 
In the build, those flags control two different systems. 
One is how aggressively the FP16 AABB's are used in the BVHs. 
The second is how much the process called *treelet reconstruction* is performed on the BVH. 
These two things are configurable by using the batched [BuildRaytracingAccelerationStructureBatched2X](/gaming/xbox-nda-docs/_content/gc/reference/graphics/d3d12_xs/interfaces/ID3D12GraphicsCommandList6/methods/id3d12graphicscommandlist6_buildraytracingaccelerationstructurebatched2x) API.

It's important to understand that the AMD RDNA 2 GPU supports both FP16 AABBs and FP32 AABBs. 
This isn't an all or nothing decision. 
The build has BVHs with FP16 and FP32 AABBs in a single BVH. 
The FP16 AABBs are half the size of the FP32 AABBs, which improves cache hit rates. 
They must be conservatively inflated to ensure that they contain all the geometry within them. 
Quantization from FP32 to FP16 makes those boxes bigger, depending on the values. 
This is configurable by using the FP16 box inflation threshold member and the [FP16BoxInflationThreshold](/gaming/xbox-nda-docs/_content/gc/reference/graphics/d3d12_xs/structs/d3d12xbox_build_raytracing_acceleration_structure_params1) API. 
The lower you set this threshold, the more FP32 boxes are used. 
More memory is used for those BVHs. 
However, the tighter bounds give faster traversal performance. 
Conversely, if you set that threshold high, it uses more FP16 AABBs, uses less memory, the bounds are looser, and the traversal performance is lower.

### Treelet reconstruction

The runtime builder uses linear BVH (LBVH). 
It's easy to parallelize and is a good candidate for implementation on the GPU. 
In its raw form, the quality of an LBVH can be poor. 
To improve the quality of these BVHs, a post-treelet reconstruction process is run. 
If you're interested in the details, see [Fast Parallel Construction of High-Quality Bounding Volume Hierarchies](https://research.nvidia.com/sites/default/files/pubs/2013-07_Fast-Parallel-Construction/karras2013hpg_paper.pdf). 
This process permutes subtrees of the BVH to improve the surface-area heuristic. 
That in turn improves performance of the traversal.

### Top-level Acceleration Structure Pull Up (TAPU)

Another option on the runtime BVH order as it relates to TLAS, is *Top-level Acceleration structure Pull Up (TAPU)*. 
In TLAS there are large and overlapping instance bounds. 
Cameras are often inside instances, so ray origins are inside instance bounds. 
As a result, it becomes difficult for the traversal code to follow the best path through the BVH when doing the traversal. 
The hardware tests the ray against four boxes simultaneously and returns those four hits in sorted distance. 
If the rays are inside all four boxes, the distance to the intersection in all cases is zero. The order returned is unknown, but you need instance bounds that are a tight fit to the geometry. 
This is where TAPU optimization applies and improves the situation.

**Figure 3.  Slide 17.**

![Slide 17](GR09-S17.png)

Figure 3 shows a structure of a series of traffic lights that are mounted on a vertical pole that hangs off a horizontal pole. 
On the left side, the dotted blue boxes are the instance bounds. 
This entire structure is a BLAS and are the instance bounds. 
There is space for the rays to pass through the bottom in empty space. 
On the right side, there isn't.

**Figure 4.  Slide 18.**

![Slide 18](GR09-S18.png)

In figure 4, the top instance is encompassed in a single box. This goes into the first level of the BLAS. 
You can also go down two levels and look at the first 16 boxes as shown in the lower illustration. 
Those boxes are pulled out, and then are pulled up into the TLAS, hence the name TAPU. 
It means that rays that are passing underneath the traffic light, which would previously have intersected the instance bounds, no longer do that. 
Any code that would have run on that transition from the TLAS to the BLAS no longer has to be made.

<a id="offline-bvh-builder"></a>

## Offline BVH builder

The *offline BVH builder* wasn't available when Xbox Series X&#124;S launched but was added in 2020. 
If you shipped your titles on PC, you used the stock API for building BVHs. 
The format of BVH is completely opaque to you as the developer. 
There's no means by which you can build your BVHs offline, put them on an optical disc or in your digital download, and then have customers download pre-built BVHs. 
There is an API on PC by which you can build a BVH at runtime, cache it off to a hard drive, and then load it back up again. 
Because hard drive speed can be low and those BVHs can be invalidated by driver updates, the value of doing this is quite low.

Because the Xbox Series consoles are fixed-point forms and have high speed SSD storage, we can build our BVHs offline and then ship them on the SSD. 
Similar to how we can ship preswizzled textures for Xbox Series X&#124;S, we can also prebuild our BVHs.

The May 2020 GDK added support for the offline BVH builder. 
It's a process that runs on the CPU, not the GPU. 
The process runs on a Windows PC rather than on the console. 
The offline BVH builder is a world-class builder that's built on top of the Intel Embree class-leading technology. 
We work with this technology and can convert an Intel Embree-built BVH into an Xbox Series X&#124;S hardware-ready BVH. 
No additional processing is made at runtime to use this BVH after it has been loaded. 
Currently, it's only used for BLASs. 
No developer has yet asked to build a TLAS offline. 
There's not much value in doing this type of build.

When we originally shipped the offline BVH builder in May 2020, we didn't support `BUILD_FLAG_ALLOW_UPDATE` builds. 
This meant that anything that was skinned, such as characters, trees, and grass, couldn't be built offline because there was no way to refit them at runtime. 
This flag was added to the April 2021 GDK because of your feedback. 
The offline BVH builder is now suitable for any nonprocedural content. 
For example, geometry that you already know what it will look like offline. 
This flag might not be suitable if a player can mold or sculpt new content because the developer won't know what it will look like offline. 
This is the only case now where the offline BVH builder isn't suitable.

Use this option because it doesn't consume your GPU frame budget in the same way that the runtime BVH builder does. 
The offline BVH builder not only saves you GPU time, but it also produces much higher quality BVHs when compared with the runtime BVH builder. 
The offline BVH builder also generates near-perfect pairs of quads. 
Unlike the runtime BVH builder where a single thread analyzed two adjacent triangles, the offline BVH builder does a full search. 
If Triangle 7 needs to be paired with Triangle 12 to build the best quad, that's what it does. 
In addition, no scratch memory is required for offline BVH builders. 
You can simply load them off the disk. 
You don't need to allocate extra scratch memory on the console at runtime for the build.

The offline BVH builder consumes only some of your GPU frame budget. 
At runtime, call [CopyRaytracingAccelerationStructure](/gaming/xbox-nda-docs/_content/gc/reference/graphics/d3d12/interfaces/id3d12graphicscommandlist4/methods/id3d12graphicscommandlist4_copyraytracingaccelerationstructure_public) with the new [D3D12_RAYTRACING_ACCELERATION_STRUCTURE_COPY_MODE_DESERIALIZE](/gaming/xbox-nda-docs/_content/gc/reference/graphics/d3d12/enums/d3d12_raytracing_acceleration_structure_copy_mode_public) flag. 
Deserialization, which is just [memcpy](/cpp/c-runtime-library/reference/memcpy-wmemcpy), occurs on the GPU timeline. 
It's much faster than doing an actual build. 
In the future, if you find that this cost is prohibitive, a CPU deserialization process could be added. 
It involves removing some headers and making a few changes. 
If you want this, let us know.

The offline BVH builder produces higher quality BVHs than the runtime BVH builder because of triangle splitting. 
BVHs often include triangles that are irregularly shaped and are at unusual angles. 
We can improve the performance by adding extra AABBs around some of the triangles. 
This reduces the surface area heuristic to get faster traversal. 
This increases memory consumption. 
Consider this when you decide how aggressively you want to apply this optimization.

**Figure 5.  Slide 26.**

![Slide 26](GR09-S26.png)

To explain what triangle splitting is and how it works, the triangle on the left side of figure 5 is noted as a normal triangle. 
If a ray passes through the red dotted box, there's about a 50 percent chance that this ray will hit the triangle. 
Conversely, on the right side of figure 5, there's another triangle that's occupying the same AABB. 
However, there's about a 5 percent chance that a ray will hit this triangle.

**Figure 6.  Slide 27.**

![Slide 27](GR09-S27.png)

In figure 6, in the middle, we have a *one split*. 
Rather than bound the triangle in a single AABB, it's bounded in two AABBs without doing anything to the triangle geometry. 
If a ray passes through that same red dotted box, there's about a 40 percent chance that it passes through unencumbered by any triangle testing. 
This can be improved by splitting the triangle again, going as far as having two splits and bounding the triangle with three boxes. 
The more boxes are added, the greater the chance of the ray passing through the red dotted box without having to consider that triangle as a pass-through candidate.

**Figure 7.  Slide 28.**

![Slide 28](GR09-S28.png)

If more splits are better, there could be an infinite number of splits that approximate the shape of this triangle with an infinite number of AABBs. 
Eventually, the surface area of the triangle in figure 7 would be close to the surface area of the triangle itself. 
It hasn't been artificially inflated by the AABB that contains it.

Although more splits are better,  AABBs use memory and its consumption increases significantly. 
Ray/AABB testing also has its costs. 
If you have an infinite number of boxes that are bounding every triangle, you're going to need to do an infinite number of Ray/AABB tests. 
However, the hardware is only capable of doing a number of these tests. 
Intel Embree, when it applies this optimization, only does this splitting where it's necessary. 
If it encounters a normal triangle, it won't split it because there's no need to do so. 
Intel Embree determines if the long thin triangle, positioned off-axis, is a candidate for three, four, or five or more splits. 
You can use [TriangleSplitFactor](/gaming/xbox-nda-docs/_content/gc/reference/graphics/d3d12_xs/structs/d3d12xbox_build_raytracing_acceleration_structure_params2) to control how many times the triangle splits and how much extra memory it uses.

Xbox Series X&#124;S BVHs are roughly 120 to 140 bytes per triangle. 
That's true of the offline BVH and the runtime-built BVHs after compaction. 
Increasing the triangle split factor to higher values increases the size of the BVH by another 10 to 20 percent. 
Unfortunately, both of these numbers are three times larger than the NVIDIA BVH on PC. 
However, there's not much that can be done about it for this console generation because the Xbox Series X&#124;S hardware is a fixed platform with a fixed memory layer that's required by the intersection instruction.

If you have a large game with a billion unique triangles in an open world, you might have about 140 GB of offline BVHs. 
Traditional compression might give you a two-to-one reduction, but to ship your game, you're still looking at 70 GB or an entire extra Blu-ray Disc (BD). 
To address this compression issue, you can use *BVH compression*.

<a id="bvh-compression"></a>

## BVH compression

Developers asked us to review the size of our BVHs. 
We delivered a compression solution in the March 2022 GDK. 
*BVH compression* gives you a four-times to six-times reduction in the BVH's size on the disc. 
Those billion triangles that you want to ship in your open world title now only require 25 GB instead of 140 GB. 
Before the GPU can access the triangles, the compressed BVHs must be decompressed. 
This is a CPU-involved process. 
BVH compression doesn't save memory on the console at runtime&mdash;it allows you to ship smaller games with smaller installation sizes.

A CPU-based compression step is performed offline on a build machine on a Windows PC after the offline BVH has been built. 
A CPU-based decompression step is performed on the console at runtime to make it GPU-ready. 
If you're using the Xbox Series X&#124;S PC driver on a Windows PC a new [D3D12XBOX_RAYTRACING_ACCELERATION_STRUCTURE_COPY_MODE_SERIALIZE_AND_COMPRESS](../../../newfeatures/raytracing/rt-compression.md) flag has been added to the `CopyRaytracingAccelerationStructure`API that asks for serialization and compression in a single step. 
For decompression at runtime on the console, use the XG library and the new [XGBVHComputer::DecompressBVH](/gaming/xbox-nda-docs/_content/gc/reference/graphics/xg_xs/interfaces/xgbvhcomputer/methods/xgbvhcomputer_decompressbvh_xs) function. 
You might already be using this library for textures.

Currently, the runtime decompression is CPU-only, and it's single-threaded because developers generally don't want us to do our own multithreading. 
Assuming a 5:1 average compression ratio, 250 to 360 MB of input per second read from the SSD, results in 1.2 to 1.8 GB of output per second. 
Because the SSD can read data at up to 2 GB per second, a single thread isn't going to coincide with the required rate of decompression. 
If decompression of BVHs on the CPU becomes a bottleneck for your loading, consider using more threads. 
You can easily decompress BVHs on 1, 2, 3 or 4 threads at the same time to speed up your load times.

<a id="dxr-10--extensions"></a>

## DXR 1.0 + extensions

On Xbox Series X&#124;S, PC Compliant DXR 1.0 (DirectX Raytracing) is supported as it was when it shipped several years ago. 
The only significant omission is the Callable shaders API. 
There's been few developer requests for this API. 
DXR 1.0 is often used by developers who have already built raytracing titles on Windows PC where raytracing already works, and now they also want it to work on Xbox Series X&#124;S. 
Although it wasn't the case when Xbox Series X&#124;S was launched, many developers gave feedback that this option worked out of the box. 
They pressed F7, and then they pressed F5. 
The game ran and they had raytracing.

Although running a DXR 1.0 title on the Xbox Series consoles works (and has done so for a while), this isn't going to be the path to optimal performance. 
If you want to ship DXR 1.0 with your title, you might need to spend extra time trying to optimize it for Xbox Series X&#124;S. 
The extensions shown in figure 8 make this easier.

**Figure 8.  Slide 39.**

![Slide 39](GR09-S39.png)

These extensions are grouped into several categories.

To query the ray length after [TraceRay](/windows/win32/direct3d12/traceray-function) has completed, use:

* [XDXR_RayTCurrent()](../../../newfeatures/raytracing/rt-xdxr.md)
* [XDXR_RayTMin()](../../../newfeatures/raytracing/rt-xdxr.md)

To return the vertex positions of the triangle that was hit, for a committed or pending intersection, use:

* [XDXR_GetHitTriangleVertexPositions()](../../../newfeatures/raytracing/rt-xdxr.md)
* [XDXR_GetCommittedHitTriangleVertexPositions()](../../../newfeatures/raytracing/rt-xdxr.md)
* [XDXR_GetPendingHitTriangleVertexPositions()](../../../newfeatures/raytracing/rt-xdxr.md)

To get the Instance/Leaf node pointer that was hit by the ray, use:

* [XDXR_GetPendingBlasLeafNodePtr()](../../../newfeatures/raytracing/rt-xdxr.md)
* [XDXR_GetPendingInstanceNodePtr()](../../../newfeatures/raytracing/rt-xdxr.md)
* [XDXR_GetCommittedBlasLeafNodePtr()](../../../newfeatures/raytracing/rt-xdxr.md)
* [XDXR_GetCommittedInstanceNodePtr()](../../../newfeatures/raytracing/rt-xdxr.md)

To invoke closest-hit shader immediately on the triangle/instance, use:

* [XDXR_SetShortCircuitIntersectNodes()](../../../newfeatures/raytracing/rt-xdxr.md)



In DXR 1.0 on Xbox, various bits of information are reported back after the `TraceRay` call has been completed. 
You don't need to use a miss shader or closest-hit shader to put that information back into the ray payload. 
For effects like shadows or ambient occlusion, you need to know if there was a hit. 
You don't need to know diffuse information or the barycentric coordinates. 
All you need is a binary yes or no. 
It's unnecessary to run a miss shader or closest-hit shader and have a 4-byte payload to sort out what would be a single bit. 
Two of those extensions can be called after `TraceRay`. 
You can get the final length of the ray and compare it to the original length to see if there was a hit. 
You can also read the three vertex positions of the committed hit. 
Rather than binding the vertex buffer that contains positions to the DispatchRays call and then read from your own data structure, those vertex positions come back directly from the BVH. 
This can save you memory. 
You can get rid of your copy of the vertex buffer.

**Figure 9.  Slide 41.**

![Slide 41](GR09-S41.png)

The code example in figure 9 shows the use of the `XDXR_RayTCurrent` and `XDXR_GetCommittedHitTriangleVertexPositions` extensions. 
Begin by initializing [maxT](../../../newfeatures/raytracing/rt-xdxr.md) to the maximum length of the ray, and then call `TraceRay`. 
Compare `XDXR_RayTCurrent` after the `TraceRay` call has been completed and returned to the ray generation shader. 
If it's any less than the value that it was set to originally, there was a hit. 
If there was a hit and you want to know what those vertex positions were, call `XDXR_GetCommittedHitTriangleVertexPositions`. 
You get the three vertex positions directly from BVH memory.

<a id="inline-raytracing"></a>

## Inline raytracing

Although some titles still use DXR 1.0, we recommend that developers use DXR 1.1 and inline raytracing. 
DXR 1.1, which exists on PC, and was introduced in a version of inline raytracing called [RayQuery](https://microsoft.github.io/DirectX-Specs/d3d/Raytracing.html#rayquery). 
This let you trace rays from traditional shader stages such as compute shaders or pixel shaders. 
`RayQuery` can't call other shaders. 
You can't, for example, handle an alpha-tested transparency by calling a hit shader. 
Everything has to be done in that shader with no function calls available. 
Xbox doesn't support the DXR 1.1 `RayQuery` API. 
However, there is another option.

DXR 1.0 remains a black box on console in the same way that it does on PC. 
The source code isn't provided for the runtime BVH builder, and the traversal code is hidden in the driver behind the DispatchRays call. 
The ray traversal code has been implemented in HLSL ([high-level shader language](/windows/win32/direct3dhlsl/dx-graphics-hlsl)). 
You can see that code and can include it directly in your own shaders. 
The traversal code is shipped in HLSL in a header file that comes with the GDK. 
You can `hash #include` it in your shaders and use it as you want to.

You call `hash #include` with the [XDXRStandaloneTraverseShortStack.hlsli](../../../newfeatures/raytracing/rt-standalone.md) file that's included in the GDK installation directory. 
It can be used in any shader stage that can allocate LDS or group-shared memory. 
Today that is the compute shader and the pixel shader. 
Because the source has been provided, you can modify the shader. 
If there's functionality that you don't need (or you're paying for) and you want to get rid of it, delete the code.

If you have code that you want to add to your shader because you want to customize your title, add that code directly to the header and continue including it. 
There's no binary requirement for your shader to match anything in the driver. 
It's not versioned in any way. 
It's there for you to include in your shaders.

**IMPORTANT**: We reserve the right to change the format of the BVH at any time with any GDK update. 
These shaders might change from one GDK to the next. 
If you're making modifications, be prepared to merge your custom changes with every GDK update.

**Figure 10.  Slide 46.**

![Slide 46](GR09-S46.png)

The interface to the standalone header in figure 10 is similar to the DXR 1.1 `RayQuery`. 
It's called [XboxRayQuery](../../../newfeatures/raytracing/rt-standalone.md) and takes many of the same flags and many of the same inputs. 
In fact, it looks similar, and that's why time hasn't been invested in DXR 1.1.

If you're using the inline raytracing approach, you might want to handle alpha testing. 
This can be done in one of the following two ways.

* The [Proceed](../../../newfeatures/raytracing/rt-standalone.md) function returns every time a nonopaque hit is found and asks whether to commit that hit. 
You can use the candidate intrinsic to get information about the barycentric coordinates, do a texture lookup and then check the alpha channel to see if you want to accept the hit.

* Inject your alpha test hit function directly into the traversal loop. 
The performance benefit is that you don't fall out of the traversal loop to run your code and then have to reenter the traversal loop at the top. 
Run your test function inside the traversal loop to save Vector General-Purpose Registers (VGPRs), increase occupancy, and execute fewer instructions. 
We recommend that you use this option because of these benefits.

The inline raytracing approach has several benefits when compared with DXR 1.0. 
Because the compiler sees the entire shader, including the traversal, it can eliminate unused traversal code that isn't relevant to your title. 
For example, the handling of AABB procedural primitives. 
The VGPR requirements are typically lower by around 10 VGPR than for DXR 1.0. 
This gives you better occupancy and improved performance. 
It can be customized to your title's requirements, making it a better option than DXR 1.0.

Inline raytracing has drawbacks, and some are worse than others. 
If you need to handle significant material variation, it can be difficult to do in a single shader. 
You might be able to handle one or two materials with a `switch` statement or an `if` statement. 
However, when you need to call 1,000 different functions to handle 1,000 different closest-hit shaders, or code to handle different materials, there's a significant burden on how the shader looks and how it's compiled.

PIX doesn't recognize that you're raytracing. 
It's another compute shader that's calling code provided in a header file. 
Because it isn't recognized as raytracing, performance profiling and debugging it, is tricky. 
Also, if you have a DXR 1.0 implementation running, there's extra steps to get this working over and above the solution that already worked.

<a id="occupancy"></a>

## Occupancy

Occupancy is important for getting good performance with raytracing.

Low occupancy is the most common title performance problem. 
Developers have implemented raytracing but are seeing poor performance. 
Titles often have Raytracing Pipeline State Objects (RTPSOs) that use more than 160 VGPRs. 
This is an occupancy of only six waves when running as Wave32. 
If raytracing were run as Wave64, that would be an occupancy of three. 
This is far too low. 
Best practice is for a title to achieve high occupancy with 12 or more Wave32s running concurrently.

**Figure 11.  Slide 52.**

![Slide 52](GR09-S52.png)

Figure 11 shows a simple, cut-down traversal loop. 
It's a `while` loop that reads, "while there is still some areas of the BVH left to explore, do a ray intersection test." Figure 11 shows the [_XB_BvhIntersectRay](../tools\tools-console\shadercompiler/dxc-xbox-intrinsics.md) intrinsic. 
The wave has nothing left to do&mdash;it's waiting for the answer to "what did this ray hit, and at what distance was the hit?", and then it stalls. 
It's critical for the GPU to schedule a different wave to replace this wave. 
If you're at occupancy one, you have no option other than to stall the entire SIMD while waiting for this wave's intersection request to return. 
The more occupancy you have, the more options the GPU has to schedule new waves. 
This is why it's important to have 12, 13, 14, 15, or 16 waves running concurrently.

Because our traversal code uses 2 KB of LDS or group-shared memory for every Wave32, there's no way to exceed occupancy 16. 
It's the limit, even though the hardware can go to occupancy 20. 
You can't achieve that because of the LDS amount that the shader uses. 
Occupancy 16 can't be exceeded, so there's no value in trying to get your VGPR count below 64.

RTPSOs need to be launched by allocating as many VGPRs as the most expensive shaders in the entire RTPSO. 
There isn't visibility into which shaders you're calling, so the assumption is that any of them might be called. 
As a result, you must allocate VGPRs at the highest level of any of those shaders.


Any-hit shaders use their VGPRs in addition to those used by traversal. 
Don't save and restore VGPRs to memory whenever they make a call to the any-hit shader. 
It's important to keep those VGPR counts in any-hit shaders low. 
Closest-hit shaders are typically the shaders that have the highest VGPR requirements. 
These shaders approximate a pixel shader from a normal rasterization pass. 
They tend to evaluate materials, evaluate lighting, BRDF, and more, so they come in at the highest of all the VGPR counts. 
Be aware of this when you look at the VGPR count of the entire RTPSO.

We recommend that you create one RTPSO per purpose. 
This means, for example, having a shadows RTPSO, an ambient occlusion RTPSO, or a reflections RTPSO.  

As an example, shadows generally have a lower VGPR requirement than reflections. 
When you're doing shadow rendering in raytracing, you can get more occupancy in shadows than you can in reflections. 
If you created a single RTPSO for reflections and shadows, it would be capped at the VGPR requirements of reflections. 
A shadows RTPSO can run with higher occupancy and better performance.

It's critical to keep any-hit shaders as simple as possible. 
They're called inline with the traversal. 
Anytime a single ray evaluates an any-hit shader, it delays all other threads that aren't needed to run the any-hit shader. 
It is recommended that you keep the shaders as small as possible. 
Don't try to evaluate the lighting in them and store it in the payload. 
Do the minimum amount of work&mdash;decide if you want to accept the hit, and then return to traversal.

DXR 1.0 allocates a 32 MB stack at device creation time to support saving, for restoring registers, and for recursion. 
The advice in 2019 was to not use recursion. 
That is still true today. 
It's a performance issue that's difficult to get out of.

For a 32 MB stack allocation, the word *stack* is slightly overloaded. 
There are actually two stacks. 
There's the stack that every wave has allocated in LDS for tracking its path through the BVH and the node that it should return to. 
And there's the stack that exists in global memory and is used for saving and restoring registers.

For the second type of stack, if a single wave has lots of registers to spill and it has to write lots of registers to memory, 32 MB can run out quickly. 
This 32 MB stack can act as an occupancy limit in extreme cases. 
As of the March 2022 GDK, 32 MB is allocated on the consoles for Xbox Series X and Xbox Series S. 
In the June 2022 GDK, Xbox Series S allocates a much smaller stack because it has fewer workgroup processors than Xbox Series X does. 
If you don't use this stack, you can disable it at device creation time. 
For example, if you're exclusively using DXR 1.1 and the inline raytracing route, this wouldn't spill registers for any purpose.

<a id="offline-rtpso"></a>

## Offline RTPSO

Xbox can always compile shaders to DXBC or to DirectX Intermediate Language (DXIL), just like on Windows PC. 
But as a fixed platform, Xbox can also precompile shaders all the way down to AMD microcode which is ready to execute without further compilation. 
There's no difficulty doing vertex shaders, pixel shaders, and compute shaders if you provide a root signature. 
Compute shaders, vertex shaders, and pixel shaders are independent pieces of code that are compiled and self-contained. 
They don't make function calls to other code. 
There's no ABI to work with when you make another call.
They're easy to compile down to microcode.

Unfortunately, raytracing shaders are much more complex. 
They have external dependencies on code that the compiler can't see. 
The traversal code exists in the driver, but doesn't exist in the compiler. 
When you compile a raytracing shader, the whole shader can't be compiled down to AMD microcode. 
It only goes as far as DXIL.

When you compile DXR shaders, use the target lib_6_3 (Library Shader Model 6.3). 
These shaders are compiled down to DXIL. 
This works the same way as it does on PC. 
It's only when you call [CreateStateObject](/gaming/xbox-nda-docs/_content/gc/reference/graphics/d3d12/interfaces/id3d12device5/methods/id3d12device5_createstateobject_public) at runtime that the AMD microcode is produced. 
In some cases, RTPSOs that contain hundreds or thousands of shaders can take seconds rather than milliseconds. 
A multisecond `CreateStateObject` call is anticipated. 
A two-second compile time might be something you can hide behind a load screen. 
If your open world title has players navigating around it at high speed and you can't delay drawing an object by two seconds to compile a new RTPSO, it's going to be a problem. 
Because Xbox doesn't currently support DXR 1.1, the `AddToStateObject` API that adds shaders to RTPSOs won't help.

Instead, you can fully precompile RTPSOs offline. 
It's more involved than calling DXC. 
Using the Xbox Series X&#124;S PC driver, which is the same driver you would use if you were using the offline BVH builder, compile your RTPSOs all the way down to AMD microcode. 
Call `CreateStateObject`, which is the same API to call at runtime on the console. 
Serialize the RTPSO to the SSD by using the [SerializeStateObjectX](/gaming/xbox-nda-docs/_content/gc/reference/graphics/d3d12_xs/interfaces/id3d12device8/methods/id3d12device8_serializestateobjectx) API. 
When written to the SSD, this blob is only a single-digit MB, depending on how many shaders you have. 
You can load that block off the SSD at runtime and use the [DeserializeStateObjectX](/gaming/xbox-nda-docs/_content/gc/reference/graphics/d3d12_xs/interfaces/id3d12device8/methods/id3d12device8_deserializestateobjectx) API to get a precompiled, loadable RTPSO without a compilation step.

These DXIL libraries can be compiled into RTPSOs in two ways that have subtle difference.

The first option is a fully self-contained RTPSO. 
This is an RTPSO that's ready to be bound to the pipeline and used in a DispatchRays call.

The second option, which we call an RTPSO, is also a collection. 
It's a group of shaders that have either a common purpose or a common relationship to a specific object or level. 
These shaders can be compiled as either a single blob or a single entity, and then shared among multiple RTPSOs at runtime. 
With this option, you can build an RTPSO at runtime from multiple, precompiled offline collections. 
Rather than compiling to AMD microcode at runtime, these precompiled collections are linked into the driver. 
This process typically takes about 10 milliseconds. 
This offline precompilation step removes any DXIL and metadata to keep the size down. 
If you're doing runtime sub object association, which is a function of the DXR API, this isn't possible with this option.

With the second option, you get shader identifiers from the RTPSO. 
They are required at the front of each record in your shader binding table. 
This, along with BVH compression, is shown in the [OfflineRT ATG sample](https://github.com/microsoft/Xbox-ATG-Samples).

<a id="pix"></a>

## PIX

A lot of investment has been made in DXR support by PIX. 
The Acceleration Structure Viewer and the display of resources in the Pipeline view have also been worked on. 
Two areas that are currently lacking, but are active areas of a lot of work, are shader PDBs for raytracing that aren't currently supported and the ability to debug rays or debug threads within DispatchRays calls. 
If you have suggestions for improving PIX, DXR support, or other feedback, select the **Feedback** button in the top-right corner of PIX, and give us any feedback both about DXR support or other areas that you'd like us to know about.

**Figure 12.  Slide 65.**

![Slide 65](GR09-S65.png)

The following images show you what the Acceleration Structure Viewer looks like.

Figure 12 shows a dispatch call. 
Selecting an acceleration structure on the left side gives you a flyable camera that can be orbited with a world view of your acceleration structure. 
You can see the individual triangles, individual instances, and BLASs that make up your entire TLAS.

**Figure 13.  Slide 66.**

![Slide 66](GR09-S66.png)

Figure 13 shows a heatmap. 
Use it to see where the hotspots of performance are within your scene. 
This takes the inline raytracing shader and makes it PC-compatible. 
Your host PC now runs the traversal code inside PIX. 
Because it's an instrumented version, information can be extracted about how many iterations through the traversal loop were required for that ray. 
This can be visualized on-screen in the form of color.

**Figure 14.  Slide 67.**

![Slide 67](GR09-S67.png)

Figure 14 demonstrates that objects, like this highlighted bin at the front of the scene, are selectable. 
You can determine that its not fused to the ground. 
If it was fused, it would create a large instance bound. 
Selecting objects and seeing where they are in the scene is important.

**Figure 15.  Slide 68.**

![Slide 68](GR09-S68.png)

In figure 15, a tree is selected. 
The Acceleration Structure Viewer also shows every other copy of this tree. 
This figure has about 10 copies of the tree. By selecting one tree, the other nine are highlighted. 
This shows that instancing is used and that there aren't 10 different BLASs used for these trees.

**Figure 16.  Slide 69.**

![Slide 69](GR09-S69.png)

Figure 16 shows the recently added ability to visualize rays directly in the Acceleration Structure Viewer. 
Because this is an instrumented version of a traversal, you can pull out the ray origins, ray directions, and ray extents. 
They can be drawn as wireframe lines directly into the scene.

A single ray on the left side of the screen in figure 16 appears to pierce the building and come out the other side. 
Initially, this appeared to be a bug in PIX. 
The building actually has a small, hairline crack. 
One ray passed through the building and then exited through the back. 
Back-face culling was disabled. 
It's this type of visualization that is hopefully useful to you when you're investigating your performance issues.

<a id="summary"></a>

## Summary

In summary:

* Raytracing is possible on Xbox Series X&#124;S consoles.
* You must pay close attention to performance.
* Consider the art assets as they're built. 
This includes the shaders that you write, the build flags that you use, whether you're using an Xbox-specific API, or using async compute.
* Memory can be an important concern. 
Particularly with Xbox Series S consoles, about 500 MB of memory are needed for your BLASs or TLASs.

All these areas need to be considered early on when you're developing raytracing for your title.

The PIX team is working hard to improve PIX. 
We hope to get PIX functioning so that you can self-service all your GPU raytracing, debugging, and performance issues without having to contact ATG first for specific help.

<a id="next-steps"></a>

## Next steps

If you'd like to review information from the presentation materials related to this overview, download the following files from [Xbox Developer Download Secure Data Storage (SDS)](https://www.microsoft.com/en-us/software-download/gdk).

* Slide deck: GR09_Best Practices for Raytracing on Xbox Series X&#124;S.pptx in Xfest 2022 Graphics Track PowerPoints (Xfest2022GfxPPTs.ZIP)
* Video presentation: GR09.mp4 in Xfest 2022 Graphics Track Videos (Xfest2022GfxVids.ZIP)

### Download the Microsoft PowerPoint presentations and videos 

1. Go to [Game Development Kit (GDK) downloads](https://www.microsoft.com/en-us/software-download/gdk).

1. Under <b>Select file type</b>, select **Conference Materials**, and then select **Confirm**.

1. Under <b>Select build/version number</b>, choose one of the following graphics presentations.

   * Xfest 2022 Graphics Track PowerPoints

   * Xfest 2022 Graphics Track Videos

1. Select <b>Download Now</b>, and then wait for the .zip file to finish downloading.

1. Go to your local Downloads folder, and then unzip (extract) the files from the compressed folder.

<a id="see-also"></a>

## See also

[Raytracing introduction](../features\graphics\newfeatures\raytracing/rt-overview.md)


