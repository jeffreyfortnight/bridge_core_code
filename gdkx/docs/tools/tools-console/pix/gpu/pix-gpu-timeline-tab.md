---
author: aablackm
title: "PIX GPU Timeline"
description: "An in-depth look at the PIX Timeline tab."
kindex:
- pixgpu
- gpu, GPU
- GPU Performance
- timeline
ms.topic: article
edited: 01/09/2020
ms.date: '08/01/2022'
permissioned-type: private
---

# PIX GPU Timeline

The Timeline tab (as shown in the following figure) is where you can see how long each API call took. This is a good place to start analyzing your frame. Any outliers should be easy to see.

Let's look at the following:

* [Controls](#IDTIMELINECONTROLS)
* [CPU Updates](#IDTIMELINECPUUPDATES)
* [Graphics EOP](#IDTIMELINEGRFXEOP)
* [Context Rolls](#IDTIMELINECTXROLL)
* [Execution Duration](#IDTIMELINEEXECUTNDURATN)
* [Occupancy](#IDTIMELINEOCCUPANCY)
* [ESRAM Map](#IDTIMELINEESRAM)
* [Bottlenecks](#IDTIMELINEBOTTLENECKS)
* [Counters](#IDTIMELINECOUNTERS)
* [Decompression](#IDTIMELINEDECOMPRESSION)
* [Kickoffs](#IDTIMELINEKICKOFFS)
* [Flushes](#IDTIMELINEFLUSHES)
* [Idle Shader Engines](#IDTIMELINEIDLESE)

![PIX GPU Timeline tab](pix_gpu_timeline.png)

<a id="IDTIMELINECONTROLS"></a>

## Controls

* In the Timeline tab, you can do the following:
  * Scroll left to right or top to bottom: click and drag the right mouse button.
  * Select a time range: click and drag the left mouse button. Right-click to see multiple zoom options.
  * Open Timeline Counters: click ![PIX GPU Timeline Counters chart icon](pix_gpu_timeline_counters.png), a small chart icon on the top right of the window, next to the Filter bar. For more details, see [PIX Counters](../tools\tools-console\pix/pix.md).
  * Link all the *Signals* and their associated *Wait* call: under **Settings**, select **Display correlation between all events**. 


* In the Timeline Counters tab, you can do the following:
    * Select the set of counters by using the **Counter Set** drop-down list.
    * Filter the list of counters by using the **Filter** bar.
    * Select a particular counter from the **Counters** list.

> [!NOTE]
> Selecting a value on any timeline highlights the corresponding values in other timelines and the event in the Events list.

<a id="IDTIMELINECPUUPDATES"></a>

## CPU Updates

Shows the time range where the CPU is modifying a buffer that the GPU is using in the current frame.

This might indicate a synchronization bug between the CPU and GPU code. Ideally, CPU Updates should be empty.

<a id="IDTIMELINEGRFXEOP"></a>

## Graphics EOP

A hierarchical representation of every event in the Graphics Event list.

Every rectangular block on this timeline shows the time taken by the event to complete since the previous event ended (hence the term End of Pipe (EOP)). Imagine we have only two draw calls in the Events list, and they are overlapping. Let's call them D1 and D2. D1 starts at 0.03 ms and ends at 0.07 ms, while D2 starts at 0.05 ms and ends at 0.09 ms. In the Graphics EOP timeline, you would see a block from 0.03 ms to 0.07 ms for D1, and 0.07 ms to 0.09 ms for D2.

<a id="IDTIMELINECTXROLL"></a>

## Context Rolls

Shows when a context roll occurred.

A context roll represents an update of a context register that's expensive. This timeline shows when a context roll happened. There are only eight context registers. Eight context rolls would take us back to the first register. If the first register is still in use, it will stall the GPU as we wait for the draw call to finish by using the context register.

As the density of context rolls increases, the timeline's color becomes darker. Because context rolls are expensive, you should minimize their count.

<a id="IDTIMELINEEXECUTNDURATN"></a>

## Execution Duration

Shows the actual time that every operation took.

Continuing with our example from Graphics EOP, in the Execution Duration timeline, you can expect to see two rectangles representing the draw calls, one for D1 from 0.03 ms to 0.07 ms and another for D2 from 0.05 ms to 0.09 ms.

<a id="IDTIMELINEOCCUPANCY"></a>

## Occupancy

Shows a color-coded graph of which wave types are active at any particular time for a sequence of draw calls. Selecting a draw call highlights waves belonging to that draw call.

Wave types are associated with every shader. Higher occupancy is preferred because it indicates that the processing units are being used at higher capacity. Gaps in the occupancy timeline aren't preferable because they show that the GPU was idle at that time.

There are 4 types of Occupancies displayed in the GPU timeline as stacked color-coded graphs. (Color-coded according to the shader stage using the resource)
1. *Wave Occupancy* - Graphs the number of waves utilized on the hardware across time.
2. *Thread Occupancy* - Graphs the total thread utilization on the GPU across time. For Xbox Series X&#124;S consoles, waves can be run as groups of either 32(wave32) or 64(wave64) work items. Hence the wave occupancy graph alone, cannot convey how much of the hardware threads are being used.
3. *VGPR Occupancy* - Graphs the total Vector General Purpose Register (VGPR) utilization on the GPU across time. This timeline enables the identification of register spills that cause performance penalties.
4. *LDS Occupancy* - Graphs the Local Data Share (LDS) memory utilization on the GPU across time. LDS memory is generally used for storing data shared by multiple threads in a single stage and transferring data from one shader stage to another.

The thread, VGPR and LDS occupancies only apply to Xbox Series X&#124;S consoles.

<a id="IDTIMELINEESRAM"></a>

## ESRAM Map

Shows what's in the ESRAM at any time.

At any time, you can see what's in the ESRAM, the type of resource, and the address of that resource.

ESRAM only applies to Xbox One and Xbox One&nbsp;S hardware.

<a id="IDTIMELINEBOTTLENECKS"></a>

## Bottlenecks

Shows the time spent in each GPU component that's tracked by the Bottlenecks experiment.

Hover over a bottleneck to see its peak performance (for example, 32 *pixels* can be processed per clock). This timeline shows what percentage of this peak is the bottleneck that's running at that time.

To learn more about the Bottlenecks experiment, see [Dr. PIX](../tools\tools-console\pix/pix.md).

<a id="IDTIMELINECOUNTERS"></a>

## Counters

Shows a graph displaying a snapshot of the selected performance counters.

The graphs represent instantaneous readings of the performance counters. Select the counter you're interested in from the Timeline Counters tab.

<a id="IDTIMELINEDECOMPRESSION"></a>

## Decompression

Shows the amount of time spent for decompressing various textures or bitmaps.

GPU only has a limited amount of memory. As a result, textures and bitmaps are stored in a compressed form. They're decompressed when they must be used. This timeline shows the amount of time spend during decompression.

<a id="IDTIMELINEKICKOFFS"></a>

## Kickoffs

This event is displayed when a packet (or segment) of the command queue is submitted to the GPU. This is when the command processors pick up a packet from the command queue and push it down the graphics pipeline.



PIX handles most command queue packet kickoffs with a GPU flush. This is different from the runtime. If you have many segment kickoffs in the capture, timing results and trace results might be inflated.

Each tick on the timeline represents a submission of a command queue packet.

<a id="IDTIMELINEFLUSHES"></a>

## Flushes

Because of the highly parallel execution of packets on the GPU, there's a need for synchronization. A flush represents a user-defined barrier (or fence) in the graphics pipeline to drain the operations and allow for such synchronization events.


#### Surface Sync

A surface sync event happens when the command processor receives confirmation that a relevant surface is coherent with memory. Surface syncs are expensive, and could be taking from a hundred to a thousand cycles. In most situations, a surface sync also means a context roll. Surface sync events:   

   *  Wait for previous graphics contexts to stop that touch the particular surface.  
   *  Flush various caches.  
   *  Write-back the caches.  
   *  Ask the pre-fetch parser (PFP) to wait for the Micro-Engine (ME) to complete the flush.  

Each tick on the timeline represents a surface sync event.   

#### Partial Flush  

A partial flush is a barrier that makes the dispatch of waves of a certain type block until all the work downstream from the VS, PS, or CS is done.   

Each tick on the timeline represents a vertex shader, pixel shader, or compute shader partial flush event.   

#### Cache Flush  

There are multiple caches on the GPU. A cache flush event happens when a flush or a flush/invalidate of a cache is completed.   

Each tick on the timeline represents any flush/invalidate event.

<a id="IDTIMELINEIDLESE"></a>

## Idle Shader Engines

Indicates on the timeline when the shader engine is idle.

We want to minimize keeping the shader engine idle and hence for better performance, we can look at optimizing its utilization.

## See also

[Analyzing GPU performance](../features\graphics\overviews\presentations\xdd2024/gpu-performance-tips-and-tricks.md)

[PIX](./pix-gpu-resources.md)



