---
author: stevenjpr
title: "Analyzing memory usage and performance in Timing Captures"
description: "Describes how to analyze a title's memory usage and performance by using PIX Timing Captures"
ms.assetid: 2cf2d765-2836-5051-89d1-2689c317e3e4
kindex:
- finding memory leaks
- Timing Captures
- PIXRecordMemoryAllocationEvent
- PIXRecordMemoryFreeEvent
- Memory Allocation Captures (PIX)
- memory access samples
ms.author: stevenpr
ms.topic: article
edited: 01/20/2021
ms.date: '08/01/2022'
permissioned-type: private
---

# Analyzing memory usage and performance in Timing Captures

[PIX Timing Captures](./new-timing-captures.md) include options to record information on memory allocation, accesses and freeing that occurs while the capture is running. This memory data is used to:

* Compute a set of memory-related counters that can be graphed in the Metrics view.
* Build an allocation stack tree in the Range Details view.
* Display a graph of title memory used in the Timeline view.
* Display the list of all memory allocations by data type.
* Construct a map of all memory allocated and accessed.  The memory map and associated data filters and analysis features are displayed in the Memory layout.

The combination of the memory counters, the allocation tree, the Title Memory Used lane, the memory accesses and the type allocation list, can help you analyze your title's memory usage and find memory leaks. Typical usage patterns include:

* Examine the counters in the **Metrics** view to find periods of time when something unexpected is occurring, and then use the context menu of the **Metrics** view to go to a period in the **Timeline** view to view the allocation stack tree.
* Select points in the **Title Memory Used** lane and compare the breakdown of title memory at those points in time with the breakdown at the beginning of the capture to understand how the use of title memory changes over time.
* Examine the amount of padding in various data structures, looking for opportunities to remove uncessessary padding, thereby reducing the size of the type.
* Use the Memory layout to find memory that was allocated, but then never accessed.  Finding such allocations can help reduce overall memory footprint.

Timing Captures also include an option to collect page fault events.  These events can help you see when a portion of a memory mapped has been paged to disk, for example.

## Collecting memory allocation and page fault data

The Timing Capture options pane contains check boxes that you can use to select whether to collect memory data for calls to `VirtualAlloc`, `HeapAlloc`, `XMemAlloc`, and any custom allocators that  are defined in your title (figure 1).  Page fault events can also be collected.

**Figure 1.   Options for collecting memory allocation data.**  

![Screenshot that shows options for collecting memory allocation data in Timing Captures](pix-timing-capture-memory-options.png)

Collecting data on calls to `VirtualAlloc` also collects data on the usage of the kernel pool. To see the **Title Memory Used** lane in the **Timeline** view, you must select the **VirtualAlloc** check box.

To collect memory allocation data, select the allocators you want to track, and then start the capture.

## Collecting memory access samples

PIX identifies memory accesses based on samples.  Each time a CPU sample is collected, PIX also records the values of the system's registers.  These register values, along with the title's pdbs and executables, are used to find CPU instructions that result in memory accesses.  Because the accesses are identified using sampling, longer captures with higher sampling rates will provide a more complete picture of a title's memory access patterns than shorter captures taken with a lower sampling rate.

> [!NOTE]
> Before collecting memory access samples, add the paths to both the title's pdbs and executables to the [symbol path settings](./pix.md).

Choose a sampling rate, then check the **Sample Memory Accesses** checkbox before starting a capture.  Use the [Memory layout](#memory_layout) to analyze the samples.

![Screenshot that shows the option for collecting memory access samplesin Timing Captures](pix-timing-capture-access-sample-options.png)


<a id="range_details_metrics_view"></a>

## Memory counters in the Metrics view

When one or more of the memory collection options are enabled, PIX gathers and computes several memory-related counters and adds them to the Metrics view. Three sets of counters are computed.

* Event Rate
* Memory Usage
* Unfreed allocations

In each set, each allocator has its own counter. You can find the counters in the CPU Memory section of the Selector panel of the Metrics view (figure 2).

**Figure 2.   Computed CPU memory counters.**  

![Screenshot that shows the computed CPU memory counters in the Selector panel](pix-timing-capture-memory-computed_counters.png)

The Event Rate counters show the rate of memory allocations over the duration of the capture for each allocator. For example, figure 3 shows four periods during which the CustomAlloc 100 allocator makes bursts of memory allocations.

**Figure 3.   Graphing an event-rate counter.**  

![Screenshot that shows the activity of event-rate counter CustomAlloc 100 in the Metrics view](pix-timing-capture-memory-event-rate.png)

The Memory Usage counters show the amount of memory used over the duration of the capture for each allocator. For example, figure 4 shows a steady stair-step pattern of growth for allocations that are made by using `VirtualAlloc`.

**Figure 4.   Graphing a memory-usage counter.**  

![Screenshot that shows the value of memory-usage counter VirtualAlloc over time in the Metrics view](pix-timing-capture-memory-usage.png)

The Unfreed Allocations counter displays the number of unfreed allocations in the capture, shown by the time at which each allocation occurred. For example, figure 5 shows several periods during which allocations were made but were not freed before the end of the capture.

**Figure 5.   Graphing an unfreed-allocations counter.**  

![Screenshot that shows unfreed allocations over time in the Metrics view](pix-timing-capture-unfreed_allocations.png)

After you use the **Metrics** view to identify a period of time that might be interesting from a memory perspective, use the context menu to go to that period in the **Timeline** view. In figure 6, a period in which unfreed allocations occurred is selected in the **Metrics** view and then synchronized with the **Timeline** view.

**Figure 6.   Viewing the same period in Metrics and Timeline views to assist memory analysis.**  

![Overlapping screenshots that show the same period in both the Metrics view and the Timeline view integration for memory analysis](pix-timing-capture-memory-metrics-timeline.png)

When you use the **Timeline** view, you can see the allocation tree in the **Range Details** view. In figure 6, **Range Details** shows a non-zero unfreed size for `VirtualAlloc` as expected. Expand the [Allocation Stack Tree](#range_details_memory) to find the call stacks that are responsible for the unfreed memory.

In addition to the Event Rate, Memory Usage, and Unfreed Allocations counters, the Metrics view also includes all memory-related counters that are available in [System Monitor](./pix.md). You can find these counters in the Title Memory section of the Selector panel (figure 7).

**Figure 7.   System Monitor memory counters in the Metrics view.**  

![Screenshot that shows System Monitor memory counters in the Selector panel of the Metrics view](pix-timing-capture-memory-metrics-sysmon-counters.png)

<a id="range_details_memory"></a>

## Analyzing memory allocations in the Range Details view

When collecting memory data, PIX records the call stack for each memory allocation and freeing. PIX then aggregates the call stacks into an overall allocation tree. To view the tree, select a range of time in the **Timeline** view. In the **Items to Show** drop-down menu, select **Allocation Stack Tree**(figure 8). The allocation tree displayed in **Range Details** includes all allocations that occurred in the selected time range.

**Figure 8.   The Allocation Stack Tree option in the Range Details view.**  

![Screenshot that shows the location of the Allocation Stack Tree option in the Items to Show drop-down menu in the Range Details view](pix-timing-capture-memory-items-to-show.png)

The stacks displayed in Range Details are grouped first by allocator: `VirtualAlloc`, Kernel Pool, `HeapAlloc`, `XMemAlloc`, and Title Allocators. This grouping keeps allocations and freeings made with, for example, `HeapAlloc` separate from those made using `XMemAlloc`. Use the **Selector** panel on the left side of the view to specify which allocators should be displayed in the tree.  

A second-level grouping in the tree helps further categorize memory based on criteria for each type of allocator.

* `VirtualAlloc` allocations are grouped by title and tooling to indicate the partition that the allocation was made in.
* Kernel Pool allocations are grouped by pool tag. These tags are defined in the file *pooltag.txt*, which is installed as part of the debugging components of the [Windows 10 SDK](https://aka.ms/windowssdk). After installing the SDK, you can find *pooltag.txt* in *C:\Program Files (x86)\Windows Kits\10\Debuggers\x64\triage* on your development PC.
* `HeapAlloc` allocations are grouped by heap handle so that you can analyze memory usage on a per-heap basis.
* `XMemAlloc` allocations are grouped by memory type.
* Title Allocators are grouped by Allocator ID, where the ID is the value of the `allocatorID` parameter that was passed to [PIXRecordMemoryAllocationEvent](../../../reference/tools/pix3/functions/pixrecordmemoryallocationevent.md).

Figure 9 shows the organization of the allocation stack tree.

**Figure 9.   The allocation stack tree in the Range Details view.**  

![Screenshot that shows the allocation stack tree in the Range Details view, with each top-level allocator group expanded to show the second level](pix-timing-capture-memory-range-details.png)

The Range Details view includes columns for Unfreed Size, Allocated Size, and Allocation Count. A non-zero value in the Unfreed Size column indicates that allocations were made in the selected time range and weren't freed by the time the capture ended.

Expanding the tree displays the aggregated stacks for all allocations attributed to that allocator for the selected time range. The values for the Unfreed Size, Allocated Size, and Allocation Count columns are always relative to the currently selected node in the tree. Figure 10 shows that the function `LeakMemorySometimes` made 316 memory allocations, and that 3,481,272,320 bytes from those allocations weren't freed by the end of the capture.

**Figure 10.   Expanding part of the allocation stack tree.**  

![Screenshot that shows the allocation stack tree, with part of the VirtualAlloc group expanded six levels deep](pix-timing-capture-memory-allocation-tree.png)

Furthermore, the stack tree indicates that `LeakMemorySometimes` was called as part of two distinct call stacks. The first call stack goes through the `Process` function, and the second call stack goes through `UpdateEnemyPositions`. The Unfreed Size column for those two functions indicates that all of the unfreed memory came from the first call stack, the one that includes `Process`.

Selecting a function in the Range Details view populates the Element Details view with additional information about the memory allocated and freed by that function.  The Source Analysis tab displays a source code listing that shows which lines within the function allocated memory (Figure 11).

**Figure 11. The Element Details view for a selected function.** 

![Screenshot that shows the Element Details view for a selected function](pix-timing-capture-memory-source-analysis.png)

By default, PIX uses the source file paths stored in your title's PDBs to locate the matching source file.  If that file can't be found, the source analysis view will contain text stating:

*Could not find "filename".cpp with a matching checksum*

Use the **Source Paths** control in either the **Display Options** panel or the main **Settings** page to specify one or more directories that PIX should search for source files if they can't be found at the default location.  The **Display Options** panel also allows you to customize the source view to show raw values rather than percentages, and to select whether to display the data as *Allocated Size*, *Allocation Counts* or *Unfreed Size*.

**Figure 12. The display options for source code viewing** 

![Screenshot that shows the display options for source code viewing](pix-timing-capture-memory-source-analysis-display-options.png)


The Range Details view includes a filter bar that you can use to limit the contents of the view to stacks that contain a specific string. In addition to string searching, the filter bar also includes a !Freed button (figure 13) that limits the view to call stacks that have a non-zero value for Unfreed Size.

**Figure 13.   The !Freed button in the filter bar.**  

![Screenshot that shows the location of the !Freed button in the filter bar of the allocation stack tree in the Range Details view](pix-timing-capture-memory-filter-bar.png)

By using the Display Options pane on the right side of the view, you can customize some aspects of how the Range Details view displays the allocation stack tree. You can select the columns to display, and you can invert the tree so that the callee appears at the top of the stack instead of at the bottom.

**Figure 14.   Display options for the allocation stack tree.**  

![Screenshot that shows the Display Options pane for the allocation stack tree](pix-timing-capture-memory-display-options.png)

You can also use the Range Details view to look at a flat list of all allocations made by using `VirtualAlloc`. In the **Items to Show** drop-down menu, select **Virtual Memory Allocations** to view the allocation list (figure 15). By default, the list is sorted by time and includes columns such as **Size**, **Unfreed Size**, and **Flags**.

**Figure 15.   Viewing virtual memory allocations.**  

![Screenshot that shows a list of virtual memory allocations in the Range Details view; in the list, a call to VirtualAlloc is selected, with details shown in the Element Details view](pix-timing-capture-memory-flat-list.png)

## Viewing page faults in the Timeline

Page fault events are drawn as vertical yellow lines in the thread and cores lanes of the **Timeline**.

Selecting a page fault event populates the **Element Details** view with additional information about the event, including the type of page fault and the callstack that caused the event to occur (figure 16).

![Screenshot that shows a page fault in the thread and core lanes](pix-timing-capture-memory-page-fault.png)

Page fault events are shown in the **Timeline** so they can be correlated with stalls that occur in the game.  Demand-zero page faults are particularly expensive in that they may result in a page being zero'd before it can be used.  This scenario occurs when page sizes of 4K are allocated using [XMemVirtualAlloc](../../../reference/system/xmem/functions/xmemvirtualalloc.md)

## Viewing memory usage reports by using the Title Memory Used graph

If you select the option to collect data on `VirtualAlloc` calls before you start a capture, PIX creates a lane named Title Memory Used that contains a graph of the amount of title memory in use at various sampling points during the capture. When first created, the Title Memory Used lane might appear at the bottom of the capture. You can use the [Lane Configuration panel](new-timing-captures.md#lane_config) to pin the lane or drag it up.

The y-axis for the Title Memory Used lane ranges from zero to the amount of title memory that's available on the console. Hover over any point in the lane to show the amount of title memory in use at that point. Figure 17 shows the **Title Memory Used** lane with a tooltip showing that approximately 1 minute into the capture 4.3 GB of title memory is in use. In this case, the amount of title memory used grows consistently until it levels off at the maximum near the end of the capture.

**Figure 17.   The Title Memory Used lane in the Timeline view.**  

![Screenshot that shows the Title Memory Used lane in the Timeline view](pix-timing-capture-memory-title-memory-used-lane.png)

Select a single point in the graph to populate the **Element Details** view with a **Memory Usage Comparison** table. This table provides a breakdown of the title memory at the selected point, along with a comparison of how the amount and breakdown of title memory has changed since the beginning of the capture. Select two points in the graph to show the difference in the amount of allocated memory between the points.

The Memory Usage Comparison table displays the amount of title memory used in four categories  .

* **`VirtualAlloc` committed memory:** Memory allocated with calls to `VirtualAlloc` before the capture started aren't included in this total.
* **Image usage:** Memory used to store the binary images of your title is represented by this category.
* **Physical page allocations:** Allocations made before the capture started are included in this total.
* **Other:** The Other category includes title memory that's used to store memory used by page table entries, memory descriptor lists, and other small allocations. Allocations made before the capture started are included in this total.

> [!NOTE]
> In future releases, the Memory Usage Comparison table will be extended to provide a more detailed breakdown of the Other category.

Figure 18 shows that the amount of title memory in use has grown 2.3 GB between the two selected points.

**Figure 18.   The Memory Usage Comparison table.**  

![Screenshot that shows two points selected in the Timeline view and the Memory Usage Comparison table in the Element Details view displaying information about the two points and the differences in value](pix-timing-capture-memory-memory-report.png)

You can use the Title Memory Used lane, the Range Details view, and the Element Details view to further investigate unexpected increases in title memory usage. Select a range of time in the **Title Memory Used** lane to populate the **Range Details** view with all of the capture data for that time range. In the **Range Details** view, select **Virtual Memory Allocations** from **Items to Show** to populate the events table with a flat list of all virtual memory allocations and freeings. Select **Allocation Stack Tree** from **Items to Show** to populate the events table with a call stack view of all allocations made during the selected time range, including virtual memory allocations.

Select an allocation in the **Range Details** view to populate **Element Details** with details about the allocation, including its call stack. Figure 19 shows an allocation that wasn't freed, as indicated by the **Unfreed Size** column in **Range Details**.

**Figure 19.   Element Details view showing an unfreed allocation.**  

![Screenshot that shows a range of time selected in the Timeline View, a flat list of virtual memory allocations in the Range Details view, and information about an unfreed allocation in the Element Details view](pix-timing-capture-memory-timeline_range.png)

You can configure various aspects of how the Title Memory Used lane is displayed by using the [Lane Configuration panel](new-timing-captures.md#lane_config). In the **Options for** drop-down menu, select **Memory Usage Lanes** and customize the display settings (figure 20).

**Figure 20.   Configuring the Title Memory Used lane.**  

![Screenshot that shows the Lane Configuration panel opened over the Timeline view and showing options for Memory Usage Lanes](pix-timing-capture-memory-title-memory-lane-config.png)

## Analyzing memory allocations by data type

In addition to recording information about which functions and callstacks allocated memory, PIX also records information about the data types that were allocated.  View the list of allocated types by selecting *Type Allocations* from the **Items to show** dropdown in the **Range Details** view.  The list of allocations is partitioned by allocator, so types allocated by calls to **VirtualAlloc** are kept separate from types allocated by **HeapAlloc** or any custom allocators used by the title.

The list of allocations per data type can be used to see the number of allocations and the amount of memory allocated per data type.  Additionally, the data type list shows the amount of padding present in each type, along with the overall amount of memory taken up by the padding.  Knowledge of the amount of padding can be used to find opportunities to eliminate uncessessary padding, therebry shrinking the size of the data type and reducing the amount of memory used.

The following colums are provided in the **Range Details** view for each data type:

* **Allocation Count**. The number of times the type was allocated.
* **Size**. The size of the type itself.
* **Total Size**. The total amount of memory taken by all allocations of the type.  This amount is the **Size** multiplied by **Allocation Count**.
* **Exc. Padding**. The amount of padding in the type itself.
* **Total Exc. Padding**. The total amount of memory taken by padding for all allocations of the type.  This amount is the **Exc. Padding** multiplied by **Allocation Count**.
* **Name**. The name of the type.
* **Inc. Padding**. The amount of padding in the type itself, plus the padding in all nested types.
* **Total Inc. Padding**. The total amount of memory taken by padding for all allocations of the type, plus the allocations of nested types.  This amount is the **Inc. Padding** multiplied by **Allocation Count**.

**Figure 21. The list of data types in the Range Details view** 

![Screenshot that shows the memory allocations per data type in the Range Details view](pix-timing-capture-memory-type_allocations_list.png)

Memory sizes are shown in bytes by default.  Use the **Size Units** dropdown in the **Display Options** panel to change the size units.

Selecting a type in the **Range Details** view populates the **Element Details** view with information about the sizes of each field, including padding, for the type.  Details on the nested types can be seen by selecting the **+** next to the name of the nested type.  Figure 22 shows a type that contains 3 fields of padding, totaling 14 bytes.

**Figure 22.  The Element Details view for a data type**

![Screenshot showing the Element Details view for a selected data type](pix-timing-capture-memory-type_element_details.png)

<a id="memory_layout"></a>

## Analyzing memory accesses using the Memory layout

The Memory layout is used to analyze memory allocations, reads and writes collected when the **Sample Memory Accesses** checkbox is selected before starting a Timing Capture.  The primary user interface elements of the Memory layout are shown in the following figure and described in the subsequent bullets.

![Screenshot showing the features of the Memory layout](pix-timing-capture-memory-layout-overview.png)

* **Memory Usage graph.** A graph showing the amount of CPU Title memory and D3D API Object memory is use across the duration of the capture.
* **Controls to start analysis.** A set of user interface controls for starting memory analysis.
* **Progress indicator.** A progress bar that reports the stages of memory analysis.
* **Memory map.** A map of all memory allocations made during the selected time range.
* **Analysis filters.** The user interface controls used to filter the memory map based on a set of predefined criteria.
* **Control used to start animation.** A control to start the animation needed to view individual memory accesses.
* **Analysis panel.** Two tabs are provided on the analysis panel: **Summary Analysis** and **Allocation Details**.  The **Summary Analysis** tab provides a pivot table for analyzing the data based on a set of predefined criteria.  The following figure shows a summary of the data pivoted first by Allocation Thread and then by Designation.

![Screenshot showing the Summary Analysis pivot table in the Memory layout](pix-timing-capture-memory-layout-pivot-table.png)

When a block is selected in the memory map, the **Allocation Details** tab is populated with detailed about the selected memory allocation, including its address, size, page size, allocator and callstack.  A list of the access to the allocated memory, if any, are also provided.

![Screenshot showing the Allocation Details in the Memory layout](pix-timing-capture-memory-layout-allocation-details.png)


### Running memory analysis

The memory map is not populated when a capture is initially opened.  To populate the map, select a region of time in the **Memory Usage** graph, select a memory type from the **Memory Type** dropdown and click the **Analyze** button.

![Screenshot showing the controls used to start memory access analysis](pix-timing-capture-memory-layout-analysis-buttons.png)

The memory map is organized by memory address.  Each box in the map represents a memory allocation at a particular address.  The size of each box is relative to the size of the allocation.  The boxes in the memory map are colored based on the legend to the left of the map.  The following figure shows a memory map colored by memory type: CPU, GPU and Tooling.

Selecting an allocation populates the **Allocation Details** tab in the analysis panel with detailed information about that allocation, including its address, size, page size, allocator and callstack.

![Screenshot showing the the memory map on the memory layout](pix-timing-capture-memory-layout-map.png)

Selecting a different value from the **Color** dropdown changes the legend and the colors of the allocations in the memory map.  In the following figure, the memory map is colored by XMem tag

![Screenshot showing the the memory map with a different color scheme](pix-timing-capture-memory-layout-map-colors.png)

The allocations shown in the memory map can be filtered in various ways using the **Lifetime**, **Designation**, **Allocation Size**, **Access Sample Count** and **Alloc Page Size** dropdowns.  For example, the **Lifetime** dropdown can be used to filter the allocations that were made during the selected time, but were not freed by the end of the analysis window.  These allocations represent potential memory leaks.  Using the **Access Sample Count** filter to display only those allocations that were never accessed can help find memory that was allocated, but never used.

### Analyzing memory access samples

Detailed information about each memory access, including a link to the [Timeline](./new-timing-captures.md) at the point in time when the access occurred, along with its callstack, can be obtained by running a memory animation of the selected region of time.  Use the **Memory Animation** button to run the animation.  When running the animation, PIX processes each memory access in time-order fashion, highlighting the accesses in the map.  Memory reads are highlighted in one color, and memory writes are highlighted in another.  The following figure shows the memory map as an animation is running.

![Screenshot showing the memory map animation](pix-timing-capture-memory-layout-map-animation.png)

As memory accesses are analyzed, hyperlinks and callstacks for each allocation and access are populated in the panel to the right hand side of the map.  Clicking on a hyperlink navigates to the CPU sample in the [Timeline](./new-timing-captures.md) that resulted in the memory access.

![Screenshot showing the hyperlinks to the timeline for each memory access](pix-timing-capture-memory-layout-map-access-links.png)

### The Summary Analysis pivot table

The Summary Analysis tab contains a pivot table for use in analyzing the total amount of memory allocated in the selected region of time.  The amount of memory allocated can be pivoted by various criteria including XMem tag, the allocating thread, and callstack and PIX event trees.  In the following figure, the total amount of memory allocated is pivoted first by thread and then by the callstacks that allocated the memory.

![Screenshot showing the pivot table in the Summary Analysis tab](pix-timing-capture-memory-layout-summary-analysis-pivot-table.png)

An option is provided to condense stack frames when the summary table is pivoted by either **Allocation Stack Tree** or **Allocation PIX Event Stack**.  If a node in a stack tree has only one child, when condensed, that child node is removed and replaced with a visual indicator.  Condensing stack trees makes it faster to navigate portions of the tree that have only one child.  The amount of horizontal space is also optimized when stack trees are condensed.  To condense a stack, select the **Condense Frames** option from the settings icon in the view.

![Screenshot showing the option to condense stack frames in the Summary Analysis tab](pix-timing-capture-memory-layout-summary-analysis-pivot-table-condensed-frames.png)


## See also  

 [PIX](../tools\tools-console\pix\gpu/pix-gpu-resources.md)  
 [PIX custom memory allocators](./pix.md)  
 [Configuring memory for your title and dev kit](../../../features/console/memory/system-memory-tooling.md)  


