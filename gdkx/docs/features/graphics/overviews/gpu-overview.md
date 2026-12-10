---
author: kenagao
title: "Xbox Series X|S GPU overview"
description: "Describes the architecture of the Xbox Series X&#124;S GPUs and their theoretical performance."
kindex:
- GPU, Overview
- Theoretical performance
- GPU, Architecture
- GPU, Hardware
- GPU, Cache
- GPU, Memory
- GPU, Termonology
- DXR, GPU Overview
- Raytracing, GPU Overview
- VRS, GPU Overview
- NGG, GPU Overview
- Mesh Shaders, GPU Overview
- Sampler Feedback, GPU Overview
- SFS, GPU Overview
- RB+, GPU Overview
- DPBB, GPU Overview
- Deferred Primitive Batch Binning, GPU Overview
- WGP, GPU Overview
- SIMD, GPU Overview
- CU, GPU Overview
- DCC, GPU Overview
- HDR, GPU Overview
- Texture Compatibility, GPU Overview
- Parameter Cache, GPU Overview
- HTile, GPU Overview
ms.author: kenagao
ms.topic: article
edited: 05/13/2024
ms.date: '08/01/2022'
permissioned-type: private
---

# Xbox Series X&#124;S GPU Overview

## Introduction

The Xbox Series X&#124;S GPUs have different hardware feature sets compared with the Xbox One GPU. To fully take advantage of the Xbox Series X&#124;S GPUs to achieve the best in-game performance, it is important to have full knowledge of its hardware. In this document, the architecture of the Xbox Series X&#124;S GPUs is described with reference to its theoretical performance. Please note that details are subject to change in accordance with future updates.

## Terms and abbreviations

The terms used in this page are summarized in Table 1. While some abbreviations are standard, others may be specific to this document. Detailed descriptions of each term are provided in the relevant subsections of this page.

**Table 1. Terms on this page.**

|Abbreviation|Term|Description|
|--- |--- |--- |
|AS|Amplification Shader|Shader stage that precedes MS (Mesh Shader)|
|CB|Color Block|Hardware block for writing and blending color|
|CP|Command Processor|Hardware block for processing commands from CPU|
|CPC|Command Processor Compute|Hardware block in CP for managing compute pipeline|
|CPF|Command Processor Fetcher|Hardware block in CP for command fetch operation|
|CPG|Command Processor Graphics|Hardware block in CP for managing graphics pipeline|
|CS|Compute Shader|A general-purpose shader|
|CU|Compute Unit|CU is the hardware block in the Xbox One GPU which runs shaders. WGP of the Xbox Series X&#124;S GPUs is logically equivalent to two CUs in the Xbox One GPU|
|DB|Depth Block|Hardware block for writing and testing depth/stencil|
|DPBB|Deferred Primitive Batch Binning|Feature to accumulate rasterized pixels which share a single PS in screen space tiles whose dimensions correspond to RB+ cache lines|
|DPP|Data Parallel Processing|Operations enabling vector ALU instructions to exchange data with other threads|
|DS|Domain Shader|Shader stage for transforming tessellated vertex positions|
|ES|Export Shader|Shader stage for processing vertices prior to GS (Geometry Shader)|
||Fast Launch|Special launch mode which can be enabled in NGG pipeline. MS (Mesh Shader) uses this launch mode|
|GDS|Global Data Share|64 KB of GPU accessible on-chip memory which can be shared within entire GPU|
|GE|Geometry Engine|Hardware block to fetch indices and distribute it to each SA (Shader Array) for vertex shading. Tessellation block is included|
|GS|Geometry Shader|Shader stage for generating vertices|
|HS|Hull Shader|Shader stage for manipulating control points and calculating tessellation factors|
|I cache|Instruction cache|Cache for shader instructions. Single instance per WGP|
|K cache|Constant cache|Cache for shader constants. Single instance per WGP|
|L0 cache|Level 0 cache|Cache shared across CU. Two instances per WGP. Also referred to as TCP (Texture Cache per Pipe) or V cache (Vector cache)|
|L1 cache|Level 1 cache|Cache shared across SA. Single instance per SA|
|L2 cache|Level 2 cache|Cache shared across GPU|
|LDS|Local Data Share|128 KB of on-chip memory which can be shared among each threadgroup|
|LS|Local Shader|Shader stage for processing patch control points|
|MS|Mesh Shader|Shader stage for exporting vertices, indices and primitive data to PA (Primitive Assembler)|
|NGG|Next Generation Geometry|New geometry pipeline introduced for achieving higher primitive throughput which runs MS|
|PA|Primitive Assembler|Hardware block for performing primitive culling, viewport transformation and primitive setup for rasterization|
|PBB|Primitive Batch Binner|Hardware block for binning primitives for deferred shader mechanism before rasterization|
|PS|Pixel Shader|Shader stage for pixel shading|
||Packer|SC's internal block packs quads to send it to SPI for pixel shading. Each SC contains two Packers|
||Parameter Cache|Hardware block for storing exported vertex parameters|
||Position Cache|Internal buffer in SX to store position data exported from VS|
||Primitive Shader|Shader stage which runs as a merged GS shader stage in NGG|
|RB|Render Backend|Hardware block which contains DB and CB|
|SA|Shader Array|Collections of hardware blocks including several WGPs, one PA, one SC, one SX (Shader Export), and two RBs|
|SC|Scan Converter|Hardware block for determining pixels based on geometries|
|SE|Shader Engine|Collections of two SAs including SPI (Shader Processor Input) and Parameter Cache|
|SFS|Sampler Feedback for Streaming|Feature to retrieve texture sampling patterns|
|SGPR|Scalar General Purpose Register|A 32-bit temporary register used by the scalar ALU in each shader core. 128 SGPRs are statically allocated for a wave|
|SIMD|Single Instruction Multiple Data|Hardware block which contains ALUs. There are four instances per WGP. On the Xbox Series X&#124;S GPUs, SIMD32 executes an instruction on 32 threads simultaneously|
|SPI|Shader Processor Input|Hardware block for allocating shader resources and launching waves|
|SQ|Sequencer|Hardware block for managing wave operations|
|SX|Shader Export|Hardware block for exporting pixels to DB and CB|
|TA|Texture Address|Hardware block for translating texture/buffer addresses|
|TD|Texture Data|Hardware block for filtering/converting fetched texture/buffer data|
||Thread|A single execution instance of a shader; for example, one running vertex or pixel|
||Threadgroup|A collection of one or more waves that run on the same WGP and share access to an area of the LDS|
|UTC|Unified Translation Cache|Hardware block for translating logical address to physical address|
|VGPR|Vector General Purpose Register|A 32-bit temporary register used by the vector ALU. VGPR has 32 lanes where each lane corresponds to one of the 32 threads in a shader vector|
|VS|Vertex Shader|Shader stage for processing vertices|
||wave32/64|A group of 32/64 threads that will be executed in lockstep|
|WGP|Work Group Processor|Collection of hardware blocks which runs shader. A WGP consists of four SIMD32s, two sets of TA and TD, two L0 caches, shared I cache, K cache, and a LDS|

<br/>

## The simplified block diagram of the Xbox Series X GPU


![Xbox Series X GPU block diagram (simplified).](gpu_overview_block_diagram.png)  
**Figure 1.  Xbox Series X GPU block diagram (simplified).**
<br/>

Figure 1 describes the Xbox Series X GPU. The Xbox Series X GPU consists of two SEs, where each SE has two SAs. Each SA has WGPs which run shaders, and RBs which output color and depth.

![Basic flow of graphics pipeline and compute pipeline.](gpu_overview_pipeline.png)  
**Figure 2. Basic flow of graphics pipeline and compute pipeline.**
<br/>

Individual hardware block is responsible for each stage in the graphics pipeline and the compute pipeline. Figure 2 illustrates basic pipeline flow for graphics and compute:

1. At the top of pipeline, the CP receives and interprets commands from DRAM.
2. The CP issues draw calls to the GE or submits dispatches to the SPI.
3. The SPI distributes work items to the WGPs for shading.
4. a. The SX receives the vertex positions exported from Vertex Shader for the issued draw calls.<br/>
   b. Output of Compute Shader goes into memory via caches.
5. The PA sets up primitives from the exported vertex positions and performs culling, and then the surviving primitives are rasterized in the SC.
6. Each of the rasterized quads goes to the SPI again.
7. The SPI launches waves for pixel shading.
8. The SX receives the pixel color data exported from Pixel Shader.
9. The RBs output the pixel color data to display.

There are L2 caches for the entire GPU and L1 caches in each SA. Additionally, the WGP contains L0 cache (WGP details are described later in this page). Here, only the L2 cache communicates with DRAM. UTC L2 and L1 cache (and L0 cache in WGP) are responsible for translating virtual addresses into physical addresses. GDS is the globally shared memory in the GPU and is exposed to support the use of Ordered Append (ds_ordered_count).

While not illustrated here, the Xbox Series S GPU shares the same architecture as the Xbox Series X GPU. Because the Xbox Series X&#124;S GPUs have the same architecture, there is no need to consider feature differences between the two GPUs. The same code will run on both GPUs.

While the Xbox Series X&#124;S GPUs share the same architecture, there are some hardware differences in the two GPUs which will result in performance differences. In the Xbox Series X GPU, there are 4 SAs, while there are only 2 SAs in the Xbox Series S GPU. Furthermore, there are 26 WGPs in the Xbox Series X GPU and only 10 WGPs in the Xbox Series S GPU in total. Another difference is memory size. In Xbox Series X, there is 13 GB of title memory which consists of 10 GB of GPU Optimal title memory and 3 GB of Standard title memory. On the other hand, Xbox Series S has ~7.7 GB of GPU Optimal title memory, and another 0.5GB of Standard memory. The details of Xbox Series X&#124;S memory are documented in the [Xbox One vs. Xbox Series X&#124;S CPU and memory](../../../gdk-dev/console-dev/overviews/system/XboxOne-vs-ProjectScarlett.md) page. As noted above, the same code will run on the Xbox Series X&#124;S GPUs and the hardware differences result in performance difference only. The details of theoretical performance will be summarized later in this page.

## Features of the Xbox Series X&#124;S GPUs

As you can see from Figure 1, there is a large difference from the previous Xbox One generation. The ESRAM in the Xbox One GPU was removed in the Xbox One X GPU, and this is also the case for the Xbox Series X&#124;S GPUs. Furthermore, in the Xbox Series X&#124;S GPUs, the geometry front end has changed compared to the Xbox One GPU. The Xbox Series X&#124;S GPUs have new hardware block for geometry processing called Geometry Engine which supports new geometry pipeline referred to as Next Generation Geometry (NGG) pipeline. Additionally, all data communication with DRAM is via the L2 cache, and the L1 cache layer is a new addition to the Xbox Series X&#124;S GPUs. L1 cache is in SA, and SA also incorporates WGPs; this is a new hardware concept compared to the previous generation. 2 CUs in the previous generation are now equivalent to a single WGP.

The Xbox Series X&#124;S GPUs have various features for enabling better performance and enhanced visual expression. Some of the most important features are shown below:

* **Hardware raytracing**<br/>Xbox DirectX Raytracing (XDXR), which is the customized implementation of DirectX Raytracing for Xbox Series X&#124;S console, is supported via Xbox extensions to utilize dedicated GPU raytracing hardware and its capability to accelerate intersection tests. Please refer to [Raytracing and DXR](../features\graphics\newfeatures\raytracing/rt-overview.md) page for details.

* **Hardware Variable Rate Shading**<br/>Variable Rate Shading is a feature to optimize pixel shading performance by running one pixel shader thread for multiple pixels. Xbox Series X&#124;S supports both VRS Tier 1.0 and 2.0. Please refer to [Variable Rate Shading overview](../features\graphics\newfeatures\vrs/vrs-overview.md) page for details.

* **Next Generation Geometry support**<br/>Next Generation Geometry is a graphics pipeline that has new hardware shader stages for processing geometry, including Primitive Shaders and Surface Shaders, to enable better performance. Details are described later in this page; for Mesh Shader specifically, please refer to the [Mesh Shader pipeline overview](../features\graphics\newfeatures\ms/ms-overview.md) page.

* **Sampler Feedback**<br/>Sampler Feedback allows the GPU to indicate when a shader attempts to sample from specific memory regions of a texture. When combined with LOD-clamping, this can be used to inform a texture streaming system, referred to as "Sampler Feedback for Streaming" or simply "SFS". Another application is with texture shading, where regions of dynamic textures can be lazily updated on demand. Please refer to the [Sampler Feedback overview](../features\graphics\newfeatures\sfs/sf-overview.md) page for details.

* **Hardware decompression with BCPack**<br/>The Xbox Series X&#124;S GPUs include a hardware decompression unit that is capable of decompressing data directly from storage into memory. In addition to the familiar Zlib, a new rANS-based compression algorithm for BCn texture data is supported. This algorithm is referred to as BCPack. Please refer to the [Xbox Texture Compressor (XBTC)](../newfeatures/xbtc/xbox-texture-compressor.md) page for details.

* **RB+**<br/>RB+ is an optimized render backend which allows doubling pixel fill rate in the case of opaque writes at 32bpp or less. Also, RB+ requires double quads to be aligned to 4x2 pixel blocks in the screen space. When RB+ is enabled, pixel fill rate will only be a bottleneck in a limited number of scenarios because memory bandwidth will become the bottleneck before the pixel fill rate reaches its theoretical limit.
<br/>This feature will be automatically enabled except in each of the cases below:
  * ```D3D12XBOX_PIPELINE_STATE_FLAG_DISABLE_RB_PLUS``` flag is defined when creating the pipeline state object
  * Bit depth of render target is more than 32
    * As RB+ is enabled on a pipeline basis, if even one render target of MRTs is 64bpp, RB+ will be disabled for the draw
  * Two consecutive quads are not aligned to 4x2 pixel blocks in the screen space
  * Blending is enabled
  * Pixel shaders running at 'sample' rate
  * 4x or 8x AA is used and the tile is not trivially accepted
  * SV_Coverage is enabled
  * Z import is enabled
  * 1x2 VRS is used 
    * In other coarse VRS rates, while RB+ will be enabled, its pixel launch rate will be halved. Still, because the number of threads launched will be decreased thanks to VRS, peak rate can be still achieved
    * If CMask is enabled at the same time, RB+ will be disabled regardless of VRS rate

* **Deferred primitive batch binning (DPBB)**<br/>This feature accumulates rasterized pixels which share a single PS in screen space tiles whose dimensions correspond to RB+ cache lines. Repeated access to memory and repeated decompress/compress in Delta Color Compression (DCC) can be avoided with this feature.

* **New HDR render target format**<br/>
```DXGI_FORMAT_R9G9B9E5_SHAREDEXP``` is now a writeable format available for RTV and UAV. This format can take advantage of RB+ with improved image quality over ```DXGI_FORMAT_R11G11B10_FLOAT``` except in rare, high-saturation situations (e.g. bright blue gradients).

* **Texture compatibility of compressed surfaces**<br/>
The Xbox Series X&#124;S GPUs can now read DCC UAVs, swap chain buffers and DMA sources/destinations in addition to those already supported by the Xbox One X GPU.

* **Two hardware display planes**<br/>Title can use two display planes each of which has independent resolution and color space. For example, one plane can be used for rendering UI at native resolution and the other can be used for rendering in-game world at dynamic resolution.

* **Data Parallel Processing**<br/>Data Parallel Processing enables a vector ALU to use data from different lanes instead of its own lane. DPP operates on a group of threads (8 threads for arbitrary swizzles and 16 threads for predefined swizzles) and can be utilized through wave intrinsics.

* **HDMI 2.1 feature support**<br/>HDMI2.1 features are supported including 4K/120Hz, VRR and ALLM.

## Performance

The following table describes the expected performance of the Xbox Series X&#124;S GPUs. As mentioned above, while the Xbox Series X&#124;S GPUs share the same architecture and the same code can be run, there are differences in performance. Please note that the data in the table is based only on hardware specifications. For various reasons, theoretical peak performance can be difficult or impossible to achieve with real-world processing loads.

**Table 2. Summary of performance of the Xbox Series X&#124;S GPUs.**

| Stat                                                                             | Xbox Series X GPU                                                   | Xbox Series S GPU                                                 |
|----------------------------------------------------------------------------------|--------------------------------------------------------------------------------|------------------------------------------------------------------------------|
| Clock rate                                                                       | 1825 MHz                                                                       | 1563 MHz                                                                     |
| **Compute**                                                                          |
| Number of WGPs                                                                   | 26                                                                             | 10                                                                           |
| Instruction issue rate (vector ALU)                                              | 4 SIMDs/WGP * 26 WGPs = 104 instructions/clock                                 | 4 SIMDs/WGP * 10 WGPs = 40 instructions/clock                                |
| FLOPs                                                                            | (1 mul + 1 add) * 32 threads * 104 instructions/clock * 1825 MHz = 12.1 TFLOPs | (1 mul + 1 add) * 32 threads * 40 instructions/clock * 1563 MHz = 4.0 TFLOPs |
| **Geometry** |
| Primitive rate (post-cull)                                                       | 4 prims/clock * 1825 MHz = 7.3 Gprims/sec                                      | 2 prims/clock * 1563 MHz = 3.1 Gprims/sec                                    |
| Vertex rate (post-cull)                                                          | 4 verts/clock * 1825 MHz = 7.3 Gverts/sec                                      | 2 verts/clock * 1563 MHz = 3.1 Gverts/sec                                    |
| **Raytracing**                                                                      |
| Ray-AABB intersection test rate                                                  | 2 TDs/WGP * 26 WGPs *  4 AABBs/query * 1825 MHz = 379.6 giga AABBs/sec         | 2 TDs/WGP * 10 WGPs * 4 AABBs/query * 1563 MHz = 125.0 giga AABBs/sec        |
| Ray-triangle intersection test rate                                              | 2 TDs/WGP * 26 WGPs *  1 triangle/query * 1825 MHz = 94.9 giga triangles/sec   | 2 TDs/WGP * 10 WGPs * 1 triangle/query * 1563 MHz = 31.3 giga triangles/sec  |
| **Memory and cache**                                                                 |
| Memory size                                                                      | 10 GB (GPU-Optimized)3 GB (Standard)                                           | 7.5 GB                                                                       |
| Memory bandwidth                                                                 | 560 GB/sec (GPU-Optimized)336 GB/sec (Standard)                                | 224 GB/sec                                                                   |
| K cache size                                                                     | 16 KB/WGP * 26 WGPs = 416 KB                                                   | 16 KB/WGP * 10 WGPs = 160 KB                                                 |
| I cache size                                                                     | 32 KB/WGP * 26 WGPs = 832 KB                                                   | 32 KB/WGP * 10 WGPs = 320 KB                                                 |
| LDS size                                                                         | 128 KB/WGP * 26 WGPs = 3.3 MB                                                  | 128 KB/WGP * 10 WGPs = 1.3 MB                                                |
| L0 cache size                                                                    | (16 KB * 2)/WGP * 26 WGPs = 832 KB                                             | (16 KB * 2)/WGP * 10 WGPs = 320 KB                                           |
| L1 cache size                                                                    | 128 KB/SA * 4 SAs = 512 KB                                                     | 128 KB/SA * 2 SAs = 256 KB                                                   |
| L2 cache size                                                                    | 5 MB                                                                           | 2 MB                                                                         |
| GDS size                                                                         | 64 KB                                                                          | 64 KB                                                                        |
| Position cache size                                                              | 64 KB * 4 SXs = 256 KB                                                         | 64 KB * 2 SXs = 128 KB                                                       |
| Parameter cache size                                                             | 1 MB                                                                           | 512 KB                                                                       |
| **Fetch**                                                                            |
| Point-sampling fetch rate; bilinear-sampling fetch rate (<= 64 bpp)                | 4 threads/clock * 2 TDs * 26 WGPs * 1825 MHz = 379.6 Gthreads/sec              | 4 threads/clock * 2 TDs * 10 WGPs * 1563 MHz = 125.0 Gthreads/sec            |
| Bilinear-sampling fetch rate (> 64 bpp); trilinear-sampling fetch rate (<= 64 bpp) | 2 threads/clock * 2 TDs * 26 WGPs * 1825 MHz = 189.8 Gthreads/sec              | 2 threads/clock * 2 TDs * 10 WGPs * 1563 MHz = 62.5 Gthreads/sec             |
| Trilinear-sampling fetch rate (> 64 bpp)                                         | 1 thread/clock * 2 TDs * 26 WGPs * 1825 MHz = 94.9 Gthreads/sec                | 1 thread/clock * 2 TDs * 10 WGPs * 1563 MHz = 31.3 Gthreads/sec              |
| Texture Load rate (1-component)                                                  | 16 threads/clock * 2 TDs * 26 WGPs * 1825 MHz = 1518.4 Gthreads/sec            | 16 threads/clock * 2 TDs * 10 WGPs * 1563 MHz = 500.2 Gthreads/sec           |
| Buffer Load rate (1-component)                                                   | 32 threads/clock * 2 TDs * 26 WGPs * 1825 MHz = 3036.8 Gthreads/sec            | 32 threads/clock * 2 TDs * 10 WGPs * 1563 MHz = 1000.3 Gthreads/sec          |
| Texture/Buffer Load rate (2-component)                                           | 16 threads/clock * 2 TDs * 26 WGPs * 1825 MHz = 1518.4 Gthreads/sec            | 16 threads/clock * 2 TDs * 10 WGPs * 1563 MHz = 500.2 Gthreads/sec           |
| Texture/Buffer Load rate (3, 4-component)                                        | 8 threads/clock * 2 TDs * 26 WGPs * 1825 MHz = 759.2 Gthreads/sec              | 8 threads/clock * 2 TDs * 10 WGPs * 1563 MHz = 250.1 Gthreads/sec            |
| **Output**                                                                           |
| Number of color/depth blocks                                                     | 8                                                                              | 4                                                                            |
| Pixel fill rate                                                                  | 4 pixels/clock * 8 RBs * 1825 MHz = 58.4 Gpixels/sec                           | 4 pixels/clock * 4 RBs * 1563 MHz = 25.0 Gpixels/sec                         |
| Pixel fill rate (RB+)                                                            | 8 pixels/clock * 8 RBs * 1825 MHz = 116.8 Gpixels/sec                          | 8 pixels/clock * 4 RBs * 1563 MHz = 50.0 Gpixels/sec                         |
| Pixel hierarchical Z cull rate                                                   | 1 tile/clock * 8 DBs * 1825 MHz = 14.6 Gtiles/clock                            | 1 tile/clock * 4 DBs * 1563 MHz = 6.3 Gtiles/clock                           |
| Sample Z cull rate                                                               | 16 samples/clock * 8 DBs * 1825 MHz = 233.6 Gsamples/sec                       | 16 samples/clock * 4 DBs * 1563 MHz = 100.0 Gsamples/sec                     |

## Details of the Xbox Series X&#124;S GPUs

In this section, the details of important components of the Xbox Series X&#124;S GPUs will be described.

### Command Processor

The Command Processor (CP) is located at the top of the pipeline. The CP manages two types of pipeline: the graphics pipeline and the compute pipeline. The CP includes the Command Processor Fetcher (CPF) for command fetch operations, the Command Processor Graphics (CPG) for managing the graphics pipeline and the Command Processor Compute (CPC) for the compute pipeline. 

The CPG handles two graphics pipes, one for the system and the other for titles. Each pipe has a command queue for scheduling its workloads. The Command queue works as a ring buffer and its'sometimes referred to as the Primary Ring Buffer. An ```ID3D12CommandQueue``` created with ```D3D12_COMMAND_LIST_TYPE_DIRECT``` virtualizes this graphics command queue from the graphics pipe for titles. Command buffers generated by titles are submitted to this command queue by the driver and the CPF will start fetching the command buffer once the driver has kicked-off the queue. The CPG has an internal DMA engine which transfers data between register/L2 cache/memory.

The CPC handles four compute pipes. Each compute pipe has eight command queues internally. Those queues correspond to ```ID3D12CommandQueue``` created with ```D3D12_COMMAND_LIST_TYPE_COMPUTE```. Command buffers submitted to compute command queues support Dispatch only, and Draw is not allowed to be executed. The CPC processes command buffers submitted to its command queues in parallel with the CPG. Therefore, those compute pipes are often referred to as Async Compute pipes. WGP are sometimes not fully utilized with graphics workload just because the overhead of fixed HW functions can significantly stall the pipeline. Running async compute workloads simultaneously with graphics workloads can efficiently increase WGP utilization.

Command buffers consist of streams of GPU packets referred to as PM4 packets. Each API call to ```ID3D12GraphicsCommandList``` is translated to PM4 packets by the driver and written into a command buffer. The Micro Engine of each CPG and CPC programs HW registers based on the packets and issues draws/dispatches to the downstream blocks. Also, the CP manages synchronization between draws/dispatches and writes fences to notify completion of workloads, which can involve cache operations to maintain coherency.

The Xbox Series X&#124;S GPUs have eight GPU contexts to manage graphics register states for draws. One context is reserved for the system, so there is a maximum of seven GPU contexts that can be in-flight for the title. Once the CPG processes a packet that changes graphics register state, the CPG needs to allocate a new context when a subsequent draw starts. Each context is not freed until the associated draws finish and a context-done event is signaled from the end of pipeline. If all seven contexts are outstanding while a new context needs to be allocated, the CP stalls at the top of pipeline until one of them becomes available, which can have negative impact on the performance.

### Geometry Engine

As previously described, the Geometry Engine (GE) is responsible for fetching and setting up indices. GE contains Tessellator and dedicated DMA engine for index fetch. When the GE receives data from the CP, it will fetch indices from memory and then interpret the indices for understanding how points, lines and triangles are connected as topologies. Duplicated vertices will be identified in the GE. Here, the GE can reuse up to 30 vertices. When Geometry Shading is enabled, the GE will generate and launch ES and GS. When tessellation is enabled, GE will generate and launch LS and HS, perform tessellation and then launch the DS as appropriate. 

The GE supports three pipelines: Back Compatibility, Legacy Graphics and Next Generation Graphics (NGG). In the Legacy Graphics pipeline, the old geometry pipeline is implemented via the new hardware. In contrast, NGG is the new geometry pipeline. NGG supports two launch modes; regular launch mode in similar fashion to Legacy pipeline and new faster wave launch mode. While launch rate is bound by index fetch rate in GE in the regular launch mode, index processing and Tessellator in GE will be disabled and launch rate will be bound by SPI wave launch rate in the faster wave launch mode. This "Fast Launch" mode will be enabled for Mesh Shader and allows the geometry pipeline to achieve higher primitive throughput.

The relevant DirectX APIs and hardware in each pipeline is summarized in Table 3. As you can see, the GS is always involved in hardware in NGG. NGG launches Primitive Shaders and it runs as a merged GS shader stage. For details of the pipeline which involves Mesh Shader APIs (MS), please refer to the [Mesh Shader pipeline overview](../features\graphics\newfeatures\ms/ms-overview.md) page.

**Table 3. Relationship between DirectX API shader stages and hardware shader stages in each pipeline.**  
![Relationship between DirectX API shader stages and hardware shader stages in each pipeline.](gpu_overview_gfx_pipelines.png)
<br>

### Primitive Assembler and Scan Converter
Primitive Assembler (PA) is responsible for transforming vertices into primitives and performing zero-area/face/small primitive/frustum culling, frustum/user clip plane clipping, and viewport transform for rasterization.

Scan Converter (SC) is the hardware block that performs rasterization. SC determines which pixels will be rendered in screen space by scanning the primitives input to the SC. Firstly, SC walks supertiles, which consist of 4x4 tiles. Subsequently, SC walks tiles within a supertile where each tile is 8x8 pixels. Finally, the rasterization is done on 2x2 pixels quads within a tile. The relationship between supertiles, tiles and quads is illustrated in Figure 3.

![SC walks supertiles, tiles and quads.](gpu_overview_sc.png)  
**Figure 3. SC walks supertiles, tiles and quads.**
<br>

Each SA includes a single PA and SC, so 4 PAs and 4 SCs in total in the Xbox Series X GPU and 2 PAs and 2 SCs in the Xbox Series S GPU. There is a crossbar between each of PAs and SCs, and it is possible that a PA will communicate with SCs which are not necessarily in the same SA. Each PA will communicate with each SC, depending on the area where the primitive hits.

In the Xbox Series X&#124;S GPUs, conservative rasterization is supported. In conservative rasterization, a pixel shader will be invoked if a pixel is at least partially covered. This feature is especially useful for collision detection and occlusion algorithms.

When a primitive is not large enough to be rendered in screen space, such a primitive is filtered in PA and will not be sent to SC for rasterization in order to reduce the workload. This small primitive filter feature will be disabled when conservative rasterization is enabled.

### Shader Processor Input

The Shader Processor Input (SPI) accumulates shader input data from GE such as indices/primitives to launch waves processing vertices (VS/ES/GS/LS/HS), quad data from SC and exported vertex parameter data from SX to launch PS waves. Also, CP gets SPI to initiate CS waves directly for dispatches from both graphics pipe and async compute pipe. SPI allocates resources such as VGPRs, optionally LDS, barriers, scratch space, initializes SGPRs, VGPRs and LDS with required shader state and then launches a work item on a WGP.

Each work item is wave32 or wave64. Table 4 summarizes wave launch rate for each shader stage. In PS, wave64 requires twice the number of clocks that wave32 requires. Please note that wave launch rate will be decreased depending on the number of VGPRs initialized at wave launch. SPI can initialize 2 VGPRs per cycle for launching PS waves.

**Table 4. Wave launch rate (per SPI).**

|        | **Maximum wave launch rate per clock (wave32)** | **Maximum wave launch rate per clock (wave64)** |
| :------: | :-----------------------------------------------: | :-----------------------------------------------: |
| **PS** | **1**                                           | **0.5**                                         |
| **CS** | **1**                                           | **0.5**                                         |
| **MS** | **0.5**                                         | **0.25**                                        |

<br>

### Work Group Processor

Work Group Processor (WGP) is a newly introduced hardware group in the Xbox Series X&#124;S GPUs which executes waves sent from SPI. The Xbox Series X GPU has 26 WGPs and the Xbox Series S GPU has 10 WGPs. The block diagram of one WGP is illustrated in Figure 4. 

![Detailed view of one WGP.](gpu_overview_wgp.png)  
**Figure 4. Detailed view of one WGP.**
<br>

WGP can be considered as 2 CUs. There is 128 KB of LDS which is used for sharing data between WGP work items. LDS is also responsible for providing vertex parameter data to PS. LDS has 32 banks for each CU, so 64 banks in total. Each CU has access to the respective 32 banks. Each WGP has SIMDs which contain SQ and ALUs for various shader instructions. Here, for shader instructions and constants, I cache and K cache are used. On the Xbox One, a SIMD16 executes a vector instruction on 64 threads (wave64) at the same time in lockstep. Therefore, this requires 4 clocks per vector ALU to complete all the 64 threads. On the other hand, on the Xbox Series X&#124;S GPUs, the Sequencer (SQ) in each SIMD32 executes a vector instruction on 32 threads (wave32) at the same time in lockstep. This means it only requires 1 clock per vector ALU to complete all the 32 threads. One of the design goals of the Xbox Series X&#124;S GPUs is to improve single-threaded performance, and the pipeline allows smaller workloads to be quickly processed.

WGP has two sets of Texture Address (TA) and Texture Data (TD). The TA and TD handle all texture/buffer operations (load, store, sample).

The TA is responsible for computing texture/buffer addresses. The TA converts texture coordinates or buffer indices to target addresses based on descriptors, and issues memory requests to the L0 cache. The TA computes Mipmap LODs from gradients and generates an appropriate number of samples for the specified sampler filter. The TA can effectively coalesce memory requests if threads in a wave access the same cache line. Optimizing access patterns or data layout to have requests coherent is important for performance.

The TD is responsible for converting texture/buffer data into the appropriate format based on descriptors. The TD receives raw texture/buffer data from the L0 cache and converts it for use in the shader. Fetched texels are filtered depending on the sampler setting, applied digamma, and normalized to floating-point values as necessary. 

TA and TD are extended to support raytracing on the Xbox Series X&#124;S GPUs. The TA handles new vector memory instruction which returns a result of ray intersection testing to the shader. The TA issues memory requests to fetch BVH data pointed in the instruction. The TD internally has ray intersection engine which is fixed function to perform Ray-AABB or Ray-Triangle intersection testing on fetched BVH data.

Each SIMD has VGPRs and SGPRs. On the Xbox One GPU, there are 256 VGPRs and 512 SGPRs, and occupancy can be 1-10 waves. On the Xbox Series X&#124;S GPUs, there are 1024 VGPRs and 2560 SGPRs. Each VGPR consists of 32 lanes, each 32 bits wide. A wave can use 256 VGPRs at most (multiples of 8 in wave32 and multiples of 4 in wave64), and 128 SGPRs are statically allocated for a wave. On the Xbox Series X&#124;S GPUs, occupancy can be from 4 to 20 in the case of wave32 and from 2 to 20 in the case of wave64 depending on the number of VGPRs and amount of LDS each wave utilizes. Because a static number of SGPRs will be allocated for a wave, the number of SGPRs does not have an influence on occupancy. Table 5 describes the relationship between VGPRs used in a wave and occupancy assuming that all waves are from the same shader program.

The barrier resource can affect the occupancy too. The barrier resource is required for the s_barrier instruction which is used to synchronize waves in a threadgroup and is typically inserted by compiler for ```GroupMemoryBarrierWithGroupSync()``` or ```AllMemoryBarrierWithGroupSync()```. This resource is allocated for any threadgroup that is formed of multiple waves. There could be no more than 32 such threadgroups per WGP. Therefore, if a threadgroup contains only two waves, there can be only 64 waves running per WGP out of 80 possible.

**Table 5. Relationship between VGPRs used in a wave and occupancy.**  
![Relationship between VGPRs used in a wave and occupancy.](gpu_overview_wave_occupancy.png)
<br>

### Shader Export and Parameter Cache

The Shader Export (SX) is responsible for managing exported position data from VS and color data from PS. In addition, SX handles indices that MS exports along with position and vertex attributes. SX has on-chip memories to store those exported data.

Each SX per SA has a 64 KB Position Cache which contains the position data exported from VS. The Xbox Series X and S have 256 KB and 128 KB Position Cache respectively in total. This Position Cache contains not only position data associated with the SV_Position semantic, but also exported data associated with other system semantics. Other vertex output parameters associated with user semantics are stored in the Parameter Cache which is separate block from SX. The Xbox Series X has 1 MB Parameter Cache which can store 64K float4 parameters. The Parameter Cache is 512 KB on the Xbox Series S. Both position data and vertex parameters will be fetched by PA for following pixel shading.

The VS occupancy is limited by the size of data exported from a vertex shader to the Position Cache and the Parameter Cache. In the entire GPU, the size of the Parameter Cache is four times as large as the size of the Position Cache. If four or less vertex parameters (assuming each parameter is float4 here) are exported along with position data (float4), the Position Cache will be limiting factor of VS occupancy. In other words, if size of vertex parameters exceeds 4 times of position data size, the parameter cache will become limiting factor. Parameter Cache space for vertex output parameters is normally allocated before launching VS waves. However, hardware can launch additional VS waves even if there is no available space physically. Space for additional waves is allocated after vertex shading starts and the export instruction will stall until the space becomes available (a.k.a Late VS Alloc). Higher VS occupancy is effective to hide VS latency and VS-bound pass such as depth-only pass will have performance gain. The number of VS waves with Late Alloc can be controlled through MaxWavesWithLateAllocParameterCache field of ```D3D12XBOX_GRAPHICS_SHADER_LIMITS_DESC```.

The SX contains one color export buffer per RB and one scoreboard per Packer. The scoreboard ensures that the export buffer is freed in wave launch order. If shading cost of each PS wave within a draw is highly varying, a wave happens to wait for export buffer to be freed by a wave launched earlier even if the wave is ready to be terminated.

### Depth Block and Color Block

Output from pixel shading goes to the Depth Block (DB) and Color Block (CB) and is then written to color/depth render targets. Pixel fill rate in the Xbox Series X GPU is 58.4 Gpixel/sec and the corresponding rate in the Xbox Series S GPU is 25.0 Gpixel/sec. As mentioned previously, the Pixel fill rate can be doubled via RB+ to 116.8 Gpixel/sec and 50.0 Gpixel/sec respectively.

DB is responsible for depth and stencil tests to determine which pixel are visible. As is the case in the Xbox One GPU, hierarchical Z (Hi-Z) is supported. Hi-Z is the tile-based depth test which happens at the top of DB pipeline. The approximate depth range in each tile is stored into the hierarchical depth data (referred to as HTile) to provide a performance boost during depth tests. HTile contains 32-bit information for each tile (8x8 pixels). The encoding for HTile depends on whether Stencil is enabled and/or VRS is utilized as can been seen in Figures 5 - 8. zMax and zMin represent the maximum and minimum depth 14-bit values in the tile. On the other hand, zRange has a 14-bit fixed-point value and 6-bit delta value. zMask indicates how many Z planes, representing compressed depth data, are included. These allow the GPU hardware to reduce bandwidth consumption. The meaning of each zMask value is summarized in Table 6. sRes0 and sRes1 are the results of hierarchical Stencil pretests and sMem represents the Stencil memory format. The meaning of each sMem value is described in Table 7. Please refer to the "HiZDecode" and "HiStencil" in the [Microsoft Game Development Kit samples list](../../../gdk-dev/development-downloads/gdk-samples-list.md) topic for implementations for reading these data.

![HTile encoding: not including stencil or VRS information.](gpu_overview_htile_no_stencil_no_vrs.png)  
**Figure 5. HTile encoding: not including stencil or VRS information.**
<br/>

![HTile encoding: including stencil but not VRS information.](gpu_overview_htile_stencil_no_vrs.png)  
**Figure 6. HTile encoding: including stencil but not VRS information.**
<br/>

![HTile encoding: including stencil and 2-bits of VRS information.](gpu_overview_htile_stencil_vrs_2bit.png)  
**Figure 7. HTile encoding: including stencil and 2-bits of VRS information.**
<br/>

![HTile encoding: including stencil and 4-bits of VRS information.](gpu_overview_htile_stencil_vrs_4bit.png)  
**Figure 8. HTile encoding: including stencil and 4-bits of VRS information.**
<br/>

**Table 6. Meaning of each zMask value.**

| **Value** | **Meaning**                                                                          |
| :---------: | ------------------------------------------------------------------------------------ |
| 0         | Clear: tile is clear, but each sample is uninitialized                               |
| 1         | 1 Z plane                                                                            |
| 2         | 2 Z planes                                                                           |
| 3         | 3 Z planes                                                                           |
| 4         | 4 Z planes                                                                           |
| 5         | 5 Z planes                                                                           |
| 6         | 6 Z planes                                                                           |
| 7         | 7 Z planes                                                                           |
| 8         | 8 Z planes                                                                           |
| 9         | 10 Z planes                                                                          |
| 10        | 11 Z planes                                                                          |
| 11        | 13 Z planes                                                                          |
| 12        | 14 Z planes                                                                          |
| 13        | 15 Z planes / Expanded and Clear: tile is clear, and each sample has the clear value |
| 14        | 16 Z planes                                                                          |
| 15        | Expanded: each sample has depth value                                                |

<br/>

**Table 7. Meaning of each sMem value.**

| **Value** | **Meaning**                                                                 |
| :---------: | --------------------------------------------------------------------------- |
| 0         | Clear: tile is clear                                                        |
| 1         | Single Value: first 8-bits of data in the tile is the value for entire tile |
| 2         | Expanded and Clear: tile is clear, and each sample has the clear value      |
| 3         | Expanded: each sample has stencil value                                     |

<br/>

Early-Z (Pre-Z) and/or Late-Z (Post-Z) will be performed after Hi-Z in the case that sample granularity test is needed. Early-Z depth test occurs before pixel shading while Late-Z occurs after it. Generally speaking, Early-Z should be done whenever possible so that unnecessary pixel shading does not occur. In the circumstances listed below, Early-Z will be disabled:

* Pixel Shader is not used (Depth-only)
* Writing to SV_Depth
* Writing to SV_Coverage
* Writing to SV_StencilRef
* Writing to UAV
* Alpha test being used (clip/discard)
  * Depth write mask is all
  * Perfect Z counts are enabled
* Alpha to Coverage being used

There is a specific condition where the GPU attempts to utilize Re-Z when Early-Z is not possible. In Re-Z, the GPU will attempt to utilize Early-Z where possible and then apply Late-Z to any samples not culled in Early-Z. If depth write is enabled on Re-Z, depth will be written not in Early-Z but in Late-Z to preserve it logically correct. This can be beneficial depending on content for alpha-tested objects such as grass and alpha-tested billboards. However, this should be done only for relatively long shaders because this requires to perform depth tests twice. You can enable Re-Z with the ```__XBOX_PS_USE_RE_Z``` #define in a shader. Conditions where Re-Z is disabled are as follows:

* Same conditions as Early-Z except alpha test
* Depth-test mode is ```D3D12_COMPARISON_FUNC_NOT_EQUAL```
* Write mask for Stencil is not zero

In addition, you can force one of the modes to be used in a shader with the following #defines in the shader:

| **Define**                                                            | **Meaning**                                                      |
| --------------------------------------------------------------------- | ---------------------------------------------------------------- |
| \_\_XBOX\_FORCE\_PS\_ZORDER\_LATE\_Z                                  | Always do Late-Z                                                 |
| \_\_XBOX\_FORCE\_PS\_ZORDER\_EARLY\_Z\_THEN\_LATE\_Z (\*default mode) | Do Early-Z unless it would be incorrect, in which case do Late-Z |
| \_\_XBOX\_FORCE\_PS\_ZORDER\_RE\_Z                                    | Always do Re-Z                                                   |
| \_\_XBOX\_FORCE\_PS\_ZORDER\_EARLY\_Z\_THEN\_RE\_Z                    | Do Early-Z unless it would be incorrect, in which case do Re-Z   |

<br/>

Alternatively, you can define which mode should be used in the DirectX API via the ```D3D12XBOX_PIXEL_SHADER_OPTIONS_DESC``` struct.

CB is responsible for transferring and blending color data and managing color compression. Between them CMask and FMask are used for color compresssion. CMask has tile-level color compression data and FMask has per-pixel compression data for MSAA. For details, please refer to the [Cmask decoding](./cmask-decoding.md) page.

Additionally, Delta Color Compression (DCC) is supported just as it is on the Xbox One X GPU. DCC is a form of lossless texture compression which can reduce bandwidth to increase performance. Instead of storing individual pixel data, DCC stores delta data from neighboring pixels. DCC can be separately enabled and disabled for each render target.

DCC requires a metadata surface to store the keys that represent compression state. DCC keys are always 8-bit in size and correspond to 256-bytes of the render target's color surface, which is one full cache line in the CB Color Cache. A 256-byte block is divided into four sectors (64-bytes per sector), and compression is applied to each sector or to consecutive sectors. Each sector corresponds to 2 bits of a key and the number of trailing zeros indicates how many sectors are compressed in a row. For example, if the least significant bit is 1, that indicates that the compression unit is a single sector. And if the least significant bit is 0 and the second least significant bit is 1, then that indicates that two consecutive sectors (128-byte) are compressed together. Figure 9 shows all encoding patterns compressed sectors. Upper bits indicate the size of compressed sectors in units of 32-byte. For example, if the key is 0b01001000, that indicates that the whole 256-byte block is compressed to 96-bytes (8:3 compression ratio).

![Sector encoding patterns.](gpu_overview_dcc_encoding.png)  
**Figure 9. Sector encoding patterns.**
<br/>

**Table 8. DCC key codes assigned for compressed/uncompressed sectors.**  
![DCC key codes assigned for compressed/uncompressed sectors.](gpu_overview_dcc_keycodes.png)
<br/>

Note: Encodings that make the compressed block size greater than or equal to the uncompressed block size will be treated as uncompressed, but this is generally illegal, except for 64-byte block sizes.

DCC supports Fast Clear in the same way as CMask and cannot be used alongside CMask. Special codes are assigned to the key for clear state.

**Table 9. DCC key codes assigned for clear state.**  
![DCC key codes assigned for clear state.](gpu_overview_dcc_clear_states.png)
<br/>

The Xbox Series X&#124;S GPUs support enhanced DCC features:

* L2 contains DCC compressor/decompressor modules. DCC compression can be enabled on write to UAV
* DCC-compressed render targets or UAVs can be read in shaders without pre-decompression (a.k.a. texture compatibility)
  * Note: when texture compatibility is enabled, the maximum size of a compressed block is 128-bytes (i.e. 2 sectors) 
* If a 256-byte block is written entirely with clear value, the block is compressed as clear state
* DCC can also be enabled on a swap chain and will be scanned for display without decompression
* The overwrite combiner is an internal block which tracks quads to detect situations where the entire 256-byte block is overwritten and subsequently optimizes reading out the key. The overwrite combiner tracks more quads than the previous generation so that optimization works more effectively on MRT
* L2 has a dedicated cache for metadata surface, which stores not only DCC keys but also other surfaces such as CMask and HTile

### Memory and Cache

Caches in the Xbox Series X&#124;S are summarized in Table 10, and are significantly different from the Xbox One GPU. As you can see from Figure 1, there is one more level of cache hierarchy in the Xbox Series X&#124;S. L1 cache is a new addition to Xbox Series X&#124;S compared with Xbox One. On Xbox Series X&#124;S, the cache line size has changed to 128-bytes (L0, L1, L2) from 64-bytes on Xbox One. While caches on Xbox One are virtually tagged, these are now physically tagged on Xbox Series X&#124;S (K cache, L0, L1, L2).

**Table 10. Caches in Xbox Series X&#124;S.**  
![Caches in Xbox Series X&#124;S.](gpu_overview_cache_details.png)
<br/>

Each WGP in the Xbox Series X&#124;S GPUs contains L0 cache, K cache and I cache. The K cache and I cache sizes are relatively larger because wave32 requires more constant/instruction data than wave64.

L0 cache supports three cache policies for read access and two for write access. The cache policy is determined based on the encoding of 3-bits within a shader instruction (See Table 11). 

* Read policies:
  * **HIT_LRU**: The request can hit the line if the line is already present/valid. The age counter of the tag will be updated
  * **HIT_EVICT**: The request can hit the line if the line is already present/valid. The line will be invalidated after the instruction
  * **MISS_EVICT**: The request is forced to miss and the line will be invalidated if there is matching valid line. The *globallycoherent* qualifier in the HLSL will enforce this policy
* Write policies:
  * **MISS_LRU**: Store data is preserved in the cache line as valid state if the cache line is fully written, otherwise the cache line will be invalidated. L0 is write-through cache. Written data goes into the L2.
  * **MISS_EVICT**: The cache line is invalidated after the instruction

**Table 11. L0/L1 cache policy.**  
![L0/L1 cache policy.](gpu_overview_l0_l1_policy.png)

You can see those GLC/SLC/DLC bits are set in shader disassembly. For example:

```buffer_load_dword  v0, v0, s[4:7], s13 dlc glc```

L1 is a read-only cache. Any matching valid line will be invalidated for write requests (MISS_EVICT). For read requests, L1 cache supports the same policies as L0, which is determined by GLC/SLC/DLC bits. A line in the L1 cache is divided into two 64-byte sectors. Sectors share the line tag assignment, but each sector has independent valid bits. Therefore, the L1 cache supports partial hit for each sector. L1 will only request invalid sectors from the L2 cache.

The cache hierarchy of the Xbox Series X is illustrated in Figure 10. Xbox Series S has the same cache hierarchy except that there are only 2 SAs. In Xbox One, CB, DB and L2 communicate via main DRAM and ESRAM directly, and range flush is not supported. In contrast on the Xbox Series X&#124;S, all caches are backed by the L2 cache. L2 flush is never required for internal GPU sharing and range flush is supported in L2 and L1. While L2 flush was frequently necessary on the Xbox One, now it is rarely necessary on the Xbox Series X&#124;S.

On the Xbox One, read/write accesses from shaders are always cached in L2, but the Xbox Series X&#124;S support uncached policies. The access policy is defined in the page table, and requests to uncached memory will not go through the cache tag at all. Memory requests are sent through 20 memory channels on the Xbox Series X and 8 memory channels on the Xbox Series S. Memory channels are 256-byte interleave.

L2 cache is shared across the GPU. Cache for meta data such as DCC, CMask and HTile will be stored in the L2 cache. As previously mentioned, all DRAM accesses from internal blocks basically routes through the L2 cache.

![Cache hierarchy of the Xbox Series X.](gpu_overview_cache.png)  
**Figure 10.  Cache hierarchy of the Xbox Series X.**
<br/>

## Summary

In this document, an overview of the Xbox Series X&#124;S GPUs was described along with its block diagram, new feature sets, theoretical performance and the details of important components. The Xbox Series X&#124;S GPUs have a variety of new features for achieving enhanced performance and new visual effects. Dedicated pages are available in this document for key features such as Raytracing, VRS, Mesh Shader, Sampler Feedback for Streaming and Hardware decompression. For more details of each feature, please refer to the corresponding pages.

## See also

[Overview of graphics](graphics.md)

[Xbox Series X&#124;S graphics feature overviews](../features\graphics/graphics-newfeatures-toc.md)

[Xbox One vs. Xbox Series X&#124;S CPU and memory](../../../gdk-dev/console-dev/overviews/system/XboxOne-vs-ProjectScarlett.md)

[Raytracing and DXR](../features\graphics\newfeatures\raytracing/rt-overview.md)

[Variable Rate Shading overview](../features\graphics\newfeatures\vrs/vrs-overview.md)

[Mesh Shader pipeline overview](../features\graphics\newfeatures\ms/ms-overview.md)

[Sampler Feedback overview](../features\graphics\newfeatures\sfs/sf-overview.md)

[Xbox Texture Compressor (XBTC)](../newfeatures/xbtc/xbox-texture-compressor.md)

[Cmask decoding](./cmask-decoding.md)


