---
author: jobrow
title: "PIX GPU Trace Capture UI"
description: "PIX GPU Trace Capture UI."
kindex:
- PIX, GPU Trace UI
- PIX GPU Trace UI
- GPU Trace UI (PIX)
ms.author: jobrow
ms.topic: article
edited: '08/15/2022'
permissioned-type: private
ms.date: 08/15/2022
---

# PIX GPU Trace UI

The GPU Trace UI is primarily centered around the Timeline view, which contains timelines for [GPU Work](#PixGpuTraceUiGpuWork), [GPU Contexts](#PixGpuTraceUiGpuContexts), [GPU Occupancy](#PixGpuTraceUiGpuOccupancy), and [GPU Counters](#PixGpuTraceUiGpuCounters).

![GPU Trace UI](pix_gpu_trace_ui.png)
&nbsp;

<a id="PixGpuTraceUiGpuWork"></a>
## GPU Work

![GPU Work](pix_gpu_trace_ui_gpu_work.png)
&nbsp;

The GPU Work timeline shows all work that was captured on graphics and compute pipes. You can select a GPU work PIX event to view the timing details in the Element Details view. Selecting a GPU work event will also highlight all the associated waves in the [GPU Occupancy](#PixGpuTraceUiGpuOccupancy) lane.

There are additional options for displaying these events in the lane settings, such as collapsing or expanding the GPU work items so that they either display as a single pipelined timeline or expanded to show the full duration of each event. The lane settings can be accessed by clicking the gear icon next to the lane name.

<a id="PixGpuTraceUiGpuContexts"></a>
## GPU Contexts

![GPU Contexts](pix_gpu_trace_ui_sqtt_graphics_contexts.png)
&nbsp;

The GPU Contexts timeline can help you identify areas of high context usage that can potentially lead to stalls. See the [Context Roll overview](pix-gpu-trace-overview.md#PixGpuTraceSqttContextRolls) for more information about context rolls.

<a id="PixGpuTraceUiGpuOccupancy"></a>
## GPU Occupancy

![GPU Occupancy](pix_gpu_trace_ui_sqtt_hw_stage.png)
&nbsp;

The GPU Occupancy timeline displays wave occupancy across a Shader Engine (SE) and can help you identify areas of low utilization. See the [SQTT overview](pix-gpu-trace-overview.md#PixGpuTraceSqtt) for more information about occupancy.

Quick tips:
- Click on the names of the hardware blocks to expand or collapse the hierarchy within the SE.
- Click on a GPU work item to highlight all of its waves.
- Click on the timeline to select a wave (or batch of waves) to highlight all waves from the corresponding GPU work.
- Mouse over the timeline for details about the waves at a specific point in time.

![GPU Occupancy](pix_gpu_trace_ui_sqtt_select.png)
&nbsp;

There are multiple coloring options for the GPU Occupancy timeline.

<a id="PixGpuTraceUiHwStageColorMode"></a>
### **Hardware Stage** ###

This option, pictured above, colors waves by the hardware(HW) stage of each wave. This mode provides an understanding of how the hardware is executing your shader.

The possible hardware stages that waves can be run on Xbox Series X&#124;S are:

- VS (Vertex Shader)
- PS (Pixel Shader)
- ES (Export Shader)
- GS (Geometry Shader)
- LS (Local Shader)
- HS (Hull Shader)
- CS (Compute Shader)


**Next Generation Geometry (NGG) Pipeline**

- Mesh Shader (MS) runs GS waves, so you will see API MS waves colored as HW GS waves in this mode.
- NGG VS runs HW GS waves.

**Legacy Pipeline - Combined Stages**

ES and LS waves are never run as independent HW stages on Xbox Series X&#124;S.
- ES waves are always run as a combined ES-GS stage and are launched as HW GS waves.
- LS waves are always run as a combined LS-HS stage and are launched as HW HS waves.

### **API Stage** ###

![GPU Occupancy](pix_gpu_trace_ui_sqtt_api_stage.png)

This option colors waves by the API stage that produced them. The following list shows possible API stages that waves can be attributed to:

- VS (Vertex Shader)
- PS (Pixel Shader)
- GS (Geometry Shader)
- HS (Hull Shader)
- DS (Domain Shader)
- MS (Mesh Shader)
- AS (Amplification Shader)
- Passthrough
- CS (Compute Shader)

Due to how combined stages work on Xbox Series X&#124;S as mentioned in the [Hardware Stage](#PixGpuTraceUiHwStageColorMode) section, API stages for combined ES-GS and LS-HS stages are reported using the API stage for the HW GS and HW HS stage respectively.

### **GPU Work** ###

![GPU Work](pix_gpu_trace_ui_sqtt_gpu_work.png)
&nbsp;

This option colors waves by the GPU work that produced them. It cycles through a list of colors and applies a new color to each successive GPU work. This option provides an understanding of how your waves relate to the work that generated them.

### **Wave Mode** ###

![GPU Occupancy](pix_gpu_trace_ui_sqtt_wave_mode.png)

This option colors waves by the wave mode of the shader that produced them. The Xbox Series X&#124;S GPU supports Wave32 and Wave64. This option provides and understanding of which waves are running in which wave mode.

### **Active Threads** ###

![GPU Occupancy](pix_gpu_trace_ui_sqtt_active_threads.png)

This option colors waves by the number of active threads when the wave was launched. Note that the number of active threads can change as the exec mask changes throughout the course of shader execution and this option only shows the number of active threads when the wave is launched. This option provides an understanding of thread utilization for your shader workloads.

<a id="PixGpuTraceUiGpuCounters"></a>
## GPU Counters

![GPU Counters](pix_gpu_trace_ui_spm_multiple_counters.png)
&nbsp;

A timeline graph will be created for each counter that was selected to be captured. Double click on a counter graph to expand it and double click it again to collapse it. When a counter graph is expanded you can see the min/max range of the counter in the graph's sidebar.

During capture, the hardware counters are accumulated over the timespan of each sample and then reset for the next sample, which means that the raw values are a function of the [Counter Rate](pix-gpu-trace-capture.md#PixGpuTraceCaptureOptions) setting. The lower the counter rate, the higher the raw values will be for each sample because more time has passed since the previous sample, and vice versa. To compensate for this, the counters can be normalized to the *rate* of events. Click on the gear icon next to a counter name to select the normalization mode for an individual graph, or right click on any GPU Counter graph for options to set the normalization mode for all GPU Counter graphs.

Quick tips:
- Hover over the info icon next to a counter name to see the description of the counter and its hardware block.
- Click the gear icon next to a counter name to configure settings for an individual graph.
- Click the + icon next to a counter name to add additional counters to a graph. This gives the option to add any captured counters into a single graph. When multiple counters are graphed together they share the same min/max range.
- Mouse over a graph to see the value at a specific point in time.
- Select a time range (click + drag) and mouse over it to view the average value of the counter(s) across the time range.

## See also

 [GPU Trace Capture](../tools\tools-console\pix/pix.md)

 [Analyzing GPU performance](../gpu/gpu-performance.md)

 [PIX](../gpu/pix-gpu-resources.md)


