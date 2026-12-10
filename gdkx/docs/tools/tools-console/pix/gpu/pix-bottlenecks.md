---
author: aablackm
title: "PIX GPU Bottlenecks"
description: "Describes how to use PIX to inspect bottlenecks."
kindex: pix bottlenecks
ms.author: jobrow
ms.topic: article
edited: 00/00/0000
ms.date: '08/01/2022'
permissioned-type: private
---

# PIX GPU Bottlenecks

PIX has the capability to display GPU bottlenecks based on utilization of the hardware. The GPU capture **Timeline** view displays these bottlenecks aligned with events in the capture, while the **Dr. PIX** view displays these bottlenecks for a configurable range of Global IDs.

## Bottleneck Timeline

The bottleneck timeline uses streaming performance counters (SPM) to gather hardware counters for various blocks and compares them to the max rate for the corresponding hardware block. You can hover over the bottleneck name to view the max rate for the hardware you are running analysis on.

![Image of the GPU bottleneck timeline](pix_gpu_bottlenecks_timeline.png)


## Dr. PIX Bottlenecks

Dr. PIX compares the time that various blocks were busy to the total frame playback time. These bottlenecks are displayed as the percentage of time busy.

![Image of the frame playback bottlenecks displayed as a bar graph](pix_gpu_bottlenecks_drpix.png)

## Bottleneck Descriptions

| Bottleneck | Description|
| --- | --- |
| Primitives| The number of primitives input to the primitive assembler (PA). Uses PERF_PAPC_PA_INPUT_PRIM. |
| Vertices | The number of vertices processed. Uses GE_PERFCOUNT_SEL_SPI_VSVERT_VALID + GE_PERFCOUNT_SEL_SPI_ESVERT_VALID + GE_PERFCOUNT_SEL_SPI_LSVERT_VALID + GE_PERFCOUNT_SEL_SPI_HSVERT_VALID. |
| Pixels | The number of pixels coming from shader export (SX) to the depth block (DB).  Uses SX_PERF_SEL_DB0_HALF_QUADS + SX_PERF_SEL_DB1_HALF_QUADS. |
| Depth | The number of pixels depth tested per clock. |
| Texture Buffer Fetch | The number of texture requests to UTCL0. Uses TCP_PERF_SEL_UTCL0_REQUEST. |
| DRAM Bandwidth | Combined DRAM bytes read and written per clock. Uses GL2C_PERF_SEL_EA_RDREQ_DRAM_32B + GL2C_PERF_SEL_EA_WRREQ_DRAM_32B. |
| VALU | Vector ALU instruction clocks busy. Uses SQ_PERF_SEL_INST_CYCLES_VALU. |
| SALU | Scalar ALU instructions. Uses SQ_PERF_SEL_INSTS_SALU. |
| VMEM | Vector memory instruction clocks busy. Uses SQ_PERF_SEL_INST_CYCLES_VMEM. |
| SMEM | Scalar memory instructions. Uses SQ_PERF_SEL_INSTS_SMEM. |
| LDS | Local Data Store instruction clocks busy. Uses SQ_PERF_SEL_INST_CYCLES_LDS. |
| GDS | Global Data Store instruction clocks busy. Uses SQ_PERF_SEL_INST_CYCLES_GDS. |
| Export | Export instruction clocks busy. Uses SQ_PERF_SEL_INST_CYCLES_EXP. |
| Branch | Branch instructions. Uses SQ_PERF_SEL_INSTS_BRANCH. |