---
author: jobrow
title: "PIX GPU Trace Capture Overview"
description: "PIX GPU Trace Capture overview."
kindex:
- PIX, GPU Trace Overview
- PIX GPU Trace Overview
- GPU Trace Overview (PIX)
ms.author: jobrow
ms.topic: article
edited: '08/15/2022'
permissioned-type: private
ms.date: 08/15/2022
---

# PIX GPU Trace Overview

GPU Trace Captures are lightweight captures of GPU profiling data that are available beginning with Xbox Series X&#124;S. Since the profiling data is captured while the title is running, it is able to provide title performance information across multiple frames, factoring in various other interactions between system components like CPU, GPU, memory etc. GPU Trace Captures store all the captured data in the capture file, which means that once they are taken they no longer need a devkit to replay the capture and analyze the data, as opposed to GPU Captures which require a connection to a devkit for many analysis features.

The primary data sources for GPU Trace Captures are [SQTT](#PixGpuTraceSqtt) (Shader seQuencer Thread Trace) and [SPM](#PixGpuTraceSpm) (Streaming Performance Monitors, a.k.a. Streaming PerfMon), which are described in detail below. A [Glossary](#PixGpuTraceGlossary) is available to reference any terms or acronyms you are not familiar with.

> [!NOTE]
> All terms and hardware details in this document reference the Xbox Series X&#124;S GPU unless otherwise noted.

<a id="PixGpuTraceSqtt"></a>
## SQTT

SQTT is a low-level profiling trace that can record general activity across a Shader Engine (SE) and detailed activity on one SIMD. This includes actions such as shader wave begin/end, register writes, and instruction issue/execution.

### **What is occupancy?**

Occupancy refers to the utilization of hardware resources. Occupancy is often discussed in terms of a percent of max (i.e. 82%) or relative to a single SIMD on the GPU (i.e. occupancy of 7 waves means an average of 7/20 waves per SIMD for Xbox Series X&#124;S or 7/10 waves per SIMD for Xbox One). You can view occupancy in the [GPU Occupancy](pix-gpu-trace-ui.md#PixGpuTraceUiGpuOccupancy) timeline.


<a id="PixGpuTraceSqttContextRolls"></a>

### **Context Rolls**

The Xbox Series X|S GPU has 8 graphics contexts that are used to store graphics context state. One of these contexts is reserved for the system, leaving 7 available to the title. When a draw is unable to re-use an existing context state it must allocate a new context and triggers a context roll. A context roll by itself can be benign, but stalls due to context rolls, meaning that a new context could not be allocated and the draw must wait for a context to be freed, come with a performance cost.

The most common context state difference that causes context rolls is the configuration of interpolants, which suggests that PSOs generated from materials are either too different or geometry isn't batched enough. If multi-threaded submission is used, sorting draw calls by PSO state before splitting them onto multiple threads for submission should help.

The [GPU Contexts](pix-gpu-trace-ui.md#PixGpuTraceUiGpuContexts) timeline can help you identify areas of high context usage that can potentially lead to stalls.


<a id="PixGpuTraceSpm"></a>
## SPM

### **Counter Sets**

There are thousands of counters available across the many GPU blocks, which can make it difficult to know which counters are relevant to what you want to investigate. 

You can use PIX's pre-defined counter sets to select counters for some common scenarios, as well as define your own counter sets to save and re-use. If you create counter sets that you find useful and want to make them available to others, feel free to reach out to the PIX team via the feedback button in PIX and the team will consider adding to the pre-defined counter sets.

Each GPU block has a maximum number of counters that can be collected at once, which is indicated next to the GPU block name in the GPU Trace capture options. This maximum means that a single counter set, or single capture, may not be able to contain all the counters you'd like to collect. In this case we recommend taking multiple captures with different counter sets.


**I want to investigate X. Which counters should I use?**

The following are some helpful counters for various scenarios:

* Caching
   * [General](#PixGpuTraceSpmCachingGeneral)
   * [Color](#PixGpuTraceSpmCachingColor)
   * [Depth](#PixGpuTraceSpmCachingDepth)
   * [Shaders](#PixGpuTraceSpmCachingShaders)
* Geometry
   * [Clipping](#PixGpuTraceSpmGeometryClipping)
   * [Culling](#PixGpuTraceSpmGeometryCulling)
   * [Primitives & Vertexes](#PixGpuTraceSpmGeometryPrimitivesVertexes)
   * [Stalls](#PixGpuTraceSpmGeometryStalls)
* Latency
   * [Caches](#PixGpuTraceSpmLatencyCaches)
   * [Color](#PixGpuTraceSpmLatencyColor)
   * [Depth](#PixGpuTraceSpmLatencyDepth)
   * [Geometry](#PixGpuTraceSpmLatencyGeometry)
* Memory
   * [Bandwidth](#PixGpuTraceSpmMemoryBandwidth)
   * [Color](#PixGpuTraceSpmMemoryColor)
   * [Depth](#PixGpuTraceSpmMemoryDepth)
* Pixels
   * [Color](#PixGpuTraceSpmPixelsColor)
   * [Depth](#PixGpuTraceSpmPixelsDepth)
   * [Early-Z](#PixGpuTraceSpmPixelsEarlyZ)
   * [Hi-Z](#PixGpuTraceSpmPixelsHiZ)
   * [Late-Z](#PixGpuTraceSpmPixelsLateZ)
   * [VRS](#PixGpuTraceSpmPixelsVrs)
* Shaders
   * [General](#PixGpuTraceSpmShadersGeneral)
   * [Stalls](#PixGpuTraceSpmShadersStalls)
   * [Waits](#PixGpuTraceSpmShadersWaits)
* Textures
   * [General](#PixGpuTraceSpmTexturesGeneral)

<a id="PixGpuTraceSpmCachingGeneral"></a>
**Caching: General**

| Measurement | Counter set | Description |
| --- | --- | --- |
| L0 Cache Miss | TCP_PERF_SEL_REQ_MISS | The number of requests that missed the L0 cache (a.k.a. TCP). Divide by TCP_PERF_SEL_REQ to get the percent of misses. |
| L1 Cache Miss | GL1C_PERF_SEL_REQ_MISS | The number of requests that missed the L1 cache (a.k.a. GL1C). Divide by GL1C_PERF_SEL_REQ to get the percent of misses. |
| L2 Cache Miss | GL2C_PERF_SEL_MISS | The number of requests that missed the L2 cache (a.k.a. GL2C or TCC). Divide by GL2C_PERF_SEL_REQ to get the percent of misses. |
| MDC Hit | GL2C_PERF_SEL_MDC_SECTOR_HIT | The number of requests that hit the MDC. |
| MDC Miss | GL2C_PERF_SEL_MDC_SECTOR_MISS | The number of requests that missed the MDC. |

&nbsp;
<a id="PixGpuTraceSpmCachingColor"></a>
**Caching: Color**

| Measurement | Counter set | Description |
| --- | --- | --- |
| Color Cache Hit | CB_PERF_SEL_CC_CACHE_HIT | The number of requests that hit the CB color cache. |
| Color Cache Miss | CB_PERF_SEL_CC_CACHE_SECTOR_MISS | The number of requests that missed the CB color cache. |
| CMask Cache Hit | CB_PERF_SEL_CM_CACHE_HIT | The number of requests that hit the CB CMask cache. |
| CMask Cache Miss | CB_PERF_SEL_CM_CACHE_SECTOR_MISS | The number of requests that missed the CB CMask cache. |
| FMask Cache Hit | CB_PERF_SEL_FC_CACHE_HIT | The number of requests that hit the CB FMask cache. |
| FMask Cache Miss | CB_PERF_SEL_FC_CACHE_SECTOR_MISS | The number of requests that missed the CB DCC cache. |
| DCC Cache Hit | CB_PERF_SEL_FC_DCC_CACHE_HIT | The number of requests that hit the CB FMask cache. |
| DCC Cache Miss | CB_PERF_SEL_FC_DCC_CACHE_SECTOR_MISS | The number of requests that missed the CB DCC cache. |

&nbsp;
<a id="PixGpuTraceSpmCachingDepth"></a>
**Caching: Depth**

| Measurement | Counter set | Description |
| --- | --- | --- |
| Depth/Stencil Cache Hit | DB_PERF_SEL_Depth_Tile_Cache_hits | The number of requests that hit the DB depth/stencil cache. |
| Depth/Stencil Cache Miss | DB_PERF_SEL_Depth_Tile_Cache_misses | The number of requests that missed the DB depth/stencil cache. |
| Depth Plane Cache Hit | DB_PERF_SEL_Plane_Cache_hits | The number of depth plane requests that hit the DB depth plane cache. |
| Depth Plane Cache Miss | DB_PERF_SEL_Plane_Cache_misses | The number of depth plane requests that missed the DB depth plane cache. |
| HTile Cache Hit | DB_PERF_SEL_Tile_Cache_hits | The number of HTile requests that hit the DB HTile cache. |
| HTile Cache Miss | DB_PERF_SEL_Tile_Cache_misses | The number of HTile requests that missed the DB HTile cache. |
| PMask Cache Hit | DB_PERF_SEL_Z_Cache_pmask_hits | The number of depth index (PMask) requests that hit the DB depth/stencil cache. |
| PMask Cache Miss | DB_PERF_SEL_Z_Cache_pmask_misses | The number of depth index (PMask) requests that missed the DB depth/stencil cache. |
| Stencil Cache Hit | DB_PERF_SEL_Stencil_Cache_hits | The number of stencil requests that hit the DB depth/stencil cache. |
| Stencil Cache Miss | DB_PERF_SEL_Stencil_Cache_misses | The number of stencil requests that missed the DB depth/stencil cache. |
| Separate-Z Cache Hit | DB_PERF_SEL_Z_Cache_separate_Z_hits | The number of Separate-Z requests that hit the DB depth/stencil cache. |
| Separate-Z Cache Miss | DB_PERF_SEL_Z_Cache_separate_Z_misses | The number of Separate-Z requests that missed the DB depth/stencil cache. |

&nbsp;
<a id="PixGpuTraceSpmCachingShaders"></a>
**Caching: Shaders**

| Measurement | Counter set | Description |
| --- | --- | --- |
| Instruction Cache Requests | SQC_PERF_SEL_ICACHE_REQ | The number of requests to the SQC instruction cache (I$). |
| Instruction Cache Hit | SQC_PERF_SEL_ICACHE_HITS | The number of requests that hit the SQC instruction cache (I$). |
| Instruction Cache Miss | SQC_PERF_SEL_ICACHE_MISSES | The number of requests that miss the SQC instruction cache (I$). |
| Data Cache Requests | SQC_PERF_SEL_DCACHE_REQ | The number of requests to the SQC data cache (D$). |
| Data Cache Hit | SQC_PERF_SEL_DCACHE_HITS | The number of requests that hit the SQC data cache (D$). |
| Data Cache Miss | SQC_PERF_SEL_DCACHE_MISSES | The number of requests that miss the SQC data cache (D$). |

&nbsp;
<a id="PixGpuTraceSpmGeometryClipping"></a>
**Geometry: Clipping**

| Measurement | Counter set | Description |
| --- | --- | --- |
| Clipped Primitives (total) | PERF_PAPC_CLPR_VVUCP_CLIP_PRIM | The number of primitives that required one or more clipping operations due to intersecting the view volume (frustum) or UPCs. |
| Clipped Primitives (frustum) | PERF_PAPC_CLPR_VV_CLIP_PRIM | The number of primitives that required one or more clipping operations due to intersecting the view volume (frustum). |
| Clipped Primitives (UCP) | PERF_PAPC_CLPR_UCP_CLIP_PRIM | The number of primitives that required one or more clipping operations due to intersecting UPCs. |
| Clipper-Generated Primitives | PERF_PAPC_SU_INPUT_CLIP_PRIM | The number of primitives that were produced by the clipper and passed on to the SU. |

&nbsp;
<a id="PixGpuTraceSpmGeometryCulling"></a>
**Geometry: Culling**

| Measurement | Counter set | Description |
| --- | --- | --- |
| Culled Primitives (UCP) | PERF_PAPC_CLPR_UCP_CULL_PRIM | The number of primitives culled by UPCs. |
| Input Primitives (at PA) | PERF_PAPC_PA_INPUT_PRIM | The number of primitives input to the PA. |
| Visible Primitives (at PA) | PERF_PAPC_CLSM_TOTALLY_VISIBLE_PRIM | The number of totally visible primitives (no clipping). |
| Culled Primitives (at PA) | PERF_PAPC_CLSM_CULL_TO_NULL_PRIM | The number of primitives culled during the PA clipping process. |
| Culled Primitives (at VTE) | PERF_PAPC_CLIPGA_VTE_KILL_PRIM | The number of primitives culled by the VTE NAN/INF logic (SV_Position contained INF/NAN values). |
| Input Primitives (at SU) | PERF_PAPC_SU_INPUT_PRIM | The number of primitives input to the SU. |
| Clipped Input Primitives (at SU) | PERF_PAPC_SU_INPUT_CLIP_PRIM | The number of clipped primitives input to the SU. |
| Back-face Culling (at SU) | PERF_PAPC_SU_BACK_FACE_CULL_PRIM | The number of back-face primitives culled due to facedness. |
| Front-face Culling (at SU) | PERF_PAPC_SU_FRONT_FACE_CULL_PRIM | The number of front-face primitives culled due to facedness. |
| Small Primitive Filter (at SU) | PERF_SU_SMALL_PRIM_FILTER_CULL_CNT | The number of primitives that have been culled by the Small Primitive Filter. Can be used to measure the reduction of unnecessary traffic to the SC. |
| Zero Area Filter (at SU) | PERF_PAPC_SU_ZERO_AREA_CULL_PRIM | The number of primitives that have been culled due to zero area. |
| Output Primitives (at SU) | PERF_PAPC_SU_OUTPUT_PRIM | The number of primitives output from the SU. |

&nbsp;
<a id="PixGpuTraceSpmGeometryPrimitivesVertexes"></a>
**Geometry: Primitives & Vertexes**

| Measurement | Counter set | Description |
| --- | --- | --- |
| GS Input Primitives | GE_PERFCOUNT_SEL_SPI_GSPRIM_VALID | The number of primitives passed to the Geometry Shader. |
| VS Vertexes | GE_PERFCOUNT_SEL_SPI_VSVERT_SEND | The number of Vertex Shader vertexes processed. When GS is enabled, these represent vertexes output by the Geometry Shader. When tessellation is enabled, these represent input patch control points to the Hull Shader. |
| HS Output Patch Control Points | GE_PERFCOUNT_SEL_SPI_HSVERT_VALID | The number of output patch control points processed by the Hull Shader. |
| Vertex Re-use | GE_PERFCOUNT_SEL_REUSED_VS_INDICES | The number of indexes which hit the vertex re-use buffer (post-transform cache). Excludes GS and tessellation. |

&nbsp;
<a id="PixGpuTraceSpmGeometryStalls"></a>
**Geometry: Stalls**

| Measurement | Counter set | Description |
| --- | --- | --- |
| Parameter Cache Stall | GE_PERFCOUNT_SEL_PC_SPACE_ZERO | The time when the GE cannot launch a new wave because the Parameter Cache has no space. |
| Position Buffer Stall | SPI_PERF_VS_POS[0,1]_STALL | The time when the GE cannot launch a new wave because the Parameter Cache has no space. Indicates a bottleneck after the VS, possibly CULL/CLIP. Use 0/1 to select between SA 0 or 1 on each SE. |
| SC In-Order Stall | SC_STARVED_BY_PA_WITH_UNSELECTED_PA_NOT_EMPTY | The time when the SC is stalled on the in-order PA, but another, out-of-order PA queue is *ready*. Indicates that out-of-order rasterization would happen if it is allowed, and might result in a performance benefit. |
| SC Extreme In-Order Stall | SC_STARVED_BY_PA_WITH_UNSELECTED_PA_FULL | The time when the SC is stalled on the in-order PA, but another, out-of-order PA queue is *full*. Indicates that out-of-order rasterization would happen if it is allowed, and the imbalance between PAs is extreme. |

&nbsp;
<a id="PixGpuTraceSpmLatencyCaches"></a>
**Latency: Caches**

| Measurement | Counter set | Description |
| --- | --- | --- |
| TCP End-to-End | TCP_PERF_SEL_TCP_LATENCY | Divide by TCP_PERF_SEL_TA_REQ_STATE_READ to get the average latency between an instruction entering the TCP and leaving it. |
| TCP End-to-End | TCP_PERF_SEL_TCP_LATENCY | Divide by TCP_PERF_SEL_TA_REQ_STATE_READ to get the average latency between an instruction entering the TCP and leaving it. |
| L1 Read | TCP_PERF_SEL_GL1_READ_LATENCY | Divide by TCP_PERF_SEL_GL1_REQ_READ to get the average latency between a write request from the L1 cache to the L2 cache being issued and satisfied. The data may or may not already be present in the L2 cache. |
| L1 Write | TCP_PERF_SEL_GL1_WRITE_LATENCY | Divide by TCP_PERF_SEL_GL1_REQ_WRITE to get the average latency between a write request from the L1 cache to the L2 cache being issued and satisfied. The data may or may not remain in the L2 cache afterwards. |
| L2 Arbitration | GL2C_PERF_SEL_GL2A_LEVEL | The number of requests in flight to the GL2A for output arbitration. Divide by GL2C_PERF_SEL_REQ to get the average latency of GL2A arbitration. |
| L2 Read | GL2C_PERF_SEL_MC_RDREQ_LEVEL | The number of GL2C/EA read requests in flight. Divide by GL2C_PERF_SEL_MC_RDREQ to get the average latency between a read request from the L2 cache being issued and satisfied. |
| L2 Write | GL2C_PERF_SEL_MC_WRREQ_LEVEL | The number of GL2C/EA write requests in flight. Divide by GL2C_PERF_SEL_MC_WRREQ to get the average latency between a read request from the L2 cache being issued and satisfied. |
| MDC Read | GL2C_PERF_SEL_MDC_LEVEL | The number of MDC requests in flight. Divide by GL2C_PERF_SEL_MDC_REQ to get the average latency between a read request from the MDC being issued and satisfied. These are DCC Key / HTile reads by the TCC into the MDC. |

&nbsp;
<a id="PixGpuTraceSpmLatencyColor"></a>
**Latency: Color**

| Measurement | Counter set | Description |
| --- | --- | --- |
| Color Read | CB_PERF_SEL_CM_MC_READ_REQUESTS_IN_FLIGHT | The number of 32-byte color read requests in flight. Divide by CB_PERF_SEL_CM_MC_READ_REQUEST to get the average latency between a color read request being issued and satisfied. |
| Color Write | CB_PERF_SEL_CM_MC_WRITE_REQUESTS_IN_FLIGHT | The number of 32-byte color write requests in flight. Divide by CB_PERF_SEL_CM_MC_WRITE_REQUEST to get the average latency between a color write request being issued and satisfied. |
| CMask Read | CB_PERF_SEL_CM_MC_READ_REQUESTS_IN_FLIGHT | The number of 32-byte CMask read requests in flight. Divide by CB_PERF_SEL_CM_MC_READ_REQUEST to get the average latency between a CMask read request being issued and satisfied. |
| CMask Write | CB_PERF_SEL_CM_MC_WRITE_REQUESTS_IN_FLIGHT | The number of 32-byte CMask write requests in flight. Divide by CB_PERF_SEL_CM_MC_WRITE_REQUEST to get the average latency between a CMask write request being issued and satisfied. |
| FMask Read | CB_PERF_SEL_FM_MC_READ_REQUESTS_IN_FLIGHT | The number of 32-byte FMask read requests in flight. Divide by CB_PERF_SEL_FM_MC_READ_REQUEST to get the average latency between a FMask read request being issued and satisfied. |
| FMask Write | CB_PERF_SEL_FM_MC_WRITE_REQUESTS_IN_FLIGHT | The number of 32-byte FMask write requests in flight. Divide by CB_PERF_SEL_FM_MC_WRITE_REQUEST to get the average latency between a FMask write request being issued and satisfied. |
| DCC Key Read | CB_PERF_SEL_FC_MC_DCC_READ_REQUESTS_IN_FLIGHT | The number of 32-byte DCC Key surface read requests in flight. Divide by CB_PERF_SEL_FM_MC_READ_REQUEST to get the average latency between a DCC Key surface read request being issued and satisfied. |
| DCC Key Write | CB_PERF_SEL_FC_MC_DCC_WRITE_REQUESTS_IN_FLIGHT | The number of 32-byte DCC Key surface write requests in flight. Divide by CB_PERF_SEL_FM_MC_WRITE_REQUEST to get the average latency between a DCC Key surface write request being issued and satisfied. |

&nbsp;
<a id="PixGpuTraceSpmLatencyDepth"></a>
**Latency: Depth**

| Measurement | Counter set | Description |
| --- | --- | --- |
| Depth Read | DB_PERF_SEL_mi_quad_rd_outstanding_sum |  Multiply by 16 and divide by DB_PERF_SEL_quad_rd_32byte_reqs to get the average latency between a depth buffer read request being issued and satisfied. SUM counter increments by 16 to avoid overflow. |
| Depth Write | DB_PERF_SEL_mi_quad_wr_outstanding_sum |  Multiply by 16 and divide by DB_PERF_SEL_quad_wr_sends to get the average latency between a depth buffer write request being issued and satisfied. SUM counter increments by 16 to avoid overflow. |
| HTile Read | DB_PERF_SEL_mi_tile_rd_outstanding_sum | Multiply by 2 and divide by DB_PERF_SEL_tile_rd_sends to get the average latency between an HTile (Hi-Z) read request being issued and satisfied. SUM counter increments by 16 to avoid overflow while RD_SENDS counter issues 8 32-byte requests at a time. |
| HTile Write | DB_PERF_SEL_mi_tile_wr_outstanding_sum | Multiply by 2 and divide by DB_PERF_SEL_tile_wr_sends to get the average latency between an HTile (Hi-Z) write request being issued and satisfied. SUM counter increments by 16 to avoid overflow while WR_SENDS counter issues 8 32-byte requests at a time. |

&nbsp;
<a id="PixGpuTraceSpmLatencyGeometry"></a>
**Latency: Geometry**

| Measurement | Counter set | Description |
| --- | --- | --- |
| Export Shader | GE_PERFCOUNT_SEL_ES_DONE_LATENCY | Divide by GE_PERFCOUNT_SEL_ES_FLUSH to get the average latency between a vertex being submitted to the Export Shader and returning from shading. |
| Geometry Shader | GE_PERFCOUNT_SEL_GS_DONE_LATENCY | Divide by GE_PERFCOUNT_SEL_GS_DONE to get the average latency between a primitive being submitted to the Geometry Shader and returning from shading. |
| Hull Shader | GE_PERFCOUNT_SEL_HS_DONE_LATENCY | Divide by GE_PERFCOUNT_SEL_HS_DONE to get the average latency between a patch being submitted to the Hull Shader and returning from shading. |
| Local Shader | GE_PERFCOUNT_SEL_LS_DONE_LATENCY | Divide by GE_PERFCOUNT_SEL_LS_DONE to get the average latency between a vertex being submitted to the Local Shader and returning from shading. |

&nbsp;
<a id="PixGpuTraceSpmMemoryBandwidth"></a>
**Memory: Bandwidth**

| Measurement | Counter set | Description |
| --- | --- | --- |
| DRAM Read | GL2C_PERF_SEL_EA_RDREQ_DRAM_32B | The number of 32-byte read requests to the GL2C / EA due to DRAM traffic. This is measured with all extra fetches and any cache or memory effects taken into account. Multiply by 32 to get the number of bytes read. |
| DRAM Write | GL2C_PERF_SEL_EA_WRREQ_DRAM_32B | The number of 32-byte write requests to the GL2C / EA due to DRAM traffic. This is measured with all extra fetches and any cache or memory effects taken into account. Multiply by 32 to get the number of bytes written. |
| DRAM Stall | GL2C_PERF_SEL_MC_WRREQ_STALL | The time when a memory write request is stalled. |
| MDC Read | GL2C_PERF_SEL_EA_RD_MDC_32B | The number of 32-byte write requests to the GL2C / EA due to MDC traffic. These are DCC Key / HTile reads by the TCC into the MDC. |

&nbsp;
<a id="PixGpuTraceSpmMemoryColor"></a>
**Memory: Color**

> [!NOTE]
> On the Xbox One GPU, the CB caches talked directly to DRAM, while on the Xbox Series X&#124;S GPU, the CB caches feed into the L1 cache as part of the overall cache hierarchy. There is a CB cache for Color, CMask, FMask, and DCC Key.

| Measurement | Counter set | Description |
| --- | --- | --- |
| Color Read | CB_PERF_SEL_CC_MC_READ_REQUEST | The number of 32-byte color read requests. Multiply by 32 to get the number of bytes read. |
| Color Write | CB_PERF_SEL_CC_MC_WRITE_REQUEST | The number of 32-byte color write requests. Multiply by 32 to get the number of bytes written. |
| CMask Read | CB_PERF_SEL_CM_MC_READ_REQUEST | The number of 32-byte CMask read requests. Multiply by 32 to get the number of bytes read. |
| CMask Write | CB_PERF_SEL_CM_MC_WRITE_REQUEST | The number of 32-byte CMask write requests. Multiply by 32 to get the number of bytes written. |
| FMask Read | CB_PERF_SEL_FM_MC_READ_REQUEST | The number of 32-byte FMask read requests. Multiply by 32 to get the number of bytes read. |
| FMask Write | CB_PERF_SEL_FM_MC_WRITE_REQUEST | The number of 32-byte FMask write requests. Multiply by 32 to get the number of bytes written. |
| DCC Key Read | CB_PERF_SEL_FC_MC_DCC_READ_REQUEST | The number of 32-byte FMask DCC Key surface read requests. Multiply by 32 to get the number of bytes read. |
| DCC Key Write | CB_PERF_SEL_FC_MC_DCC_WRITE_REQUEST | The number of 32-byte FMask DCC Key surface write requests. Multiply by 32 to get the number of bytes written. |

&nbsp;
<a id="PixGpuTraceSpmMemoryDepth"></a>
**Memory: Depth**

| Measurement | Counter set | Description |
| --- | --- | --- |
| Depth Read | DB_PERF_SEL_quad_rd_32byte_reqs | The number of 32-byte read requests to the depth/stencil buffer. Multiply by 32 to get the number of bytes read. |
| Depth Write | DB_PERF_SEL_quad_wr_acks | The number of 32-byte write requests to the depth/stencil buffer. Multiply by 32 to get the number of bytes written. |
| HTile Read | DB_PERF_SEL_tile_rd_sends | The number of 256-byte read requests to the HTile. Multiply by 256 to get the number of bytes read. |
| HTile Write | DB_PERF_SEL_tile_wr_sends | The number of 256-byte write requests to the HTile. Multiply by 256 to get the number of bytes written. |

&nbsp;
<a id="PixGpuTraceSpmPixelsColor"></a>
**Pixels: Color**

| Measurement | Counter set | Description |
| --- | --- | --- |
| Drawn Pixels | CB_PERF_SEL_DRAWN_QUAD_FRAGMENT | The number of drawn pixels. |
| Drawn Quad Fragments | CB_PERF_SEL_DRAWN_PIXEL | The number of drawn quad fragments. |
| Color Slow Pixels | CB_PERF_SEL_EXPORT_32_ABGR_QUAD_FRAGMENT | The number of pixels written to the color buffer using a half-rate or quarter-rate format. It takes two clocks to send the src color data for these. |
| Exported Pixels | SX_PERF_SEL_DB[0-3]_PIXELS | The number of pixels exported from the shader to color buffers. Does not include killed or alpha tested pixels. If there are multiple render targets, each render target receives one export, so this will be 2 for 1 pixel written to two RTs. |

&nbsp;
<a id="PixGpuTraceSpmPixelsDepth"></a>
**Pixels: Depth**

| Measurement | Counter set | Description |
| --- | --- | --- |
| Depth/Stencil Busy | DB_PERF_SEL_Op_Pipe_Busy | The time when depth and stencil is busy. All pixels must pass through the DB to write color, so this counter can have high values even when depth and stencil are disabled. |
| Depth Stalled | DB_PERF_SEL_DB_CB_lquad_stalls | The time when the depth buffer is waiting for the color buffer to be ready to accept data. High figures here indicate a bottleneck in color buffer operations. All pixels must pass through the DB to write color, so this counter can have high values even when depth and stencil are disabled. |

&nbsp;
<a id="PixGpuTraceSpmPixelsEarlyZ"></a>
**Pixels: Early-Z**

| Measurement | Counter set | Description |
| --- | --- | --- |
| Early-Z Pass | DB_PERF_SEL_PreZ_Samples_passing_Z | The number of samples tested for Z before shading and passed. |
| Early-Z Depth Fail | DB_PERF_SEL_PreZ_Samples_failing_Z | The number of samples tested for Z before shading and failed Z test. |
| Early-Z Depth Bounds Fail | DB_PERF_SEL_PreZ_Samples_failing_DB | The number of samples tested for Z before shading and failed depth bounds test. |
| Early-Z Stencil Fail | DB_PERF_SEL_PreZ_Samples_failing_S | The number of samples tested for Z before shading and failed stencil test. |

&nbsp;
<a id="PixGpuTraceSpmPixelsHiZ"></a>
**Pixels: Hi-Z**

| Measurement | Counter set | Description |
| --- | --- | --- |
| Tile Count | DB_PERF_SEL_SC_DB_tile_tiles | The number of tiles sent from the SC to the DB. |
| Hi-Z Total Accepts | DB_PERF_SEL_DB_SC_tile_tile_rate | The number of tiles accepted by Hi-Z and do not require per-pixel depth or stencil testing. |
| Hi-Z Total Rejects | DB_PERF_SEL_DB_SC_tile_hier_kill | The number of tiles rejected by Hi-Z and removed from the pipeline. |
| Hi-Z Depth Accepts | DB_PERF_SEL_DB_SC_z_tile_rate | The number of tiles which would operate at tile rate for depth, meaning the entire tile survived the depth test and do not require per-pixel testing. |
| Hi-Z Depth Rejects | DB_PERF_SEL_hiz_tile_culled | The number of tiles rejected by Hi-Z because the entire tile is guaranteed to fail the depth test. Excludes tiles which also fail stencil or depth bounds. |
| Hi-Z Depth Bounds Rejects | DB_PERF_SEL_depth_bounds_tile_culled | The number of tiles rejected by Hi-Z because the entire tile is guaranteed to fail the depth bounds test. |
| Hi-Z Stencil Accepts | DB_PERF_SEL_DB_SC_s_tile_rate | The number of tiles which would operate at tile rate for stencil, meaning the entire tile survived the stencil test and do not require per-pixel testing. Only applies when the stencil op is overwrite or a NOP. |
| Hi-Z Stencil Rejects | DB_PERF_SEL_his_tile_culled | The number of tiles rejected by Hi-Z because the entire tile is guaranteed to fail the stencil test. Excludes tiles which also fail depth bounds. |

&nbsp;
<a id="PixGpuTraceSpmPixelsLateZ"></a>
**Pixels: Late-Z**

| Measurement | Counter set | Description |
| --- | --- | --- |
| Late-Z Pass | DB_PERF_SEL_PostZ_Samples_passing_Z | The number of samples tested for Z after shading and passed. |
| Late-Z Depth Fail | DB_PERF_SEL_PostZ_Samples_failing_Z | The number of samples tested for Z after shading and failed Z test. |
| Late-Z Depth Bounds Fail | DB_PERF_SEL_PostZ_Samples_failing_DB | The number of samples tested for Z after shading and failed depth bounds test. |
| Late-Z Stencil Fail | DB_PERF_SEL_PostZ_Samples_failing_S | The number of samples tested for Z after shading and failed stencil test. |

&nbsp;
<a id="PixGpuTraceSpmPixelsVrs"></a>
**Pixels: VRS**

| Measurement | Counter set | Description |
| --- | --- | --- |
| Coarse Quads | DB_PERF_SEL_DB_CB_lquad_quads | The number of coarse quads sent from the DB to the CB. |
| Coarse Quads | DB_PERF_SEL_DB_CB_lquad_quads_vrs_rate_1x1 | The number of coarse quads with 1x1 VRS rate or finer. |
| Coarse Quads | DB_PERF_SEL_DB_CB_lquad_quads_vrs_rate_1x2 | The number of coarse quads with 1x2 VRS rate. |
| Coarse Quads | DB_PERF_SEL_DB_CB_lquad_quads_vrs_rate_2x1 | The number of coarse quads with 2x2 VRS rate. |

&nbsp;
<a id="PixGpuTraceSpmShadersGeneral"></a>
**Shaders: General**

| Measurement | Counter set | Description |
| --- | --- | --- |
| Wave Count | SQ_PERF_SEL_WAVES | The number of waves sent to Sequencers (SQs). |
| Thread Count | SQ_PERF_SEL_ITEMS | The number of threads across all waves. |
| Pixel Quads | SQ_PERF_SEL_QUADS | The number of completely or partially covered pixel quads. |
| Exports | SQ_PERF_SEL_INSTS_EXP | The number of export instructions. Exports from pixel shaders include SV_Target and SV_Depth. Exports from vertex shaders include SV_Position and interpolants. |
| GDS Instructions | SQ_PERF_SEL_INSTS_GDS | The number of Global Data Store (GDS) instructions issued. |
| LDS Instructions | SQ_PERF_SEL_INSTS_LDS | The number of Local Data Store (LDS) instructions issued. |

&nbsp;
<a id="PixGpuTraceSpmShadersStalls"></a>
**Shaders: Stalls**

| Measurement | Counter set | Description |
| --- | --- | --- |
| SX Position Stall | SX_PERF_SEL_SH_POS_STALL | The time when the SX is stalled by the Primitive Assembler (PS). |
| SX Output Stall | SX_PERF_SEL_SH_COLOR_STALL | The time when the SX is stalled by at least one DB. If not zero, indicates a bottleneck in late Z testing or in the color buffer. |
| VS Export Position Stall | SPI_PERF_VS_POS[0,1]_STALL | The time when the Geometry Engine (GE) cannot launch a new wave because the Parameter Cache has no space. Indicates a bottleneck after the VS, possibly CULL/CLIP. Use 0/1 to select between Shader Array (SA) 0 or 1 on each Shader Engine (SE). |
| LDS Bank Conflict | SQC_PERF_SEL_LDS_BANK_CONFLICT | The time when Local Data Store (LDS) is stalled by bank conflicts. |

&nbsp;
<a id="PixGpuTraceSpmShadersWaits"></a>
**Shaders: Waits**

| Measurement | Counter set | Description |
| --- | --- | --- |
| Wait on Export Alloc | SQ_PERF_SEL_WAIT_EXP_ALLOC | The time when the shader is waiting on space to be allocated in the export queues. |
| Wait on Export Issue | SQ_PERF_SEL_WAIT_INST_EXP_GDS | The time when the shader is waiting to issue export or Global Data Store (GDS) instructions. |
| Wait on Export Completion | SQ_PERF_SEL_WAIT_CNT_EXP | The time when the shader is waiting on completion of export instructions. |
| Wait on LDS Issue | SQ_PERF_SEL_WAIT_INST_LDS | The time when the shader is waiting to issue Local Data Store (LDS) instructions. |
| Wait on SMEM Issue | SQ_PERF_SEL_WAIT_INST_SCA | The time when the shader is waiting to issue Scalar Memory (SMEM) instrutions. |
| Wait on SMEM Execution | SQ_PERF_SEL_WAIT_CNT_LGKM | The time when the shader is waiting for return of Scalar Memory (SMEM) instrutions. |
| Wait on VMEM Issue | SQ_PERF_SEL_WAIT_INST_VMEM | The time when the shader is waiting to issue Vector Memory (VMEM) instrutions. |
| Wait on VMEM Execution | SQ_PERF_SEL_WAIT_CNT_VMVS | The time when the shader is waiting for return of Vector Memory (VMEM) instrutions. |

&nbsp;
<a id="PixGpuTraceSpmTexturesGeneral"></a>
**Textures: General**

| Measurement | Counter set | Description |
| --- | --- | --- |
| TA Busy | TA_PERF_SEL_ta_busy | The time when the Texture Addresser (TA) is busy. |
| TA Stall | TCP_PERF_SEL_TCP_TA_REQ_STALL | The time when the Texture Addresser (TA) is stalled. Try to reduce the number or size of fetches and writes if possible. |
| Read Requests | GL2C_PERF_SEL_READ | The number of read requests, including compressed reads and metadata reads. |
| TCC compressed reads | GL2C_PERF_SEL_COMPRESSED_READ_REQ | The number of Texture Cache Channel (TCC) reads which hit DCC Key / HTile compressed tiles. |
| TCC compressed reads | GL2C_PERF_SEL_COMPRESSED_READ_0_REQ | The number of Texture Cache Channel (TCC) reads which hit DCC Key / HTile fast-cleared tiles (read 0 bytes of compressed data). |


For additional counter descriptions, click on any GPU block or counter in the counter selection UI.

![GPU Trace Counter Description](pix_gpu_trace_counter_description.png)
&nbsp;

<a id="PixGpuTraceGlossary"></a>
**Glossary**

| Term | Description |
| --- | --- |
| CB | Color Block. Pixel color blender and output. |
| CU | Compute Unit. Comprised of two SIMDs. |
| DB | Depth Stencil Block. Pixel depth-stencil test and output. |
| EA | Memory Access Efficiency Arbiter |
| GE | Geometry Engine |
| GL1A | Graphics Level1 Arbiter. Handles arbitration for GL1C. |
| GL1C | Graphics Level1 Cache. Shared by all clients in an SA. |
| GL2A | Graphics Level2 Arbiter. Handles arbitration for GL2C. |
| GL2C | Graphics Level2 Cache (a.k.a. TCC). All data from memory will be accessed through the GL2. |
| MC | Memory Controller |
| MDC | Metadata Cache |
| PA | Primitive Assembler |
| SIMD | Single Instruction Multiple Data. Executes shader waves. |
| SA | Shader Array. Comprised of WGPs on Xbox Series X&#124;S or CUs on Xbox One. |
| SC | Scan Converter |
| SE | Shader Engine. Comprised of SAs. |
| SQ | SeQuencer. Main unit for instruction scheduling in shader system. |
| SQC | SeQuencer Caches. Contains both instruction cache (I$) and data cache for scalar unit access (D$). |
| SU | Setup Block. Receieves vertex data for primitives. |
| SX | Shader X-bar. Shader export X-bar to CB and DB. |
| TCP | Texture Cache Pipe. L0 cache on a WGP. |
| TCA | Texture Cache Artiber. Handles arbitration for TCC. |
| TCC | Texture Cache Channel |
| UCP | User Clip Plane |
| VTE | Viewport Transform Engine |
| WGP | Work Group Processor. Comprised of 2 CUs. (Xbox Series X&#124;S only) |


## See also

 [GPU Trace Capture](../tools\tools-console\pix/pix.md)

 [Analyzing GPU performance](../gpu/gpu-performance.md)

 [PIX](../gpu/pix-gpu-resources.md)


