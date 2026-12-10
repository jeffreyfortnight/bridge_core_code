---
author: M-Stahl
title: "PIX counters"
description: "You can analyze, sort, filter, and graph PIX software counters and hardware counters."
kindex:
- PIX, Counters
- PIX Counters
- Counters (PIX)
- Hardware Counters (PIX)
- Software Counters (PIX)
- PIX, Hardware Counters
- PIX, Software Counters
ms.topic: article
edited: 01/10/2020
ms.date: '08/01/2022'
permissioned-type: private
---

# PIX counters

> [!NOTE]
> Disclaimer: This topic isn't up to date with the Microsoft Game Development Kit (GDK). This topic will be updated in a future release.

You can analyze, sort, filter, and graph PIX software counters and hardware counters.

* [Software counters](#ID4EZ)  
* [Hardware counters](#ID4EPB)  


<a id="ID4EZ"></a>

## Software counters  


To add software counters into a title, use the [PIXReportCounter](../reference\tools\pix3\functions/pixreportcounter.md) method. This method takes as parameters a name/value pair, where the name is a string that you define, and the value is a float. The value would typically be a duration, count, percentage, or similar value. Typically, values display more prominently if they're in the range 0 to 100, so consider mapping any larger or smaller values to this range as shown in the following example.   

```cpp
PIXReportCounter(L"MyCounterName", MyValue);  
```


Software counters appear dynamically in the **Counters** view, and can be selected and added to the graph in the **Console** view.   

<a id="ID4EPB"></a>



## Hardware counters  


There are many hundreds of hardware counters (listed in [PIX table of hardware counters](../tools\tools-console\pix/pix.md)). For a brief description of a single counter, click the name of the counter in the **Column Selector** list. A description appears at the bottom of the list.   

Hardware counters are not supported for some ExecuteIndirect child draw/dispatch cases on some platforms, for more information see [PIX ExecuteIndirect Analysis Support](../tools\tools-console\pix/pix.md)

   *  [Adding hardware counters to the Events list](#ID4EMC)  
   *  [Sorting and filtering](#ID4EKCAC)  
   *  [Counter graphing](#ID4EKDAC)  


<a id="ID4EMC"></a>



### Adding hardware counters to the Events list  


To add a column that contains the output from a hardware counter to the **Events** table, select the **Counters** tab and select one or more of the hardware counters from the long list.   


| Counter Set| Description|
| --- | --- |
| Bottlenecks| Bottlenecks and stalls.|
| Vertex related| Vertices, primitives, culling, and clipping.|
| Texture related| Texture unit and UAVs.|
| Shader related| Shader performance and statistics.|
| Pixels related| Color, Depth and Stencil, Pixels, Samples, and Quads.|
| CP| Command Processor. Reads and executes command buffer packets.|
| CB| Color Block. Handles color writes, blending, multisample antialiasing (MSAA), and color compression.|
| DB| Depth Block. Handles depth/stencil tests and depth/stencil compression.|
| GRBM| Graphics Register Bus Manager.|
| SU| Triangle Setup. Handles primitive assembly, clipping, and culling.|
| SC| Scan Converter. Handles breaking of the triangles into tiles/quads and Hi-Z tests.|
| SX| Shader Export. Handles shader output of depth, color, vertex position, and attributes.|
| SQ| Sequencer. Handles shader instructions execution.|
| TA| Texture Addressing Block. Generates read and write requests for the L1 cache.|
| TD| Texture Data Block. Returns data from L1 cache to the shader pipes.|
| TCP| L1 cache (Texture Cache per Pipe). Handles all texture and buffer reads and writes for shader pipes.|
| TCC| L2 cache (Texture Cache per Channel). Handles all non-CB/DB reads, writes, and atomics for the GPU.|
| TCA| L2 cache (Texture Cache Arbiter).|
| GDS| Global Data Share.|
| VGT| Vertex Geometry Tesselator. This is the main block that's responsible for supporting all draw packets.|
| IA| Input Assembler. Receives work groups and breaks them up into prim groups for the VGT. Fetches indices from memory.|
| MC_HV_MCB_L1TLB| HV MCB Level 1 Translation Lookaside Buffer.|
| MC_HV_MCD_L1TLB| HV MCD Level 1 Translation Lookaside Buffer.|
| MC_MCB_L1TLB| MCB Level 1 Translation Lookaside Buffer.|
| MC_MCD_L1TLB| MCD Level 1 Translation Lookaside Buffer.|
| MC_HV_L2TLB| Level 2 Translation Lookaside Buffer.|
| MC_L2TLB| Memory Controller Level 2 Translation Lookaside Buffer.|
| MC_ARB| Memory Controller Arbiter. Handles arbitration to Frame Buffer memory.|
| MC_CITF| Memory Controller Client Interface. Routes transactions from the high bandwidth clients CB, DB, and TC to their channel-mapped channels.|
| MC_HUB| Memory Controller Hub. This routes transactions from the low bandwidth clients and also routes traffic to system memory or remote onchip or offchip memory channels.|





**Figure 1.  Some hardware counters from a frame of the Simple Ray Tracing sample.**  
![Some hardware counters from a frame of the Simple Ray Tracing sample.](pix_gpu_counters.png)   


To change the order of columns in the **Events** window, drag the names to a new location. To delete a column, either deselect it in the **Counters** window, or drag its name away from its column and drop it.   




**Figure 2.  Dragging and deleting a column.**  
![Dragging and deleting a column.](pix_gpu_counterdelete.png)   

<a id="ID4EKCAC"></a>



### Sorting and filtering  


The **Event** table can be sorted by clicking the column header. For a numerical column, the sorting switches between ascending and descending order. For the **Name** column, the sorting rotates through ascending alphabetical, descending alphabetical, and the original event order.   


In the **Filter** drop-down list shown in Figure 5, there are three options to control the list of displayed counters.   

   1. **(all)**: Display all the hardware counters.   
   1. **(selected)**: Display only those counters that have currently been selected.   
   1. **Text**: Enter some text, and only those counters with matching text are displayed.  


<a id="ID4EKDAC"></a>



### Counter graphing  


To graph a counter over time, right-click the column header and click **Add to Graph**. A graph of counts against the timeline appears. Up to four counters can be added to the graph. To remove a counter from the graph, right-click the column header and select **Remove from Graph**.   


**Figure 3.  A graph of the number of vertices received (red), against the number of culled primitives (blue).**  
![A graph of the number of vertices received that are red, against the number of culled primitives that are blue.](pix_gpu_countergraph.png)   

**Figure 4.   Right-click the top of the graph to enable a range of zoom options. Zoom to All is the default view.**   
![Right-click the top of the graph to enable a range of zoom options. Zoom to All is the default view.](pix_gpu_graphzoom.png)   

**Figure 5.  Use the custom menu to import and export counter sets. Use the filter to limit the counters that are listed.**  
![Use the custom menu to import and export counter sets. Use the filter to limit the counters that are listed.](pix_gpu_counters2.png)    

For more information, see the Profiling memory traffic in PIX section in Xbox One GPU Memory Access [(Xbox Developer Downloads->Xbox One->All Xbox One XDK CHMs)](https://aka.ms/gdkdl).   

<a id="ID4EOEAC"></a>



## See also  

[Analyzing title performance](../tools\tools-console\pix/analyzing-system-performance.md)

[PIX](./pix-gpu-resources.md)

[PIX ExecuteIndirect Analysis Support](../tools\tools-console\pix/pix.md)



