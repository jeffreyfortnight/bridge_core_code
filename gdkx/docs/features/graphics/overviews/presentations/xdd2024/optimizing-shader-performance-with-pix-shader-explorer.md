---
title: "Optimize shader performance with the PIX Shader Explorer"
description: "Describes enhancing shader performance for Xbox Series X|S by understanding shader execution and occupancy, identifying occupancy limiters, and using tools like Shader Explorer and Shader Query and Trace Tool (SQTT)."
ms.topic: overview
ms.date: 10/09/2024
permissioned-type: private 
---

# Optimize shader performance with the PIX Shader Explorer

> [!NOTE]
> This article is based on the ["Optimizing shader performance with PIX’s Shader Explorer"](https://developer.microsoft.com/en-us/games/events/devdays/en-dev-days-2024/optimizing-shader-performance-with-pix-shader-explorer/) presentation given at Xbox Dev Days 2024. This information was current as of May 2024. Several features might have changed or been updated since then.

This article describes how to use the Shader Explorer tool in PIX to optimize shader performance. Effective shader code maximizes the GPU and hardware resources across shader waves. This tool helps you profile and optimize that code. 

## Shader occupancy

This article covers shader occupancy and the following factors that affect it.

* Optimizing shader register pressure
* Profiling the real execution cost of a shader
* Using the PIX Shader Explorer to improve occupancy and performance in your game

### Occupancy limiters in Xbox Series X|S

*Occupancy* is how many waves of a shader can run at the same time on the GPU. 
Occupancy is limited by several fixed-size hardware resources. 
Occupancy's main limiters are as follows.

* Waves
* Threads
* Vector general-purpose registers (VGPRs)
* Local data store (LDS)
* Scratch memory 

**Figure 1.  Fixed-size hardware resources shared across all GPU work.**

![Fixed-size hardware resources shared across all GPU work](xdd24-gr06-s05x.png)

Figure 1 shows a timeline in PIX. Each of the occupancy limiters has its own lane. They show how much of a resource is used at a given point in the frame. If a particular occupancy lane reaches its limit, it indicates that the limiting shader resource prevents more waves from launching. If the graph isn't full, you could be limited by something outside the shader. To identify the type of GPU work that's occurring and determine if any processes are reaching their limits, check the PIX Bottlenecks graph.

**Figure 2.  PIX Bottlenecks graph.**

![PIX Bottlenecks graph](xdd24-gr06-s06x.png)

Figure 2 shows the PIX Bottlenecks graph. 

#### Waves

The first occupancy limiter is waves. In GPU programming, *waves* refer to groups of threads that execute together on a Single Instruction, Multiple Data (SIMD) unit. Each wave consists of a fixed number of threads, typically 32 or 64, depending on the GPU architecture. These threads execute the same instruction simultaneously but operate on different data elements. This parallel execution model helps maximize the GPU's computational efficiency by reducing idle time and improving resource utilization.

**Figure 3.  GPU diagram.**

![GPU diagram](xdd24-gr06-s07x.png)

Figure 3 is a GPU diagram that shows how the GPU is organized.

* Shader engines are at the top level. 
  * On Xbox Series S, there is one shader engine.
  * On Xbox Series X, there are two shader engines.
* Each shader engine can have multiple shader arrays. 
  * Each shader array can have multiple Work Group Processors (WGPs).
* Within each WGP, there are four SIMDs. 
  * A group of two SIMDs is called a *compute unit* (CU). 

Each SIMD can run up to 20 waves at a time. This applies if you're running the shader in wave32 mode or wave64 mode. Wave32 is the native mode on Xbox Series X|S GPUs. When running a shader in wave64 mode, it runs two wave32s and issues each vector instruction twice: once for the lower 32 VGPR lanes and once for the upper 32 VGPR lanes. If the `exec` mask is zero for one of the wave32s, it won’t issue the instruction for that half. The shader needs to issue the scalar instructions only once. 

#### Threads

The next occupancy limiter is threads. In GPU programming, *threads* are the smallest units of execution that perform computations or memory operations. Each thread executes a portion of the code, and multiple threads run concurrently to maximize the GPU's parallel processing capabilities. 

In wave32 mode, each wave has 32 threads. In wave64 mode, each wave has 64 threads. The default for shaders is running in wave64 mode, but you can switch to wave32 by using the `__XBOX_ENABLE_WAVE32` compiler define.
It’s not clear in advance which wave size will be better. Some developers use wave32 everywhere except for pixel shaders. It typically depends on the workload and takes some investigation. Use PIX and its Edit and Continue feature to change the wave mode and see the resulting performance.

#### Vector general-purpose registers

The third occupancy limiter is VGPRs. In GPU programming, Vector General-Purpose Registers (VGPRs) are used to store data that is unique to each thread within a wave. These registers are directly manipulated by the Vector Arithmetic Logic Unit (VALU), which performs most of the computational tasks, including floating-point operations, memory loads, and logical operations. 

There is a maximum of 256 VGPRs available to a wave. This is a limitation of the Instruction Set Architecture (ISA) because it encodes the VGPRs by using 0-255 as indexes.  

When running in wave32 mode, there are 1,024 VGPRs available per SIMD. They're allocated in blocks of 8. 

When running in wave64 mode, there are 512 VGPRs available per SIMD. There are two wave32s that run in lockstep. These VGPRs are allocated in blocks of 4. 

**Figure 4.  VGPRs and occupancy.**

![VGPRs and occupancy](xdd24-gr06-s09x.png)

Figure 4 shows that the number of VGPRs used by a shader correlates with its theoretical occupancy. Wave32 mode is in the purple (left) column. Wave64 mode is in the pink (right) column. 

Some occupancy numbers in these columns have dashes for VGPRs. This indicates that achieving these numbers isn't possible because VGPRs are allocated in blocks rather than individually.

Occupancy thresholds are most relevant when running a single shader at a time. For example, an isolated dispatch. When running a single shader, the number of VGPRs used directly translates to its theoretical occupancy. This assumes the shader isn't limited by other factors like pixel rate or vertex rate. Reducing VGPRs increases occupancy by allowing more waves to be launched.

In many cases, however, a single shader isn't being run at a time. For example, there might be vertex and pixel shaders running simultaneously or graphics and compute work for async compute. Reducing VGPRs might improve performance if it frees up enough VGPRs to fit in another wave of one of the shaders. Reducing VGPRs won’t help in cases that are pixel bound or geometry bound. 

Use PIX to see how many VGPRs a shader uses. 

**Figure 5.  PIX Pipeline view.**

![PIX Pipeline view](xdd24-gr06-s11ax.png)

Figure 5 shows the PIX Pipeline view. In **GPU Instructions**, select a shader to see the number of VGPRs it uses.

**Figure 6.  PIX Timeline view.**

![PIX Timeline view](xdd24-gr06-s11bx.png)

Figure 6 shows the PIX Timeline view. To see how many VGPRs are used by the shader that's associated with the waves (outlined in purple), hover over any of the occupancy graphs, .

#### Local data store

The fourth occupancy limiter is a local data store (LDS). It's the on-chip local memory that gets allocated in a shader. It's accessible to all threads in a thread group. 

There are two modes for allocating LDS. The first mode is called *Work Group Processor* (WGP) mode. In it, the entire LDS is shared by all four SIMDs in the WGP. The second mode is called *compute unit* (CU) mode. This is the default mode. In it, LDS is split into two allocations. Each of the two CUs in the WGP has access to half. All waves of a single thread group must then run on the same CU.

**Figure 7.  LDS diagram.**

![LDS diagram](xdd24-gr06-s12x.png)

Figure 7 shows an LDS diagram. Each CU, or pair of SIMDs, has its own texture addresser (TA) block and texture data (TD) block. This shows that the waves running on a pair of SIMDs need to be arbitrated. 

#### Scratch memory

The last occupancy limiter is scratch memory usage. We recommend avoiding it because it's slow. The exception is that DirectX Raytracing (DXR) requires scratch memory to state during traversal. 

There are two cases where a shader spills VGPRs to scratch memory.

* When it uses more than 256 VGPRs (because ISA only encodes 0-255)
* When the local array in the shader exceeds 64 elements

In the first case, the compiler stores some VGPR values in scratch memory while continuing to use the VGPRs for other values. In the second case, the array is stored in scratch memory.

To ensure that your shaders don’t use scratch memory, set the `__XBOX_PER_THREAD_SCRATCH_SIZE_LIMIT_IN_BYTES` compiler define to zero. If the shader needs to use scratch memory, the compilation fails. 

If your shaders don't use scratch memory, save memory by setting the size of the graphics and compute scratch allocation to zero when you create the device.

If some of your shaders require scratch memory, use the `__XBOX_ENABLE_SPILL_TO_LDS` compiler define. This spills the extra VGPRs to LDS instead of scratch memory.

#### Example 1: Low waves and high scratch memory

**Figure 8.  Low waves and high scratch memory.**

![Low waves and high scratch memory](xdd24-gr06-s14x.png)

Figure 8 shows the Wave and Scratch occupancy graphs in the PIX Timeline view. In this example, scratch memory usage is high (outlined in purple), but wave occupancy is low. No more waves can be launched unless the scratch memory usage of the shader can be reduced.

#### Example 2: Low waves and high VGPRs

**Figure 9.  Low waves and high VGPRs.**

![Low waves and high VGPRs](xdd24-gr06-s15x.png)

Figure 9 shows the Wave and VGPR occupancy graphs (outlined in purple) in the PIX Timeline view. It shows that the shader has high VGPR usage and medium wave occupancy. To increase occupancy, reduce the VGPRs. 

## PIX Shader Explorer

Use PIX Shader Explorer to improve occupancy. Shader Explorer was available in PIX in the October 2023 Microsoft Game Development Kit (GDK).

You can use Shader Explorer to optimize a shader. This process has the following steps.

1. Identify the shader in a PIX GPU Capture.
1. Generate the performance data.
1. Analyze the register pressure.
1. Make iterative changes to improve performance.

### Demo 1: Using PIX Shader Explorer to optimize a shader

Demo 1 provides a walkthrough of the previous four steps for optimizing a shader by improving its occupancy.

#### Identify the shader in a PIX GPU Capture

**Figure 10.  PIX GPU Capture.**

![PIX GPU Capture](xdd24-gr06-s17x.png)

Figure 10 shows the GPU Capture from example 1. The `LightClustering` shader has high scratch memory usage but has low wave occupancy. Although scratch memory is at its maximum, there's an occupancy of only one wave. 

In figure 10, the dispatch that uses scratch memory is outlined in purple. Select the dispatch and switch to the Pipeline view. 

In this demo, the Pipeline view displays the  shader's high-level shader language (HLSL) source code, compiler options, and the **Options** panel. 

To open the shader in Shader Explorer, select the **Export to Project** button in the **Options** panel. Selecting this button opens a new PIX Shader Explorer project (Shader Explorer 1.xpix) with the HLSL code and compiler options from the GPU Capture. 

**Figure 11.  Export to Project button.**

![Export to Project button](xdd24-gr06-s17-01x.png)

Figure 11 shows the PIX Pipeline view with the **Shader Explorer** section and **Export to Project** button outlined in purple in the **Options** panel. 

#### Generate the performance data

Generating the performance data requires a compilation of the shader. 

**Figure 12.  Shader Explorer before the shader is compiled.**

![Shader Explorer before the shader is compiled](xdd24-gr06-s17-02x.png)

Figure 12 shows the new Shader Explorer project with the source code and compiler options. To compile the shader in your project, select the **Compile** button (outlined in purple in figure 12) in the **Source** view. During compilation, PIX passes additional arguments to the compiler. This generates the performance data that's needed by Shader Explorer. 

**Figure 13.  Shader Explorer after the shader is compiled.**

![Shader Explorer after compilation](xdd24-gr06-s17-03x.png)

Figure 13 shows the Shader Explorer project after the shader has been compiled. The supplementary views have new data that came from the compilation. 

The right side of the **Block Disassembly** view shows the GPU instructions for the shader and inline source code. To view the call stack information for the instruction in your project, hover over the `src` and inline links in the instructions. You can then walk the call stack to understand how HLSL and the GPU instructions map together.

The green bars in the middle of the view in figure 13 represent the register pressure. It has a direct effect on game performance. It's one of the primary occupancy limiters. Figure 13 also shows that there are 236 VGPRs required by this shader. In addition to VGPRs, scalar register usage can also be checked. To configure which register types are displayed (scalar general-purpose register (SGPR), VGPR, or both) in your project, use the **Register Types** toggle in the **Options** panel in the **Block Disassembly** view. 

#### Analyze the register pressure

To analyze the register pressure in your project, select the **Go to Max VGPRs** button in the upper-right corner (outlined in purple in figure 14). This shows you the instruction that has the highest VGPR usage. In figure 14, the shader is using 234 of 236 VGPRs. VGPRs are allocated in blocks. Although the shader uses 234 VGPRs, it allocates 236. Begin your own investigation by looking at the GPU instructions to understand what the hardware is doing.

**Figure 14.  Go to Max VGPRs button.**

![Go to Max VGPRs button](xdd24-gr06-s17-04x.png)

Figure 14 shows the **Go to Max VGPRs** button outlined in purple.

When examining the GPU instructions, the GPU reaches its maximum capacity at the loop. In the shader, buffer loads occur above the loop, and temporary VGPRs are moved below the loop. This indicate that data is being stored in memory.

Figure 15 shows the point of maximum pressure. The v135 register is selected (outlined in purple) to show where it's being used.

**Figure 15.  v135 register.**

![v135 registers](xdd24-gr06-s17-05bx.png)

Figure 15 shows the v135 register outlined in purple.

Go to the previous usage of this register in your project by using the shortcut Shift+F4. In figure 15, v135 was written from v66. In demo 1, v66 was written from v162. Looking at the previous usage of v162, there was a buffer load. 

Going forward in demo 1 (F4 key) for figure 15, a value was read from a buffer into a register, moved to another register, moved to yet another register, and then stored back into memory.

You can return to where the register pressure is highest and examine the HLSL code. There you'll see that elements are copied from one index of an array into another. Select F12 in your project to go to the definition of the array. As an example, figure 16 shows that the size of the array is set to 64. 

**Figure 16.  Definition of the distanceToCenter array.**

![Definition of the distanceToCenter array](xdd24-gr06-s17-06x.png)

Figure 16 shows the definition of the `distanceToCenter` array outlined in purple.

Because the shader in demo 1 has a limit of 256 VGPRs, and it has already used 234 VGPRs, there isn't room to store 64 elements of the array in the registers. In this case, the excess elements spill to  memory. This explains why the GPU instructions were loading data from memory, then rearranging the registers, and then storing the data back to memory.

When examining the array in demo 1, the maximum index accessed is `maxLights-1`. The `maxLights` value originates from `LightsPerCluster.x` that's derived from a constant buffer. In the GPU Capture, this value is 32. Although the array is allocated a size of 64, it only uses half of it.

#### Make iterative changes to improve performance

In demo 1, the array size was changed from size 64 to size 32. The inline source code disappeared when the change was made. To go back to 64 Ctrl+z was selected. The inline source code then reappeared. Changes to the HLSL source code mean that the inline assembly is no longer displayed because PIX can't guarantee that the source code matches the GPU instructions.

**Figure 17.  Create a new revision of HLSL source code.**

![Create a new revision of HLSL source code](xdd24-gr06-s17-07x.png)

Figure 17 shows how to create a new source code revision.

To keep a reference to the original code, use the following steps.

1. Select the **Revisions** icon button (outlined in purple in figure 17) to display the **Revisions** panel (also outlined in purple in figure 17). 
1. Select **Create New** in the **Revisions** panel, and then create a new revision. 
   * There are now two revisions—the original and a new revision. The revision is a duplicate of the original with the same HLSL code and compiler options. You'll use the new revision to make your changes. 
1. Change the `distanceToCenter` index from 64 to 32, and then recompile. 
1. Select the **Go to Max VGPRs** button. In demo 1, the maximum register pressure is now 141 VGPRs and is still at the same line of code. Reducing the size of the array reduced the VGPRs by almost 100 VGPRs. Any VGPR reduction is an improvement. 

**Figure 18.  Import from Project.**

![Import from Project](xdd24-gr06-s17-08x.png)

Figure 18 shows the dialog for importing a revision from another project.

Next, check how this change affected the frame time and wave occupancy. 

1. Return to the GPU Capture, and then select the **Import from Project** button (outlined in purple in figure 18). This brings the changes you made in Shader Explorer into the GPU Capture. 
1. In the dialog that appears, select the new revision ("Revision 1"), and then select **Import**. This brings any compiler options and HLSL changes into the GPU Capture.

**Figure 19.  GPU Capture after the import.**

![GPU Capture after the import](xdd24-gr06-s17-08ax.png)

Figure 19 shows the GPU Capture after the import from the Shader Explorer project.

1. The yellow **Edit** button appears, indicating that there are unapplied edits. 
1. Scroll up in the code to see the change to the `distanceToCenter` index from 64 to 32. 
1. Switch to the Timeline view to see the original shader's running speed. In demo 1, it was running at about 0.5 ms. 

**Figure 20.  Timeline view before the edit is applied.**

![Timeline view before the edit is applied](xdd24-gr06-s17-08bx.png)

Figure 20 shows the Timeline view before the edit is applied.

1. Select the **Edit** button and then apply the change. 

Figures 21 through figure 24 show the results in demo 1 after the edit is applied.

**Figure 21.  Shader now runs at 2.9 ms.**

![Shader now runs at 2.9 ms](xdd24-gr06-s17-08cx.png)

Figure 21 shows that there is an improvement in runtime because the shader now runs at 2.9 ms after the edit is applied.  

**Figure 22.  Scratch memory no longer used.**

![Scratch memory no longer used](xdd24-gr06-s17-08dx.png)

Figure 22 shows that scratch memory is no longer used because the reduction in the array size allowed the shader to fit everything in VGPR.

**Figure 23.  VGPRs are maxed out.**

![VGPRs are maxed out](xdd24-gr06-s17-08ex.png)

Figure 23 shows that the VGPRs are now maxed out after the edits are applied.

**Figure 24.  Shader launches seven waves.**

![Shader launches seven waves](xdd24-gr06-s17-08fx.png)

Figure 24 shows that the shader in demo 1 can now launch seven waves. This is an improvement over the single wave from before the edit was applied. 

Return to the Shader Explorer project, and then see if it can be improved further by creating a new revision and repeating these steps.  

The array in demo 1 is a local array that's allocated in VGPRs. This contributes to the VGPRs being maxed out. You can use the following steps to further improve performance.

1. Allocate the array in LDS by moving it out of the `ClusterLights` function, and then prepend it with `groupshared`. 
1. Change the array into a 2-dimensional array with the first dimension of size 64. 
   1. This is done because the thread group size is 4 x 4 x 4 with 64 threads. 
   1. There is now a dimension of this array for each thread. 
   1. The second dimension is 32 by using the earlier observation that none of the shaders used a value higher than 32 for `maxLights`. 
1. Because LDS arrays aren't zero-initialized like local arrays, initialize it with the loop added where the original declaration of `distanceToCenter` was as shown in the following code. 

```cpp
 for (int dtc = 0; dtc < 32; ++dtc)
 {
    distanceToCenter[LocalInvocationIndex][dtc] = (LightDistance)0.f;
 }  
```

4. Update each usage of the local array to be two-dimensional by adding the `LocalInvocationIndex` dimension. This puts all access to this local array into LDS memory and should relieve some of the VGPR pressure. 
1. Compile the new revision. After compilation in demo 1, the shader now uses 26 VGPRs. 
1. Select **Go to Max VGPRs** to go to the area with the highest pressure. This is still in the area where elements were moved around in the array. 

**Figure 25.  Area of maximum pressure and LDS read/write instructions.**

![Area of maximum pressure and LDS read/write instructions](xdd24-gr06-s17-10x.png)

Figure 25 shows the area of maximum pressure. Instead of the GPU moving the registers around, there are now instructions in red that read to and write from LDS.

Demo 1 showed returning to the GPU Capture and importing Revision 2. Next, it showed switching to the Timeline view and applying the edits. This reduced the `LightClustering` duration from 0.29 ms to 0.13 ms. 

**Figure 26.  Duration after applying edits.**

![Duration after applying edits](xdd24-gr06-s17-11x.png)

Figure 26 shows that the `LightClustering` duration was reduced from 0.29 ms to 0.13 ms. The occupancy lanes show that VGPR usage went down and is no longer maxed out. 

The new shader occupancy limiter is LDS. However, this is expected. Wave occupancy is at four, down from seven. The performance improved, even though the occupancy decreased. This can occur if you significantly decrease the shader's Vector Arithmetic Logic Unit (VALU) instructions. This can also change memory access patterns that could cause less cache thrashing and lead to better performance.

#### Demo 1 summary

Demo 1 started with a shader that had high scratch memory usage, limiting occupancy. Initially, the shader ran at 0.5 ms. Shader Explorer was used to discover a large local array that was only half utilized. In iteration 1 (figure 28), the array size was decreased. This eliminated scratch memory usage and improved shader duration to 0.29 ms and improved occupancy. After the array size was decreased, VGPRs became the new occupancy limiter. When the array was moved to LDS, VGPRs were reduced and runtime performance improved to 0.13 ms. However, shader optimization isn't always linear. From iteration 1 to iteration 2, occupancy decreased from seven waves to four waves, but frame time improved. This decrease in occupancy occurred because LDS became the new occupancy limiter.

**Figure 27.  Demo 1 iterative changes.**

![Demo 1 iterative changes](xdd24-gr06-s18x.png)

Figure 27 summarizes the iterative changes made in demo 1 to optimize shader performance. 

Shader Explorer in PIX can help identify where a shader's VGPR usage is highest. It can also trace the lifetime of VGPRs. Use it to look for registers with long lifetimes and consider options for reducing the lifetimes. For example, reloading data from textures between uses. This approach increases memory transactions in the shader and could improve occupancy and overall performance, depending on the situation. 

## Shader Sequencer Thread Trace and Shader Trace 

Shader Sequencer Thread Trace (SQTT) is a low-level profiling trace in PIX that's used to record general activity across a shader engine (SE) and detailed activity on one SIMD. It's used as follows.

* Generating the timing of GPU work items
* Generating occupancy graphs
* Tracking the use of graphics contexts in the **Active Contexts** lane

**Figure 28.  SQTT usage in PIX.**

![SQTT usage in PIX](xdd24-gr06-s20x.png)

Figure 28 shows a timing graph of GPU work items and an occupancy graph with an active contexts tracking lane. SQTT is used at a high level to populate wave and occupancy data and at a low level in Shader Trace. 

Shader Trace is a PIX tool that uses SQTT data to provide a detailed instruction trace of a single SIMD. Shader Explorer then uses the data from Shader Trace to investigate shader performance.

### Demo 2: Profiling with Shader Trace

Demo 2 shows how to use Shader Trace with Shader Explorer to understand wave execution and hardware utilization. Demo 2 begins where demo 1 left off with the same `LightClustering` dispatch selected. 

Demo 2 begins by opening the **Tools** tab and then opening the **Shader Trace** view. 

**Figure 29.  PIX Tools tab and Shader Trace view.**

![PIX Tools tab and Shader Trace view](xdd24-gr06-s24-01x.png)

Figure 29 shows the results in PIX after the generate trace button (outlined in purple) was selected. Demo 2 traced one SIMD on the hardware with the optimized edits applied to the same dispatch. The trace generated four rows of waves that were running. They corresponded to the wave occupancy of four per SIMD in the occupancy graph. The colors mapped to the **Instructions** types in the legend. 

Because this shader was optimized, its VALU usage is low. In other shaders, the VALU usage is maxed out. This is because VALU is a shared resource. Only one wave can issue a VALU instruction per clock cycle per SIMD. Looking at the utilization timelines, it's clear where a shader is bottlenecked on a particular instruction type. It's also possible to identify export stalls or arbitration stalls.

**Figure 30.  Utilization timeline with an export stall.**

![Utilization timeline with an export stall](xdd24-gr06-s24-04x.png)

Figure 30 shows a timeline with an export stall highlighted.

Next, a wave is selected and then examined in the **Shader Stats** view. 

**Figure 31.  Shader Stats view.**

![Shader Stats view](xdd24-gr06-s24-05x.png)

Figure 31 shows the PIX **Shader Stats** view. This view displays the shader's execution in real time. In demo 2, the instructions were clicked to see the following.

* The instruction's position in the wave timeline
* How many cycles it costs to issue an instruction
* How many times each instruction was issued

If an instruction appears several times, it likely indicates a loop. In demo 2, sorting by **% of Total** showed the costliest instructions at the top of the list. In this shader for demo 2, the costliest instruction is a `wait` instruction that takes 43% (outlined in purple) of the total time of the shader. The next most expensive instruction is an `add` instruction that takes 16% (outlined in purple) of the time . Knowing the cost of each instruction can help you understand the context of the shader as you write it.

Next, the shader trace data was exported into the Shader Explorer project. The shader was selected and exported into a new revision of the existing project. In demo 2, there's only a compute shader. However, there might be more than one shader, like a vertex shader or a pixel shader. 

In demo 2, the **Compile** button was selected. In the shader's instruction execution data, the costs for each instruction and the instruction type were visible.

**Figure 32.  Instruction execution data.**

![Instruction execution data](xdd24-gr06-s24-06x.png)

Figure 32 shows the GPU instructions, the costs for each instruction, and the instruction-type breakdown.

**Figure 33.  PIX Go to Max Cost button.**

![PIX Go to Max Cost button](xdd24-gr06-s24-08x.png)

Figure 33 shows the **Go to Max Cost** button outlined in purple. Selecting this button takes you to the costliest instruction. In demo 2, it's a `wait` instruction with a cost of 18.91% that occurs in a loop.

The **Go to Max Cost** button looks at cost as a percentage of total time. You can also consider the cost in terms of clock cycles. To understand wave branching, look at the percentage of waves that hit each instruction.

Knowing the instruction level execution cost is as important as understanding the HLSL-level execution costs.

**Figure 34.  PIX Functions view in Callstack mode.**

![PIX Functions view in Callstack mode](xdd24-gr06-s24-09ax.png)

Figure 34 shows the **Functions** view opened to `main` in **Callstack** mode.

For demo 2, in the **Functions** view, `main` was selected. In `main`, almost 84% of the time is used in the `ClusterLights` function. Because every GPU instruction can't be correlated with a line of HLSL code this number won't add up to 100%. For example, shader setup or parameter interpolation code won't map back to HLSL instructions. `ClusterLights` is at almost 84%, or almost the entire shader. You can view the breakdown of instruction types and their costs for each line of code.

**Figure 35.  Functions view and hot spots.**

![Functions view and hot spots](xdd24-gr06-s24-09x.png)

Figure 35 shows the `if` statement in the **Callees** column.

In PIX, a *hot spot* is an area where significant computational resources are used. Quickly find hot spots by following the **Callees** in the **Functions** view. In figure 35, almost 37% of this shader is spent on an `if` statement. Looking at the correlated GPU instructions there's an expensive `wait` for buffer loads. There are also several other expensive instructions like the scalar `OR` operations and comparison. 

Some helper functions are individually inexpensive but are frequently called throughout the shader. In **Callstack** mode of the **Functions** view, these might not appear in any given callstack. Instead, switch to **Aggregate** mode to see the cost aggregated over all lines of code at the source level of the shader.

**Figure 36.  PIX Functions view in Aggregate mode.**

![PIX Functions view in Aggregate mode](xdd24-gr06-s24-10x.png)

Figure 36 shows the PIX **Functions** view in **Aggregate** mode

There are two ways to view the instruction cost data: in the aggregate or by call stacks. To iterate and obtain new shader trace data and execution times, edit the shader by using the instruction cost data, and then import it back into the GPU Capture. 

### Create a Shader Explorer project

Creating a Shader Explorer project, starting with a PIX GPU Capture, has been covered. However, you might not have a GPU Capture for the shader you’re interested in. If so, you can create a Shader Explorer project directly from either a shader .pdb file or an .hlsl file by using the following steps. 

1. Open PIX, and then select **File** from the menu bar.
1. Select **Open** and then select **Computer**.
1. Select the browse button next to the **Filename** field.
1. Go to the folder that contains the .pdb or .hlsl files, and then select a file for your project.

Although you won’t have access to the shader trace and instruction execution time features, you'll still be able to use all the register pressure features.

**Figure 37.  Create a new Shader Explorer project with a .pdb file or an .hlsl file.**

![Create a new Shader Explorer project with a .pdb or an .hlsl file](xdd24-gr06-s25-01x.png)

Figure 37 shows selecting a .pdb file or an .hlsl file in PIX to create a new Shader Project. 

If you don’t already have a .pdb file or HLSL code to start with, there are several templates to help you get started. You can create an empty Shader Explorer project in PIX using templates by using the following steps. 

1. Open PIX, and then select **File** from the menu bar.
1. Select **New**.
1. Select one of the standard templates.

**Figure 38.  Create a new Shader Explorer project with templates.**

![Create a new Shader Explorer project with templates](xdd24-gr06-s26-01x.png)

Figure 38 shows a list of standard templates for opening a new Shader Explorer project. 

## Contact us

If you have questions about using PIX Shader Explorer or if you’d like to give feedback about it, send an email to the PIX team at <pix@microsoft.com>.

## Next steps

If you'd like to review the presentation materials related to this article, download the following files from [Xbox Developer Download Secure Data Storage (SDS)](https://www.microsoft.com/en-us/software-download/gdk).

* Slide deck: G02.EN_Xbox_Shader_Compiler.XboxDevDays2024.pptx in Dev Days 2024 (en) Graphics Track Presentations (DD.EN.2024.05) 
* Video presentation: G02US.EN_XboxShaderCompiler.XDD2024.mp4 in DevDays2024-enGraphicsTrackVideos-DD.EN.2024.05

### Download the Microsoft PowerPoint presentations and videos 

1. Go to [Game Development Kit (GDK) downloads](https://www.microsoft.com/software-download/gdk).

1. Under **Select file type**, select **Conference Materials**, and then select **Confirm**.

1. Under **Select build/version number**, choose the following graphics presentations.

   * Dev Days 2024 (en) Graphics Track Presentations (DD.EN.2024.05)

   * Dev Days 2024 (en) Graphics Track Video (DD.EN.2024.05)

   * Dev Days 2024 (ja) Graphics Track Presentations (DD.JA.2024.05)

1. Select **Download Now**, and then wait for the .zip file to finish downloading.

1. Go to your local Downloads folder, and unzip (extract) the files from the compressed folder.

<a id="see-also"></a>

## See also

[PIX Shader Explorer](../tools\tools-console\pix/pix.md)


