---
author: troysmith
title: "Xbox Series S optimization recommendations"
description: "Describes ways to optimize performance on Xbox Series S consoles"
kindex:
- Xbox Series S optimizations
- Xbox Series S specifications
- Xbox Series S performance
- Xbox Series S graphics modes
- Xbox Series S memory pitfalls and solutions
- Xbox Series S performance pitfalls and solutions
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
ms.date: 05/16/2024
---

# Xbox Series S optimization recommendations 

This topic provides general recommendations and examples of possible development approaches to help you build the best game possible for Xbox Series S. 

## In this topic

* [Abstract](#abstract)
* [Introduction](#introduction)  
* [Xbox Series S specifications](#lockhart-specifications)
* [Common techniques that benefit Xbox Series X and Xbox Series S](#common-techniques-that-benefit-scarlett)
* [Common memory issues and solutions](#common-memory-pitfalls-and-solutions)
* [Common graphics issues and solutions](#common-graphics-pitfalls-and-solutions)
* [First-party title example on Xbox Series S](#first-party-title-example-on-lockhart)
* [Summary: Xbox Series S experience takeaways](#lockhart-experience-take-aways)
* [Next steps](#next-steps)
* [See also](#see-also)

<a id="abstract"></a>  

## Abstract 

The Xbox Series X&#124;S consoles provides players with choice by delivering next-generation features in the most powerful and most affordable consoles. 
Over half of the Xbox Series X&#124;S consoles sold are Xbox Series S.
Because Xbox Series S represents such a large group of players, focus on Xbox Series S performance throughout the game development cycle and consider the optimization techniques presented in this topic. 

<a id="introduction"></a>  

## Introduction 

With experience gained from helping titles achieve their performance goals on the Xbox Series S throughout this generation, this topic highlights several of the common pitfalls and the solutions that you can use to maximize the potential of the console. 
The recommendations focus on graphics and memory because the performance difference for the CPU between Xbox Series S and Xbox Series X is small, and the raw bandwidth of the NVM Express (NVMe) drives are identical. 

<a id="lockhart-specifications"></a> 

## Xbox Series S specifications 

* **Technology:** All digital 
* **GPU:** 4 TFLOPS, 20 CU at 1.563 Ghz, AMD RDNA 2 with customizations 
* **CPU:** AMD 8-core Zen 2 running at 3.6 GHz 
  * 3.6 GHz (SMT off) / 3.4 GHz (SMT on)
* **Memory:** 10 GiB GDDR6 
* **IO:** 2.4 GB/s NVMe SSD 
* **Hardware decompression:** 6.0 GB per second 
* **Title guarantees:** 
  * CPU Cores: 7, 14 with SMT enabled 
  * Memory: 
    * As of March 2024 Microsoft Game Development Kit (GDK) update:
       * 8,572 MiB, including 8,032 MiB of "GPU Optimal" 224 GB/s memory plus 540 MiB standard memory
    * As of June 2022 Microsoft Game Development Kit (GDK) update: 
       * 7,998 MiB, including 7,904 MiB of "GPU Optimal" 224 GB/s memory plus 94M iB standard memory
    * Older releases:
       * 7,776 MiB GPU optimal memory
  * I/O bandwidth: 2.0 GB per second

Games commonly offer graphics modes where the player can select their experience by using resolutions that range from 1080 to 1440p at frame rates that range from 30 to 60 or more frames per second (FPS), along with dynamic resolution and upscaling technologies. 
These modes provide a choice of maximum graphical fidelity and maximum frame rate. 
Decisions and optimizations throughout the development process should ensure that a fidelity/resolution mode runs at 1080p or better in the majority of gameplay on Xbox Series S. 

To find solutions that work for your scenario, discuss your goals and the specifics of your game with your Developer Partner Manager (DPM). 

For more information on Xbox Series S hardware and memory see the following articles.
* [Xbox Series X&#124;S GPU overview](../overviews/gpu-overview.md) 
* [Xbox Series X&#124;S graphics memory overview](../features\graphics/graphics-memory-overview.md)  
* [Introduction to memory](../features\console\memory/system-memory-overview.md)

<a id="common-techniques-that-benefit-scarlett"></a>  

## Common techniques that benefit Xbox Series X and Xbox Series S 

The recommendations provided later in this topic focus on how to tune your game for Xbox Series S. 
However, it's worth noting the technical and design considerations that will help both consoles. 

### Graphics modes

Add settings so that players can switch between enhanced graphical fidelity and high frame-rate modes. 
This works well on both Xbox Series X and Xbox Series S consoles, and we recommend it. 
These settings provide players with the freedom to play the game as they prefer to, and the game can balance content and features appropriately. 

This can help where optimizations alone haven't achieved both a visual quality bar and a performance quality bar. 

These graphics settings can also be a good way to add resource-intensive features such as raytracing. 

### Dynamic resolution scaling (DRS)

DRS is a common technique used in the previous Xbox console generation and is supported by most major engines. 

For a DynamicResolution sample, see [Microsoft GDK console samples](../../../gdk-dev/development-downloads/gdk-samples-list.md). 

For download instructions, see [Download the Microsoft Game Development Kit console samples mentioned in this topic](#gdk-graphics-samples). 

### AMD FidelityFX Super Resolution (FSR)

FSR is a rendering technology that benefits games for the Xbox Series consoles. 
FSR is also used on PC. 

FSR is an optimized, high-quality solution for producing higher-resolution outputs from lower-resolution inputs. 
It uses a collection of cutting-edge algorithms with a particular emphasis on creating high-quality edges, giving large performance improvements compared to rendering at native resolution directly. 
FSR 2 is a temporal solution and requires multiple inputs. 
It will replace Temporal Anti-Aliasing (TAA) in any game pipeline, and as such requires perspective jitter be applied to the scene for each frame. 
It also requires per pixel motion vectors for best results. 
FSR 2 provides significantly higher image quality than FSR 1 at higher upscaling ratios, but the FSR 2 compute passes themselves have a higher cost. 

Applicable to any upscaling technique, including FSR, we recommend against upscaling to 4K resolution on Xbox Series S, because this is too costly. 
1440p is a good target.

#### FSR 2.1.2 expected costs

**Xbox Series X (October 2022 QFE 2)**

|Mode|FSR 2.1.2|FSR 2.1.2 + sharpening|
|--------|-----------|----------------------------------------------------------------|
|720p -> 4K (Ultra performance, &#215;3)|1.35 ms|1.57 ms|
|1080p -> 4K (Performance, &#215;2)|1.66 ms|1.89 ms|
|1270p -> 4K (Balanced, &#215;1.7)|1.86 ms|2.09 ms|
|1440p -> 4K (Quality, &#215;1.5)|2.05 ms|2.28 ms|

**Xbox Series S (October 2022 QFE 2)**

|Mode|FSR 2.1.2|FSR 2.1.2 + sharpening|
|--------|-----------|----------------------------------------------------------------|
|480p -> 1440p (Ultra performance, &#215;3)|1.67 ms|1.92 ms|
|720p -> 1440p (Performance, &#215;2)|2.00 ms|2.25 ms|
|847p -> 1440p (Balanced, &#215;1.7)|2.28 ms|2.54 ms|
|960p -> 1440p (Quality, &#215;1.5)|2.52 ms|2.78 ms| 

The two tables show the expected costs when using FSR 2.1.2. on Xbox Series X and Xbox Series S.

For more information about this technology, see the AMD FidelityFX Super Resolution (FSR 2 and FSR 1) sample at [Microsoft GDK console samples](../../../gdk-dev/development-downloads/gdk-samples-list.md). 

If you have questions about FSR, contact your DPM or ask us on the GDK forums. 

### Async compute

Async compute runs multiple GPU workloads in parallel. 
We recommend that you run async compute as much as possible, for instance, during raytracing, running it at the same time as geometry passes or during periods of low occupancy. 
This is a common recommendation we give to titles during performance reviews. 

Good candidates for using early frame async compute include the following tasks. 

* Raytracing acceleration structures updates
* Global illumination updates
* Volumetric clouds updates
* Water physics updates
* Overlapping frames
* Raytraced shadows if you have a depth pre-pass
* Compute-based meshlet and triangle culling
* Culling lights, light probes and decals and inserting them into frustum-aligned structures

Async compute applies equally well to optimizing for Xbox Series Sand Xbox Series X. 

### Variable-rate shading (VRS)

VRS lowers the number of pixels that need to be shaded in each frame by varying the shading rate, specifically focusing on higher detail areas of the image. 

We have seen excellent results on Xbox Series S with FSR reducing the VRS "squares" artifact. 
This makes VRS more viable at lower resolutions. 

For more information on VRS, see [*Why Variable Rate Shading?*](../newfeatures/vrs/why-vrs.md) and our [GDK VRS samples](../../../gdk-dev/development-downloads/gdk-samples-list.md). 

### Using Xbox Series S (LockhartProfiling) console mode on your Development Kit

This isn't a technique, but from a development perspective the Xbox Series X Dev Kit can be used to develop and test Xbox Series consoles. 
Consider using the console modes to switch from the default Xbox Series X profiling mode to the Xbox Series S profiling mode. 
This constrains the GPU frequency, number of GPU compute units (CUs), and game-available memory. 

Consider the possibility of using the extra title memory feature in the Xbox Series X&#124;S Development Kit while working on the Xbox Series S version. 
This gives the game up to 6 GB of additional tooling memory for LockhartProfiling mode when compared with the retail configuration.
This enables you to get started earlier with Xbox Series S development. 
For more information, see [Configuring memory for your title and dev kit](../../console/memory/system-memory-tooling.md). 

<a id="common-memory-pitfalls-and-solutions"></a>  

## Common memory issues and solutions 

### Unnecessary resources for mip or top mesh LOD

Consider not loading the top mipmap or your top mesh LOD.
These consume considerable memory. 
The top mipmap in particular might not be referenced on Xbox Series S because of the lower rendering resolution.
Because Xbox Series S has half the vertex throughput that Xbox Series X does, removing the top mesh LOD and trimming the LOD swap distances for the lower resolution is a good idea.

In addition, ensure that assets that are specific to Xbox Series X are packaged separately. 
For information, see [Intelligent Delivery](../../common/packaging/overviews/intelligentdelivery.md).  

### Refine your shadow maps

Consider using one less shadow cascade and reduce the shadow distance slightly. 
Another option is to use lower resolution maps. 

### RAM as a cache? Are titles effectively leveraging the NVM Express drive speed?

Consider using just-in-time streaming and Sampler Feedback to reduce texture memory. 
A test on how much RAM a title on Xbox Series S uses showed that for a 60 Hertz (Hz) game, the theoretical maximum that Xbox Series S can address is 3.7 GB per frame. 
This is less than half the available RAM. 

Most of the 60 Hz games that we tested showed that they access less than 2 GB per frame, with much of this bandwidth used to access the same render targets. 
Some geometry buffers (g-buffers) and lit result buffers were accessed multiple times. 

The result of this test showed that a maximum of about 15 percent of available RAM is accessed in a 60 Hz frame.

### Aliasing render targets?

We recommend aliasing render target physical pages, the same as was done on Xbox One S, to obtain maximum benefit from ESRAM.
PIX has a memory timeline of available physical pages that function the same as an ESRAM viewer does.

### Prefer relaxed cone step mapping and parallax occlusion mapping to real geometry

Based on our experience with early first-party titles, we recommend that you use relaxed cone step mapping (RCSM) and parallax occlusion mapping (POM) as a best practice for the Xbox Series consoles. 
These techniques provide the illusion of increased geometric fidelity that can be accelerated by VRS. 
A BC4/BC5 compressed texture for RCSM consumes less RAM than real geometry vertices. 
In addition, this representation can be shared between raster and raytrace, unlike geometry that requires two different versions of geometry and RAM. 
This is also convenient for LOD creation. 

### Double-buffered swap chain use

A double-buffered swap chain is an excellent technique for helping with RAM and performance. 
If you find you need three buffers to ensure smooth frame pacing, then there might be a problem elsewhere.
Ensure that everything else is correct, like a late transition of the swap-chain buffer. 

For more information, see the *Understanding Frame Pacing and Latency with the GDKx Presentation APIs* presentation from Xfest 2022 from [Xbox Developer Download Secure Data Storage (SDS)](https://www.microsoft.com/en-us/software-download/gdk). 

For download instructions, see [Download the Microsoft PowerPoint presentations and videos](#gdk-graphics-presentations). 

### Trimming driver allocations

We recommend that you trim your driver allocations on device creation because the performance savings can be substantial. 
For more information about CREATE_DEVICE, see [D3D12XBOX_CREATE_DEVICE_PARAMETERS](https://developer.microsoft.com/games/xbox/docs/gdk/d3d12xbox_create_device_parameters_xs). 

The driver uses different defaults for Xbox Series S and Xbox Series X. 
RAM can be reclaimed by disabling DirectX Raytracing (DXR), scratch, tessellation, and geometry shaders (GS). 
Frequently, games don't change the defaults. 
As a result, they miss a significant opportunity for memory reduction. 
It's easy to determine how much RAM is being allocated on device creation by checking the debug output. 

We recommend that your shaders don't use scratch RAM. 
Instead, set scratch to zero and  use the shader compiler to define the scratch limit to zero bytes. 
As a result, a compile error occurs if you try to use scratch. 
In addition, consider using the [SPILL_TO_LDS](../../../tools/tools-console/shadercompiler/dxc-xbox-defines.md) flag. 

[__XBOX_ENABLE_SPILL_TO_LDS](../../../tools/tools-console/shadercompiler/dxc-xbox-defines.md)

[__XBOX_PER_THREAD_SCRATCH_SIZE_LIMIT_IN_BYTES = 0 ](../../../tools/tools-console/shadercompiler/dxc-xbox-defines.md)

### Minimize render target depth in High Dynamic Range

Consider minimizing 64 bits per pixel (bpp) and 128 bpp render targets. 
A render target of 32 bpp (and less) has lower memory, bandwidth, and cache pressure. 

It also provides double-rate color export with an optimized render backend when blending is unavailable. 

<a id="common-graphics-pitfalls-and-solutions"></a>  

## Common graphics issues and solutions 

### Trim mesh level of details for Xbox Series S

In Xbox Series consoles title performance reviews, mesh level of details (LODs) selection is a common issue. 
Xbox Series X has more than twice the geometry throughput of Xbox Series S because Xbox Series X has twice the hardware units that are running at a higher clock speed. 
In addition, Xbox Series S typically runs at a lower resolution. 
The Advanced Technology Group (ATG) frequently sees problems with geometry throughput, small-area culling, and rasterization efficiency because of over-tessellated meshes on Xbox Series S. 
VRS doesn't benefit single pixel triangles. 
Dropping the top mesh LOD, when possible, helps considerably with RAM use. 
Similarly, tune the LOD selection for DXR so lower levels of detail are used more often. 

### Software tone mapping and a second display plane

A second display plane shouldn't be overlooked on Xbox Series consoles games, despite requiring more RAM. 
Fixed hardware, including TVs, can do tone mapping. 
A custom tone mapper might have higher visual quality, but the GPU and memory gains from using the hardware might offer a better choice on Xbox Series S, and possibly Xbox Series X. 
A second display plane can be used for the UI on Xbox Series consoles, even with High Dynamic Range (HDR). 
Gamma-correct blending of display planes is another option on Xbox Series X and Xbox Series S consoles.  

For more information, download and review the following presentations from [Xbox Developer Download Secure Data Storage (SDS)](https://www.microsoft.com/en-us/software-download/gdk).

* Harnessing the Power of the Xbox Series X&#124;S HDR and Display Hardware (Xfest 2022) 
* Xbox Series X&#124;S GPUs Best Practice (Game Stack Live 2021) 

For download instructions, see [Download the Microsoft PowerPoint presentations and videos](#gdk-graphics-presentations). 

For more information about tone mapping, see the HDRAutoToneMapping sample in the [Microsoft GDK console samples](../../../gdk-dev/development-downloads/gdk-samples-list.md).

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

When your title renders at 60 Hz or 120 Hz on Xbox Series S, consider rendering the HUD to a second display plane at 30 Hz. 

### Bank rotation is a bigger benefit on Xbox Series S than Xbox Series X

Bank rotation using multiple render targets dates back to the Xbox One era, but it isn't a significant optimization on Xbox Series X. 
However, for Xbox Series S, it's something to consider; for example, for rendering to g-buffers. 
The API is the same as on Xbox One, so consider reviewing the Bank Rotation sample at [Microsoft GDK console samples](../../../gdk-dev/development-downloads/gdk-samples-list.md). 

### Don't assume that your Xbox Series X DRS regulator settings also work for Xbox Series S

DRS regulators are often tuned for Xbox Series X. 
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

<a id="cpu-software-raster-occlusion-culling"></a>

### CPU software raster occlusion culling 

At the 2013 Game Developers Conference, Intel presented a talk and demo on software occlusion culling. 
Since then, new articles about masked occlusion culling from Intel have superseded the earlier presentation. 
These articles are as follows. 

* [Masked Occlusion Software Culling](https://www.intel.com/content/www/us/en/developer/articles/technical/masked-software-occlusion-culling.html)
* [Merging Masked Occlusion Culling Hierarchical Buffers for Faster Rendering](https://www.intel.com/content/www/us/en/developer/articles/technical/merging-masked-occlusion-culling-hierarchical-buffers-for-faster-rendering.html)

We recommend this implementation for its easy integration and a clean and simple API. 

The source code for both articles is licensed under Apache 2.0 and is available on GitHub at <https://github.com/GameTechDev/MaskedOcclusionCulling>. 

<a id="first-party-title-example-on-lockhart"></a>  

## First-party title example on Xbox Series S 

### Xbox Series S modes

Data from a first-party title shows that about half of Xbox Series consoles players play this game on Xbox Series S. 
This sample size indicates the importance of considering Xbox Series S optimization. 
For this game, there were two modes available to players on Xbox Series S. 

1. 60 Hz: DRS range is 1080&ndash;810p (performance mode) 
1. 30 Hz: DRS range is 1440&ndash;1080p (quality mode) 

These settings are nearly identical to the Xbox Series X options, but with a few differences. 

* To optimize for the performance/RAM on Xbox Series S, resolution of the shadow maps was lowered in addition to reducing the distance of the last shadow map. 
Additionally, there were texture resolution reductions for elements composited at runtime like environments, characters, and the megatexture terrain. 

* For performance, the global illumination volume resolution was lowered and set to update at half the rate of what is seen on Xbox Series X. 

* Specifically, for the 60 Hz mode, the resolution of fog was reduced and screen space ambient occlusion (SSAO) was unavailable. 

Not all elements benefit from scaling between Xbox Series X and Xbox Series S. 
It's important to analyze the costs of the options available to you. 
The following are examples of items that didn't benefit from scaling for this game.

* The resolution of the player asset cube maps was set at 512 &#215; 512 for Xbox Series consoles, even though this is obviously more costly on the Xbox Series S GPU than on the Xbox Series X GPU. 
A resolution of 256 &#215; 256 resulted in a perceptible quality loss on Xbox Series S that wasn't justified by performance gains.  

* Mesh LODs and swap distances were already optimized for use on Xbox Series S so these were shared between console versions. 
In retrospect, there were scaling opportunities here by leaving these current options on Xbox Series S, but on Xbox Series X making some adjustments like increasing the LOD swap distances and increasing tessellation. 

* It's important to remember that this game is forward rendered, meaning that there is more pixel work per vertex compared with a deferred render title.
This game is less likely to exceed the fixed-function vertex processing limits. 

### Using large triangles 

#### RCSM with self-shadowing:

* Runs only on Xbox Series X.
* Is used on selected materials like buildings and walls. 

#### POM:

* Is used on environmental surfaces like terrain and roads.
* Isn't as efficient as RCSM. 
* Can be blended; however, RCSM can't. 
* Environmental surfaces use mega-textures that are composited by the GPU on loading and then cached. 

#### Large triangles benefit from:

* Better rasterization efficiency. 
* Low memory requirement&mdash;BC4/BC5. 
* Easy to LOD. 
* A shared representation with raytracing.
* An improved VRS.

### Dynamic resolution scaling+

Dynamic resolution scaling+ (DRS+) scales settings and resolution. 
In this title, the frequency of cube map updates was reduced from 6 faces per frame to 3 faces per frame. 
The shadow cascade updates were also scaled down from 1 to 0.5 cascades per frame. 

The priorities for scaling varied by mode. 
60 Hz reduced settings and then addressed resolution. 
However, in 30 Hz, it was the opposite. 
Resolution was scaled first and then the settings. 
At 60 Hz, the resolution starts reduced because of the performance focus. 
Any further reductions are noticeable. 
Settings, however, provide optimization without visible reductions in quality. 
Cube map updating, for example, at 30 FPS in 60 Hz mode isn't noticeable. 
Reducing cube map updating to 15 FPS while at 30 Hz is noticeable.

On Xbox Series S in 60 Hz mode, running at 60 Hz/1080p, produced the following results. 

* Six updated cube map faces equaled a frame time of 17.15 ms. 
* Three updated cube map faces equaled a frame time of 16.15 ms. 

With this reduction, you gain 1 ms while staying within the 1080p frame timing. 
Consider doing more cube map face optimizations but remember that resolution is affected. 
The goal is to find the right balance between optimizations and resolution gains.

For comparison:

* At 810p, six cube map faces equaled a time frame of 15.25 ms. 
* Resolution scale equaled a maximum 1.9 ms saving. 
* DRS is still an advantage, but is held in reserve in 60 Hz mode. 

### What about RAM? 

For this title, not much time was spent reviewing memory on Xbox Series S. 
Because the render target aliasing technology was shared across all consoles, the concern was with Xbox One. 

#### RAM optimizations

| Optimization |Xbox Series X (MB)|Xbox Series S (MB)|Delta (MB)|
|--------|-----------|--------------------------------|--------------------------------|
|Environments (textures, geometry, megatexture, ...)|3,280|1,950|1,330|
|Graphics (render targets, GI, shadows, ...)|2,458|1,505|953|
|DXR|1,100|750|350|
|Livery|209|145|64|
|Car|920|876|44|
|General scene|83|54|29|
|UI|114|93|21|
|PopcornFX|93|76|16|

The table shows that one of the largest optimizations for all systems in the title was from scaling textures and geometry in DXR. 

* Memory on Xbox One S was a large problem. 
* Render target aliasing technology was applied to all Xbox consoles. 
* The largest difference was with textures. 

### Minimizing disk space 

The maximum usable disk space available for games on Xbox Series S is about 350 GB, so consider disk space optimizations. 
This can help mitigate a player's dilemma over which games to keep installed on their drive and which ones to uninstall. 

*Intelligent Delivery* is a set of features for reducing the size of game installations. 
For more information, see [Intelligent Delivery](../../common/packaging/overviews/intelligentdelivery.md).

Compression can also yield game size benefits. 
The Xbox Series consoles feature a hardware decompression unit that's capable of decompressing data from NVMe storage into memory with negligible CPU assistance. 
Two compression algorithms are supported. 
The first is a rANS-based compression algorithm designed expressly for BC*n* texture data that we refer to as *BCPack*. 
The second is the familiar Deflate algorithm (used in Zlib, for example) that matches the full [RFC 1950 specification](https://www.ietf.org/rfc/rfc1950.txt).

The decompression pipeline allows these compression algorithms to be used in series without throughput loss. 
Two decompression units act in parallel for a combined write speed that can exceed 6 GB per second. 
To use the decompression units, see [Optimizing compressed content by using DirectStorage and XBTC](../../console/storage/directstorage/directstorage-compression.md). 
This low-level, asynchronous API was designed to minimize CPU overhead when issuing NVMe read requests and exposes fixed functionality such as decompression and texture swizzling operations. 

For more information, see [Xbox Texture Compressor overview (microsoft.com)](../features\graphics\newfeatures\xbtc/xbox-texture-compressor.md).

Samples are available at [Microsoft GDK console samples](../../../gdk-dev/development-downloads/gdk-samples-list.md).

For more information on this first-party title, see the *Xbox Series X&#124;S Common Graphics Pitfalls and Solutions* presentation from Xfest 2022 from [Xbox Developer Download Secure Data Storage (SDS)](https://www.microsoft.com/en-us/software-download/gdk). 

<a id="lockhart-experience-take-aways"></a>  

## Summary: Xbox Series S experience takeaways 

Player feedback gave valuable performance and option insight into what they expected from Xbox Series S games. 
Over half of the Xbox Series consoles player base plays on Xbox Series S.

The most frequent request from players is to have 60 Hz available as an option, even if it means that resolution drops below 1080p. 
They also frequently request the ability to select from multiple playing modes. 
Players want the option to choose their mode and make selections for things like framerate, resolution, and raytracing.

Consider a 40 Hz mode because TVs are likely to support it. 
In addition, you could create a 30 Hz mode so that DRS would automatically run it at a lower resolution and a 25 ms frame time. 

If you had a 30 Hz mode, player feedback shows that more than 1080p would be ideal. 
The 1080p/30 Hz combination is almost considered as the last generation. 
Even 1200&ndash;1440 Hz/30 Hz would be well-received. 

Overall, the best-received Xbox Series S games are specifically created for Xbox Series S. 
Avoid making Xbox Series S an afterthought by decreasing the resolution of your Xbox Series X game. 

Optimize your game with the Xbox Series S players in mind. 
Investigate the settings options to enable 60 Hz offerings, especially before pursuing additional resolution reductions. 
Many AAA games already offer 60 Hz. 
A few even offer 120 Hz first-person games. 
Tools like DRS+ that preserve resolutions are great options to consider when you're building games for Xbox Series S.

<a id="next-steps"></a>  

## Next steps

If you're interested in having ATG look at your title or would like to discuss Xbox Series S optimization, contact your DPM.

If there is something that we missed, or valuable information that could be added here, please let us know. 
We appreciate any feedback on the Xbox Developer Forums that would lead to the improvement of the Xbox platform. 

<a id="gdk-graphics-presentations"></a>

### Download the Microsoft PowerPoint presentations and videos 

1. Go to [Game Development Kit (GDK) downloads](https://www.microsoft.com/en-us/software-download/gdk).

1. Under <b>Select file type</b>, select **Conference Materials**, and then select **Confirm**.

1. Under <b>Select build/version number</b>, choose one of the graphics presentations.

1. Select <b>Download Now</b>, and then wait for the .zip file to finish downloading.

1. Go to your local Downloads folder, and then unzip (extract) the files from the compressed folder.

<a id="gdk-graphics-samples"></a>

### Download the Microsoft Game Development Kit console samples mentioned in this topic

1. Go to [Game Development Kit (GDK) downloads](https://www.microsoft.com/en-us/software-download/gdk).

1. Under <b>Select file type</b>, select **GDK**, and then select **Confirm**.

1. Under <b>Select build/version number</b>, choose the most recent **Microsoft GDKX (Sample only)** option.

1. Select <b>Download Now</b>, and then wait for the .zip file to finish downloading.

1. Go to your local Downloads folder, and then unzip (extract) the files from the compressed folder.

1. Select **GDKSamples** > **Graphics** and then search for the sample.

<a id="see-also"></a>

## See also

[Xbox Series X&#124;S graphics feature overviews](../features\graphics/graphics-newfeatures-toc.md) 

[Xbox Series X&#124;S GPU overview](../overviews/gpu-overview.md) 

[Xbox Series X&#124;S graphics memory overview](../features\graphics/graphics-memory-overview.md) 


