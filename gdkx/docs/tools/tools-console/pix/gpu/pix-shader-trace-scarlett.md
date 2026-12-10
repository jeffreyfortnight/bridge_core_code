---
author: aablackm
title: "PIX Shader Trace (Xbox Series X&#124;S)"
description: "Describes how to use PIX to inspect shader waves and instructions."
kindex: pix shader trace
ms.author: jobrow
ms.topic: article
edited: 00/00/0000
ms.date: '08/01/2022'
permissioned-type: private
---

# PIX Shader Trace (Xbox Series X&#124;S)

PIX has the capability to view the execution of waves and instructions on the GPU for Xbox Series X&#124;S GPU captures. The **Shader Trace** view is on the **Tools** tab in the default layout.

## Configuration

You can configure a trace by opening the **Options** panel from the toolbar at the top of the view. You can select the Global IDs to trace, among a variety of other options. Once you have configured the trace, click the "Generate Trace" button in the toolbar to generate the trace.

The waves from one Shader Engine and the instructions from one SIMD can be captured in a single trace. You can configure the SIMD to trace in the **Options** panel.

## Waves and Instructions

Once a trace is generated, you will see the waves that were executed on the traced SIMD. To view all of the waves that were executed on the selected Shader Engine, toggle "All Waves" in the **Options** panel.

When viewing the waves of the traced SIMD, the view will auto-adjust to fit the number of waves in view. To lock the waves in place so that they don't move as the view rescales, toggle "Fixed Lane Count" in the **Options** panel.

When you click on a wave from the traced SIMD, the view will switch to diplay the single wave and its instructions. The **Trace Tokens** and **Shader Stats** panels will become visible. The **Trace Tokens** panel displays the tokens captured by the hardware as the wave ran, with one entry per instruction executed. If "Other SIMD" is enable in the **Options** panel, this will also include tokens from the SIMD that shares a Texture Unit with the traced SIMD, which helps understand shared resource utilization. The **Shader Stats** panel displays stats for each instruction in the order it appears in the shader binary. You can toggle this view between the selected wave and all waves for the selected shader on the traced SIMD.

## Shader Stats

The shader stats represent either the selected wave or all waves for the selected shader on the traced SIMD, based on the toggle option.

- Issue Count: The average number of times the instruction was issued.

- Arbitration Stall Count: The average number of times the instruction had an arbitration stall.

- Arbitration Stall Cost: The average number of SCLKs the waves were ready but unable to issue the instruction. See the section on stalls below for more details.

- Total Stall Cost: The average number of SCLKs between this issue and the previous issue on the same wave.

- Issue Gap: The average number of SCLKs between the instruction and the previous instruction on the same wave.

- Issue Cost: The average number of SCLKs to issue the instruction.

- % of Total: The cost of the instruction relative to the cost of all instructions. Total cost = issue gap + stall cost + issue cost

- % of Longest: The cost of the instruction relative to the costliest instruction.

- % Visited: The percentage of waves that issued the instruction at least once.

## Rendering

Instruction-heavy traces can strain the rendering performance of the timeline. If this is an issue, you can use the "Instructions" threshold in the **Options** panel to configure the granularity of the time range at which instructions are drawn.

## Understanding Utilization

Additional timeline lanes can be added from the **Options** panel: "Utilization" and "Perf Counters".

The utilization lanes display usage of the hardware's parallel functional units: VMEM (texture and LDS), VALU, Scalar (SALU and SMEM) and branch/message. There are also additional lanes for export and idle. Each unit can issue one instruction at a time. The exception is immediate instructions, indicated by the IMMED token, which are internally by each wave without using an ALU or execution path. Every wave can execute these simultaneously.

Additional utilization lanes are also derived from the instruction data to show helpful information like export stalls and arbitration stalls.

The performance counters capture bus activity on a few of the major shader engine busses. These can help provide a view of overall performance and help identify bottlenecks such as SPI wave creation speed, export bus usage, etc. The counter represents the number of cycles the bus was active over the sampling period.

&nbsp;
## **Architecture Overview**
&nbsp;

The Xbox Series X&#124;S shader architecture is based on Work Group Processors (WGPs) which execute shader programs over a set of workitems. A WGP is composed of 4 SIMD32s, two texture memory paths and a shader memory (LDS). The SIMD32s are the vector ALUs along with the vector GPRs. Each WGP also contains a Scalar Cache (SQC) which has both the instruction cache and the scalar data cache.

## Scalar and Vector ALU

The scalar and vector ALUs are similar in that they issue an instruction which they place in a FIFO. The  instruction then gathers its operands either by reading GPRs or forwarding results from previous instructions. When  the operands are all available, the instruction can execute.

Because of competition for GPR reads with other instructions, this time between issue and execution is variable. To trace execution latency, toggle "Exec Latency" in the **Options** panel. This option requires a retrace to gather the data. When you select a wave, the **Trace Tokens** panel will display the execution latency for each instruction.

The vector ALU has two parallel execution pipelines: normal FMA and Transcendental. Only one instruction is issued per clock, but both pipes can be executing at the same time. The trans pipe can only accept a new instruction at most once per 4 clocks.

## Texture Memory and LDS

The two SIMD32s in a pair both select waves to issue a VMEM instruction (texture or LDS) and send that instruction to a central arbiter. This arbiter selects between the two SIMDs and also between LDS and texture. 

This introduces uncertainty into when the instruction will actually be sent to the execution unit (Texture Addresser or LDS). To trace execution latency, toggle "Exec Latency" in the **Options** panel. This option requires a retrace to gather the data. When you select a wave, the **Trace Tokens** panel will display the execution latency for each instruction. 

This provides a complete picture of activity on the shared VMEM bus. Instructions of each of the 4 types are kept in order: Simd0 LDS, SIMD0 TA, SIMD1 LDS, SIMD1 TA.

## LDS-Direct and Vector Interpolation

VALU instructions which use LDS-Direct (which includes VINTERP instructions), are delayed by the instruction arbiter for around 5 cycles before they are issued. This delay will be visible in the trace. After a wave issues an LDS_direct/vinterp instruction, there will be a ~5 cycle delay before that wave can issue a normal type VALU instruction. Other waves may issue VALU ops during this time.

## Exports and SX Allocation

Export refers to the process of moving data from the VGPRs to the SX (export buffer). For pixel shaders this occurs for color and depth data, and for vertex shaders for position and parameter data. This path is also used for sending data to GDS.

Before a pixel or vertex shader may export, it must be allocated space in the SX's buffer. If a wave tries to issue an export instruction before it has received an allocation, it will sleep until the allocation occurs. Unlike previous architectures, there is no "early alloc" (where the alloc occurred with the wave start). All allocations occur while the wave is running.

Unlike other instructions, exports occur in two parts and are reported separately in the shader trace. When the instruction 
is issued, this is really a request for the export to occur and not the export itself. This is indicated in the trace as either a EXPREQ_GFX or EXPREQ_GDS token. All PS and VS shader exports use the GFX type for their normal exports, and GDS has its own type. An export request can be for multiple DWORDs per thread. Sometime later, the export request is granted and this is what actually reads the data from the VGPRs and transfers it to the output buffer. This is indicated in the trace by either a EXPGNT_PAR_COL or EXPGNT_POS_GDS token. 

For Pixel shaders, EXPGNT_PAR_COL means this is a color or depth export, and EXPGNT_POS_GDS means it is a GDS export. For Vertex shaders, EXPGNT_PAR_COL means this is a parameter export, and EXPGNT_POS_GDS means it is either a position export or a GDS operation.

## Branching

Branching is indicated the BRANCH_TAKEN token. BRANCH_NOT_TAKEN indicates that the branch wasn't taken on that particular execution of the instruction.

The same branch instruction may appear many times in the trace if the instruction was executed in a loop. Sometimes it may be BRANCH_TAKEN and other times it may be BRANCH_NOT_TAKEN.

## Stalls

### Export Stall

When an wave is waiting to issue an export instruction it is considered an export stall. This is the time between the previous instruction issue and the issue of the export request. Export stalls are visualized by shader stage in the Utilization lanes. Exports can stall when waiting on space in the export buffer. You can see when a wave has space allocated in the export buffer by searching for the EXPORT_ALLOC token in the **Trace Tokens** panel.

### Arbitration Stall

For each wave that is ready to issue, the arbiter picks one wave to issue one instruction of each type: VMEM (texture and LDS), VALU, Scalar (SALU and SMEM) and branch/message. Those types correspond to the utilization lanes in the Shader Trace view, with an additional lane added for exports. It is possible that for any instruction type the arbiter will choose no waves to issue. This can happen if the execution is backed up and busy with previous instructions.

If a wave is ready to issue an instruction but does not get picked by the arbiter, then the wave stalls. The READY token is inserted at the first SCLK where the wave was ready but did not execute. Any sclks between then and the wave's next issued instruction are considered a stall.

A wave will be not ready if it has no valid instruction, is waiting for a dependency-stall to clear, waiting for a 
multi-cycle instruction to finish, or is waiting on s_waitcnt, s_sleep, or s_nop.

If a wave is ready, it has a valid instruction and may either win arbitration (indicated by an issued instruction) or lose arbitration (either another wave won or no wave won). A wave can lose arbitration if the receiving unit's FIFO is full (SIMD, TA, LDS, Export-request RAM), the arbiter is locked in a clause and only that wave may win, or the arbiter is waiting for a multi-cycle memory instruction to issue (look for a previous instruction).

Arbitration stalls are visualized by instruction category in the Utilization lanes. The Arbitration Stall Cost for each instruction can be seen in the **Shader Stats** panel. It is a subset of an instruction's Total Stall Cost.

## Multi-cycle Instruction Issue

Some instructions take variable-length time to issue. The number of SCLKs to issue each instruction is indicated in the **Trace Tokens** panel's "Issue" column. The width of an instruction on the timeline is also based on the number of SCLKs to issue the instruction.

&nbsp;
## **Common Patterns**
&nbsp;

## VALU "Waterfall"

![Image of the VALU waterfall pattern](pix_gpu_shadertrace_valu_waterfall.png)

The VALU "waterfall" pattern occurs when many waves are ready to issue VALU instructions but lose arbitration because only one VALU instruction can be issued per clock.

The arbiter has rules to decide which wave gets priority at any given time, but generally it is pretty fair over a period of many-thousands of clocks. This can cause gaps where the waves get backed up waiting for other waves to issue their VALU instructions.