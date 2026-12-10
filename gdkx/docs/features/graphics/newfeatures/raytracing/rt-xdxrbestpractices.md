---
author: sdgmiller
title: "XDXR best practices and recommendations"
description: "Provides best practices and recommendations for using Xbox DXR (XDXR) on Xbox Series X&#124;S consoles."
kindex:
- Best practices, DXR
- Best practices, XDXR
- Best practices, Raytracing
- Best practices, BVH
ms.author: adamile
ms.topic: article
edited: 02/21/2020
ms.date: '08/01/2022'
permissioned-type: private
---

# XDXR best practices and recommendations

Xbox DXR (XDXR) has been available for some time now, however we continue to expand and improve our support of raytracing on Xbox Series X&#124;S consoles. Please continue to check for new advice here and in ATG presentations hosted at [https://aka.ms/gdkdl](https://aka.ms/gdkdl).

* Avoid the use of any-hit and intersection shaders unless you really need them. When used, both shader types massively increase the cost of traversal and scheduling. This is an area that we'll focus on for optimization in future Microsoft Game Development Kit (GDK) releases.

* Avoid recursion above level 1. This increases stack pressure and therefore reduces the number of concurrent rays in flight.

* Try to reduce the number of live variables crossing the call site to **TraceRay**. These variables need to be written to memory before **TraceRay** is run and restored again from memory when **TraceRay** returns.

* Avoid placing **TraceRay** inside for loops and nested expressions if possible&mdash;the best place for them is the Ray Generation Shader's function scope. Placing **TraceRay** under complex flow increases code size and reduces instruction cache (I$) hit rate.  

* Shaders combined in an RTPSO must run at the "worst case occupancy" due to sharing VGPR allocations. Prefer using separate RTPSOs for different raytracing effects. If RTPSO VGPR counts remain high, consider forcing the shader compiler to spill registers beyond a set limit by using `#define __XBOX_MAX_VGPR_COUNT {REGISTER COUNT}` in your raytracing shaders. This will trade off worsened shading performance due to memory spill, for better traversal performance due to higher occupancy. As traversal often makes up a large portion of raytracing time, this may be a net win. Try setting this to multiples of 8 lying below your total VGPR count and profile performance changes.

* XDXR does not currently perform inlining of small shader-binding-tables. If anyhit/closest hit shading logic is simple, such as for AO or Shadows, prefer using [XDXR Standalone Traversal](./rt-standalone.md) for performance and occupancy improvements. 

* The XDXR driver allocates backing memory for DXR 1.0 `TraceRay()`-style traversal. If your title only uses inline-raytracing, you may wish to reclaim this memory. As of June 2022 this is 12MB on Xbox Series S and 32MB on Xbox Series X. To disable this memory a title should specify `D3D12_GPU_VIRTUAL_ADDRESS_UNKNOWN` for `pDXRStackBuffer` as well as specifying a size of `0` for `DXRStackBufferOverrideSizeBytes` in [D3D12XBOX_CREATE_DEVICE_PARAMETERS](/gaming/xbox-nda-docs/_content/gc/reference/graphics/d3d12_xs/structs/d3d12xbox_create_device_parameters_xs).  

* The inline-header version of XDXR includes the InlineAHS() mechanism for improving anyhit performance, prefer this where possible to simplify traversal flow.

* Follow general raytracing best practices to minimize overlapping bounding boxes in BVH builds. When content changes are impossible, consider utilizing the TAPU feature specified in [XDXR BVH Builders](./rt-bvhbuilders.md).

* Avoid long, thin triangles in geometry. These lead to bounding boxes with large amounts of empty space. The offline builder can split triangles into multiple bounding boxes, however content changes may still be preferred and are required for the runtime builder.

* Content problems can cause serious performance degradation for raytracing. PIX's BVH viewer can display a heatmap of expensive areas by selecting any BVH resource used in a Dispatch or DispatchRays call. PIX can also display a color-coded and filterable view of rays cast during raytracing events. See [PIX BVH viewer](../tools\tools-console\pix\gpu/pix-bvh-viewer.md).

* Make use of the `XDXR_*` extensions mentioned in [XDXR (Xbox DXR) (implementation details)](./rt-xdxrbestpractices.md) to query traversal state without increasing payload size.

* Consider adding `XBOX_RAY_FLAG_COHERENT_RAYS_HINT` to your DXR 1.0 `TraceRay()` ray-flags for highly coherent workloads like shadows or non-glossy reflections. This flag enables a new traversal type that is optimized toward these workloads and may provide significantly improved performance on some content. Ray flags and TLAS pointer must be uniform to enable this traversal type. For `TraceRayInline()` the equivalent header is `XDXRStandaloneTraverseHT.hlsli`.  

## See also

[Raytracing overview](rt-overview.md)


