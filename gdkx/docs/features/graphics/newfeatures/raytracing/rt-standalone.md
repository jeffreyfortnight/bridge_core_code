---
author: nicom1
title: "XDXR Standalone Traversal"
description: "Describes the XDXRStandaloneTraverse header which replaces DXR 1.1 RayQuery.TraceRayInline() support."
kindex:
- XDXR, Standalone Traversal
- XDXR, Inline Raytracing
ms.author: nicomay
ms.topic: article
edited: 00/00/0000
ms.date: '08/01/2022'
permissioned-type: private
---

# XDXRStandaloneTraverse  

XDXR does not currently support the `RayQuery` object described in DXR 1.1. However, we provide a single header traversal implementation (with several variants) which shares most of our DXR 1.0 traversal logic, and wraps it in an API that is largely equivalent to the `RayQuery` object API. This header can be used in any shader-stage which allows user allocation of LDS, including Compute and Pixel shaders.

This system should allow simple (nearly 1:1) conversion from PC rendering code relying on DXR 1.1 `RayQuery`. Additionally, in situations with small numbers of raytracing shaders (AnyHit/ClosestHit/etc.) this system is often significantly faster than DXR 1.0-style raytracing on Xbox due to lower overhead. Rendering features such as shadows or ambient occlusion are strongly recommended to use this inline header system.

Note that XDXR does not currently perform inlining of small shader-binding-tables for DXR 1.0. Some PC IHVs may have different recommendations due to this. We recommend profiling Xbox Raytracing tradeoffs independently of PC drivers.

## Usage

### Headers

In place of the `RayQuery` object from DXR 1.1, we provide several versions of an XDXRStandaloneTraverse***.hlsli header file inside the GDK install directory:
`GDK_Install_Path\GDK_Version\GXDK\gameKit\Include\Scarlett`.

These headers are provided as source code, however it is up to the developer to ensure their header file version is compatible with the GDK that their BVHs are built-against. Prior versions of the header will not be supported on newer GDKs, and modifications of the header must be merged with any changes from a newer GDK.

Currently these versions are as follows:

* XDXRStandaloneTraverseShortStack.hlsli
  * This version of traversal mirrors the current default traversal algorithm used for DXR 1.0 support in XDXR. Recommended for all raytracing that is likely to be divergent, such as AO or glossy reflections.
* XDXRStandaloneTraverseHT.hlsli
  * This version of traversal implements a "coherent" traversal algorithm which may be faster than other algorithms for highly-coherent content like shadow rays or mirror reflections. This is equivalent to specifying `XBOX_RAY_FLAG_COHERENT_RAYS_HINT` in your DXR 1.0 `TraceRay()` ray-flags.
* XDXRStandaloneTraverseShortStackNoMultibox.hlsli
  * This version of traversal does not support offline-built BVHs but may be slightly faster if only runtime BVH builds are performed.
* XDXRStandaloneTraverseLongStack.hlsli
  * This version of traversal has a maximum stack size of 32 nodes, this may be faster on some content but can result in missing ray hits.

### Integration

The XDXRStandaloneTraverse headers provide an `XboxRayQuery` object which mirrors the `RayQuery` object from DXR 1.1. Apart from naming, the API should be the same as DXR 1.1 with the following differences:  

* Template flags such as `XboxRayQuery<RAY_FLAG_FORCE_OPAQUE | RAY_FLAG_SKIP_PROCEDURAL_PRIMITIVES>` are supported only when compiling with HLSL 2021, in the March 2024 GDK or later.
* Prior to HLSL 2021 and the March 2024 GDK, in place of `RayQuery<RAY_FLAG_XXX | RAY_FLAG_YYY>`, users should do one of the following:
  * Place all flags inside of the TraceRayInline() rayFlags parameter. Prefer using compile-time-literals for flags instead of constant buffer values to enable better codegen. Consider branching around different TraceRayInline() calls if you wish to toggle flags.
  * In place of `RayQuery<RAY_FLAG_FORCE_OPAQUE>` use `XboxRayQuery.TraceRayInlineNoAHS()`, similarly use `XboxRayQuery.TraceRayInlineNoIS()` or `XboxRayQuery.TraceRayInlineNoAHSNoIS()` to disable Intersection-Shader handling.
    * Equivalently there are `disableAHS` and `disableIS` boolean members on the `XboxRayQuery` object which may be set to literals after the call to `TraceRayInline` but prior to the first call to `Proceed()`.  

* `XboxRayQuery` maintains global state, all usage of one `XboxRayQuery` object must be completed prior to the creation or usage of a second object. This includes querying final hit status or information.  

* XDXR (and `XboxRayQuery`) do not currently support the `RAY_FLAG_SKIP_TRIANGLES` or `RAY_FLAG_SKIP_PROCEDURAL_PRIMITIVES`. If separation is required, consider building multiple TLASes in parallel with the batched builder API.  
  * An exception to this is that `XboxRayQuery<RAY_FLAG_SKIP_PROCEDURAL_PRIMITIVES>` is supported in HLSL2021, and is equivalent to `XboxRayQuery.TraceRayInlineNoIS()`. This flag is supported only as a template parameter.

* Due to the structure of the coherent algorithm, `XDXRStandaloneTraverseHT.hlsli` requires all `Proceed()` handler code to check that a valid hit was actually reported by adding an `if (query.CandidateType() == CANDIDATE_NON_OPAQUE_TRIANGLE || query.CandidateType() == CANDIDATE_PROCEDURAL_PRIMITIVE)` prior to AnyHit or Intersection-Shader logic. While this is allowed in normal DXR 1.1, it is often skipped if it is known that the BVH only contains one primitive type. This will lead to artifacts in the `XDXRStandaloneTraverseHT.hlsli` implementation.  

* The `XDXRStandaloneTraverseHT.hlsli` traversal implementation requires the ray-flags and TLAS-pointer to be uniform.

* XDXR Standalone Traversal includes several extensions not present in DXR 1.1, discussed in the next section.  

### CurrentNumIterations() and SetMaxNumIterations()

XDXR Standalone Traversal adds two simple extensions relating to querying and limiting traversal iteration counts. Note that each of these extensions may cause additional VGPR pressure or ALU. Users should not be using/enabling these features unless they intend to set a low enough iteration limit to overpower the additional cost.

* `XboxRayQuery.CurrentNumIterations()` returns the number of iterations of traversal logic that have occurred up to now. This can be called after traversal, for drawing a heatmap, or within AHS logic or similar for making decisions. Any reference to this function within your shader will add a slight cost to traversal, including when behind a runtime flag. Recommend putting any "heatmap" modes behind an `#ifdef` flag to ensure release modes are not impacted.
* `XboxRayQuery.SetMaxNumIterations(uint maxNumIterations)` allows setting a maximum iteration count, after which traversal will early-out, and the results will include the most recent committed hit (or nothing, if none found yet).
  * To use this feature, `#define XDXR_ENABLE_ITERATION_LIMIT 1` must be set prior to including the traversal header.
  * Place the call to `XboxRayQuery.SetMaxNumIterations(YOUR_ITERATION_LIMIT)` after the `XboxRayQuery.TraceRayInline()` call and prior to the `XboxRayQuery.Proceed()` call.
  * To test if traversal was early-outed, check if `XboxRayQuery.CurrentNumIterations() >= YOUR_ITERATION_LIMIT`. Note that the iteration count may be higher than the limit, especially in the case of `XDXRStandaloneTraverseHT.hlsli`, as some stages of traversal cannot be early-outed from without incurring a large cost.

### InlineAHS and InlineIS

XDXR Standalone Traversal provides two extensions to improve traversal speed when simple AnyHit or Intersection-Shader logic is required.

By default, DXR 1.1 RayQuery traversal is required to break out of the BVH traversal loop in order to give control to the user for handling AnyHit or Intersection-Shader logic in a `while(query.Proceed())` loop. This can lead to complex flow-control and suboptimal performance.

XDXR Standalone Traversal provides the InlineAHS and InlineIS mechanisms to improve performance by allowing AHS or IS logic to be inlined inside the traversal loop.

As of the March 2024 GDK, the `XDXR_USE_INLINE_AHS_FUNCTION` and `XDXR_USE_INLINE_IS_FUNCTION` defines are deprecated. The InlineAHS and InlineIS features are now available through an HLSL 2021 template-based API with several advantages. Instructions for the HLSL 2021 version follow, with a section on the prior version below.

#### HLSL 2021 InlineAHS & InlineIS

* Create an HLSL struct extending one of `InlineAHSBaseLambda`, `InlineISBaseLambda`, or `InlineAHSAndISBaseLambda` depending on if you need AnyHit (AHS) logic, Procedural Intersection (IS) logic, or both.
* Create a function with the signature and name `void InlineAHS(inout XboxRayQueryProxy rqp)` and/or `void InlineIS(inout XboxRayQueryProxy rqp)` inside your struct.
* Cut/Paste all AHS and IS logic from your `while(query.Proceed()) {ISLogic(); AHSLogic()}` loop into the `InlineAHS` or `InlineIS` functions.
* The `XboxRayQueryProxy` object supports all the same functionality as the normal `XboxRayQuery` excepting the `XboxRayQuery.CandidateType()` getter. Handle `CANDIDATE_NON_OPAQUE_TRIANGLE` logic in `InlineAHS()` and `CANDIDATE_PROCEDURAL_PRIMITIVE` logic, including alpha-testing in `InlineIS()`.
* The `XboxRayQueryProxy` can be used to query traversal information in exactly the same way as a normal `RayQuery` object, and handle hits through the `rayQueryProxy.CommitNonOpaqueTriangleHit()` or `rayQueryProxy.Abort()` functions.
  * `rayQueryProxy.CandidateProceduralPrimitiveNonOpaque()` can be queried within `InlineIS()` to determine if AHS logic should be performed for the procedural primitive. This is the same as standard DXR 1.1 Inline Raytracing.
* When either `InlineAHS` or `InlineIS` (or both) are used, there is no need to place the `rayQuery.Proceed()` call inside a while-loop, as control will not return to the user until traversal is completed. All AHS or IS logic will be inlined using the provided functions.

```cpp
#ifdef COMPILE_FLAG_INLINE_TRAVERSAL_HYBRID 
    #include "XDXRStandaloneTraverseHT.hlsli"
#else
    #include "XDXRStandaloneTraverseShortStack.hlsli"
#endif

// Extend one of: InlineAHSBaseLambda, InlineISBaseLambda, InlineAHSAndISBaseLambda.
// Implement one or both of: void InlineAHS(inout XboxRayQueryProxy rqp), void InlineIS(inout XboxRayQueryProxy rqp).
struct MyAHSLambda : InlineAHSBaseLambda
{
    // Optional: lambda structs can contain whatever state is required for your use-case.
    bool statefulVariable;

    void InlineAHS(inout XboxRayQueryProxy rqp)
    {
        if (MyAnyHitShaderImpl(...))
        {
            // rqp is inout, use the Commit functions as you would in DXR 1.1.
            rqp.CommitNonOpaqueTriangleHit();
        }

        if (statefulVariable)
        {
            ...
        }
    
        // Default is to ignore hits, to exit traversal completely use rqp.Abort().
    }
};

// Requires HLSL 2021.
[RootSignature(GlobalRootSignature)]
[numthreads(8, 4, 1)]
void MyRaygenShaderWith2021Lambda(uint3 DTid : SV_DispatchThreadID)
{
    RayDesc myRay = { ... };

    // RAY_FLAG_SKIP_PROCEDURAL_PRIMITIVES is used here to avoid costs associated with procedural primitive handling.
    // MyAHSLambda's InlineAHS will be inlined into the traversal loop.
    XboxRayQuery<RAY_FLAG_SKIP_PROCEDURAL_PRIMITIVES, MyAHSLambda> xrq;

    xrq.TraceRayInline(
        Scene,
        RAY_FLAG_NONE,
        0xff,
        myRay);

    MyAHSLambda myStatefulLambda;
    myStatefulLambda.statefulVariable = bool(DTid.x < 10);

    // Looping over this call is not required if the InlineAHS mechanism is used.
    // If your lambda struct has state members, it must be instantiated and provided as an argument to Proceed().
    // If your lambda struct does not have state members, this parameter can be omitted.
    xrq.Proceed(/*optional*/ myStatefulLambda);

    if (xrq.CommittedStatus() == COMMITTED_TRIANGLE_HIT)
    {
        ...
    }
}

// Requires HLSL 2021.
[RootSignature(GlobalRootSignature)]
[numthreads(8, 4, 1)]
void MyRaygenShaderWith2021Flags(uint3 DTid : SV_DispatchThreadID)
{
    RayDesc myRay = { ... };

    // RAY_FLAG_SKIP_PROCEDURAL_PRIMITIVES is used here to avoid costs associated with procedural primitive handling.
    XboxRayQuery<RAY_FLAG_SKIP_PROCEDURAL_PRIMITIVES> xrq;

    xrq.TraceRayInline(
        Scene,
        RAY_FLAG_NONE,
        0xff,
        myRay);

    // We have to loop over hit-candidates here. Normal DXR 1.1 Inline Raytracing style.
    while (xrq.Proceed())
    {
        // This if-statement is required for XDXRStandaloneTraverseHT even if the BVH is known to only contain triangles. Otherwise lanes without hits may remain active in this loop.
        if (xrq.CandidateType() == CANDIDATE_NON_OPAQUE_TRIANGLE)
        {
            if (MyAnyHitShaderImpl(alphaTexture, shaderRecord.alphaIsMask, xrq.CandidateTriangleBarycentrics(), u1, u2, u3))
            {
                xrq.CommitNonOpaqueTriangleHit();
            }               
        }
    }

    if (xrq.CommittedStatus() == COMMITTED_TRIANGLE_HIT)
    {
        ...
    }
}

// Works in HLSL 2018.
[RootSignature(GlobalRootSignature)]
[numthreads(8, 4, 1)]
void MyRaygenShaderWith2018Flags(uint3 DTid : SV_DispatchThreadID)
{
    RayDesc myRay = { ... };

    // No template flags in HLSL 2018.
    XboxRayQuery xrq;

    // TraceRayInlineNoIS is used here to avoid costs associated with procedural primitive handling.
    // Equivalent to XboxRayQuery<RAY_FLAG_SKIP_PROCEDURAL_PRIMITIVES> in HLSL 2021 versions.
    xrq.TraceRayInlineNoIS(
        Scene,
        RAY_FLAG_NONE,
        0xff,
        myRay);

    while (xrq.Proceed())
    {
        // This if-statement is required for XDXRStandaloneTraverseHT even if the BVH is known to only contain triangles. Otherwise lanes without hits may remain active in this loop.
        if (xrq.CandidateType() == CANDIDATE_NON_OPAQUE_TRIANGLE)
        {
            if (MyAnyHitShaderImpl(alphaTexture, shaderRecord.alphaIsMask, xrq.CandidateTriangleBarycentrics(), u1, u2, u3))
            {
                xrq.CommitNonOpaqueTriangleHit();
            }               
        }
    }

    if (xrq.CommittedStatus() == COMMITTED_TRIANGLE_HIT)
    {
        ...
    }
}
```

#### HLSL 2018 InlineAHS & InlineIS (deprecated)

* Specify `#define XDXR_USE_INLINE_AHS_FUNCTION 1` and/or `#define XDXR_USE_INLINE_IS_FUNCTION 1` prior to `#include "XDXRStandaloneTraverse****.hlsli"`. Note that if both AHS and IS logic is present, they must both use the Inline system, and cannot be mixed with normal DXR 1.1 handlers.
* Create a global function with the signature and name `void InlineAHS(inout XboxRayQueryProxy rqp)` and/or `void InlineIS(inout XboxRayQueryProxy rqp)`
* Follow instructions for HLSL 2021 version above, replacing the struct member InlineAHS and InlineIS functions with the globally defined InlineAHS and InlineIS functions.

## Memory

The XDXR driver allocates backing memory for DXR 1.0 `TraceRay()`-style traversal. If your title only uses inline-raytracing, you may wish to reclaim this memory. As of June 2022 this is 12MB on Xbox Series S and 32MB on Xbox Series X. To disable this memory a title should specify `D3D12_GPU_VIRTUAL_ADDRESS_UNKNOWN` for `pDXRStackBuffer` as well as specifying a size of `0` for `DXRStackBufferOverrideSizeBytes` in [D3D12XBOX_CREATE_DEVICE_PARAMETERS](/gaming/xbox-nda-docs/_content/gc/reference/graphics/d3d12_xs/structs/d3d12xbox_create_device_parameters_xs).

## PIX Integration

See the section on "Draw Rays" within [PIX BVH viewer](../tools\tools-console\pix\gpu/pix-bvh-viewer.md) documentation for instructions on enabling ray path and heatmap display within PIX while using standalone traversal.

## See also

[PIX BVH viewer](../tools\tools-console\pix\gpu/pix-bvh-viewer.md)
[Raytracing (and DXR) overview](rt-overview.md)


