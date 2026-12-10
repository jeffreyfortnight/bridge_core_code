---
author: aablackm
title: "PIX Shader Trace (Xbox One)"
description: "Describes how to analyze the shader assembler instructions to determine performance bottlenecks. A good understanding of the Sea Islands Series Instruction Set Architecture from Advanced Micro Devices, Inc., is required."
kindex:
- PIX Shader Instruction Trace
- PIX, Shader Instruction Trace
- Shader Instruction Trace, PIX
ms.topic: article
edited: 00/00/0000
ms.date: '08/01/2022'
permissioned-type: private
---

# PIX Shader Trace (Xbox One)

This topic describes how to analyze the shader assembler instructions to determine performance bottlenecks. A good understanding of the [Sea Islands Instruction Set Architecture from Advanced Micro Devices, Inc.,](https://developer.amd.com/wordpress/media/2013/07/AMD_Sea_Islands_Instruction_Set_Architecture1.pdf) is required.
<a id="ID4EX"></a>


## Shader cores and instructions  


Shader instruction loads can be measured at a macro level by GPU counters, but a micro-level picture requires tracing individual waves as they execute one instruction at a time. For instance, GPU counters might show many waves spending time in stalls, yet a trace might reveal that these stalls are entirely hidden by other waves that are doing useful work.   


For detailed information on the VMEM instructions, see the How do VMEM Instructions Work? [(Xbox Developer Downloads->Xbox One->All Xbox One XDK CHMs)](https://aka.ms/gdkdl) white paper.


For background information on shader cores, see the [Xbox One GPU Shader Cores](https://aka.ms/xgddl) white paper.   

<a id="ID4EMB"></a>



## Using the Shader Instruction Trace  


The Shader Instruction Trace feature isn't shown in the default PIX layout. To view this feature, click **Views** on the top-right side. Next, click and drag **Shader Instruction Trace** under GPU Captures (as shown in the following figure) and drop it in the layout as you need to.

![PIX GPU open views](pix_gpu_open_views.png)


The following figure shows the new tab with Shader Instruction Trace.   

![PIX GPU Shader Instruction Trace](pix_gpu_shader_instruction_trace.png)

The trace has two parts. On the left side, each bar shows a wave. The color of the wave indicates the shader stage (VS = green, PS = blue, CS = teal, GS = red). For a full color list, see the **Timeline** view. The horizontal scale shows time as clock ticks. The vertical scale lists the different Single Instruction Multiple Data units (SIMDs) of each compute unit. Filled bars represent draw calls selected in the Events list. Outlined bars represent neighboring draw calls. White hash marks indicate clocks when instructions were issued.   


Use the following controls to examine the wave data.  

   *  Pan in the view by using a right-click of the mouse and drag.  
   *  Zoom into the timeline by using Ctrl+the wheel button.  
   *  Scroll the view by using the wheel button (without Ctrl).  



When examining the GPU instructions and statistics on the right, look for the most expensive instructions. Values above 100 percent mean that the shader is looping. For all classes of instructions, Stall cost is important. For some, Issue cost is important. In the previous figure, an Issue gap of 108 means that the shader wave was idle for this number of clock cycles. This delay could be a performance issue that needs to be fixed, it could be unavoidable, or it could be hidden by other waves that are executing.   


In the previous figure, the image_sample instruction (a texture fetch) has a stall, and this is where memory latency is seen. The fetch is stalled while getting access to the Texture Addressing (TA), so the s_waitcnt cost is all memory latency.   


The Offset column gives the offset in bytes from the base of the shader. This can be useful in matching binaries back to the trace or figuring out if stalls coincide with cache line boundaries.   


There are some limitations to the Shader Instruction Trace view&mdash;the instruction-level trace only works for the compute units CU0/SE0 and CU0/SE1 (due to hardware restrictions). This can mean that some draw calls don't appear in the view if they didn't use these CUs.  

<a id="ID4ELD"></a>


## See also  
[Using PIX with shaders](../tools\tools-console\pix/pix.md)

[PIX](./pix-gpu-resources.md)



