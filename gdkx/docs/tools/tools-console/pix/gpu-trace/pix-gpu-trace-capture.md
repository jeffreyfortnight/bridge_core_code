---
author: jobrow
title: "PIX GPU Trace Captures"
description: "You can capture GPU data by using the PIX GPU Trace Capture features."
kindex:
- PIX, GPU Trace Capture
- PIX GPU Trace Capture
- GPU Trace Capture (PIX)
ms.author: jobrow
ms.topic: article
edited: '08/15/2022'
permissioned-type: private
ms.date: 08/15/2022
---

# PIX GPU Trace Captures

GPU Trace Captures are lightweight captures of GPU profiling data that are available on Xbox Series consoles. You can create a GPU Trace capture [via the PIX UI](#PixUiGpuTraceCapture). Programmatic capture support will be included in a future update. 

GPU Trace Captures are saved with the *.xpix* file extension.


<a id="PixUiGpuTraceCapture"></a>
## PIX UI GPU Trace Capture

> [!NOTE]
> Some features require building your title with a newer GDK. Shader hash correlation requires that PSOs be created and serialized with the October 2022 GDK or newer.

Use PIX to take a GPU Trace capture. To get started, make sure you have a title running with an instrumented driver and are connected to the Development Kit. The PIX UI should look something like the following figure.

![PIX UI](pix_gpu_fullscreen.png)
&nbsp;

### **Capture UI**

The controls for taking a GPU Trace capture are in the upper part of the "Xbox Connection" view, which is docked to the upper left side of the window by default. Select the Options drop-down menu as shown in the following figure. The keyboard shortcut to expand or collapse the GPU Trace Capture options is Ctrl+Shift+G.

![Options for GPU Trace Capture](pix_gpu_trace_options.png)
&nbsp;

<a id="PixGpuTraceCaptureOptions"></a>
### **Capture Options**

The following options are available for GPU Trace captures:

   *  Capture duration: This option controls the length of the capture. The capture duration is proportional to the amount of data collected. A shorter duration will take less time to process and open the capture.
   *  Counter rate: If counters are selected, this option controls the frequency of sampling. The counter rate and number of counters selected are proportional to the amount of data collected. Sampling less frequently will take less time to process and open the capture.
   *  Capture occupancy: This option will collect SQTT (Shader seQuencer Thread Trace) data for the GPU Occupancy and GPU Contexts timelines.
   *  GPU counters: There are counters from many GPU blocks that can be sampled. Each GPU block has a maximum number of counters that can be collected at once, which is indicated next to the GPU block name. You can use the pre-defined Counter Sets to select counters for some common scenarios, as well as define your own counter sets to save and re-use. If you create counter sets that you find useful and want to make them available to others, feel free to reach out to the PIX team via the feedback button in PIX and the team will consider adding to the pre-defined counter sets.

After specifying options, select the capture button to take the GPU Trace Capture. The keyboard shortcut to take a GPU Trace capture is Ctrl+G. A new capture tab will get opened next to the devkit tab. You can save the capture by selecting **Home** > **Save**. (The keyboard shortcut is Ctrl+S.)

## What's next

Now that you know how to take a GPU Trace Capture, let's delve further into to analyze the capture by looking at the [GPU Trace Overview](pix-gpu-trace-overview.md) or [GPU Trace UI](../tools\tools-console\pix/pix.md).

## See also

 [Analyzing GPU performance](../gpu/gpu-performance.md)

 [PIX](../gpu/pix-gpu-resources.md)


