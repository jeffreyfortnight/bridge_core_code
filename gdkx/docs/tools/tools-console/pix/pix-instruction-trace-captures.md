---
author: aablackm
title: "Instruction Trace Captures"
description: "Describes how Instruction Trace Captures enable an instruction trace to be made of the next CPU instructions."
ms.assetid: c8e6d737-9373-22aa-8d17-5d1d2244c68d
kindex:
- Instruction Trace Captures
- PIX Instruction Trace Captures
- L1 cache
- L2 cache
- data cache
- instruction cache
- memory cache
- reads from write combined memory
- cross thread stack access
ms.author: stevenpr
ms.topic: article
edited: 10/21/2019
ms.date: '08/01/2022'
permissioned-type: private
---

# Instruction Trace Captures

*  [Overview](#itrace_overview)  
*  [Capture process](#itrace_take_capture)  
*  [Instruction trace layouts](#itrace_views)
   *  [Capture Summary](#itrace_summary_view)
   *  [Instruction Table](#itrace_instruction_table_view)
   *  [Source](#itrace_source_view)
   *  [Callgraph](#itrace_callgraph_view)
   *  [Memory Regions](#itrace_memory_regions_view)
   *  [Memory Region Details](#itrace_memory_region_details_view)
*  [Best practices and limitations](#itrace_limitations)  


<a id="itrace_overview"></a>

## Overview  

Instruction Trace Captures help you optimize your title's use of the console's memory and instruction caches.  PIX records data on each CPU instruction that was executed while the capture was running.  All memory load and store instructions are then analyzed using a cache simulation.  The results of the simulation are used to:

* Identify which functions caused the most cache misses, and loaded the most data into the caches.  The specific C++ source lines and assembly instructions that resulted in a cache miss are also identified.
* View statistics about the cache hits and misses for each CPU core and module.
* Visualize how efficiently each cache line is being used.  Instruction Trace captures show which bytes in a cache line were accessed, along with the code that accessed each byte.  Data structure information is also provided to help optimize your data layouts to make optimal use of the memory caches.

In addition to the memory cache analysis features, Instruction Trace captures also help you identify potential inefficiences or defects related to reading from write combined memory, or accessing the stack of a different thread.


<a id="itrace_take_capture"></a>

## Taking a capture

Instruction traces record data for a specified number of CPU instructions starting at the time the capture was initiated.  The number of instructions to capture is specified using the **Instructions per thread to capture** field on the **CPU Instruction Trace Options** pane before starting a capture.  Note that the number of instructions you specify will be captured for each thread running in the title's process.  PIX can also optionally record information about the data types that are accessed by each source line and assembly instruction.  Select the **Track Data Types** checkbox to add data type information to the capture.

After specifying a number of instructions, and the type tracking option, select the **Capture** button to start the capture.

![CPU Instruction Trace](pix_instruction_trace_tab.png)

<a id="itrace_views"></a>

## Instruction Trace Layouts

* [Summary](#itrace_summary_view). Provides a summary of how the title is interacting with the data and instruction caches in the console.
* [Instruction Table](#itrace_instruction_table_view).  Displays the CPU instructions that were executed for a given function.  Information on the data types that were accessed and which assembly instructions caused data cache misses is also provided.
* [Source](#itrace_source_view).  Displays the C++ source code for a given function.  Information on the data types that were accessed and which source lines caused data cache misses is also provided.
* [Callgraph](#itrace_callgraph_view).   Displays the callgraph for all functions that ran during the capture.  The view can be used to examine various statistics about each call including the number of cache misses, a breakdown by instruction type and so on.  A function butterfly view is also provided for navigating the callers and callees of a specified function.
* [Memory Regions](#itrace_memory_regions_view).  Provides details on the memory access patterns for a set of address ranges.
* [Memory Region Details](#itrace_memory_region_details_view).  Provides additional level of cache line analysis by displaying the C++ source lines and assembly instructions that are accessing memory in the currently selected region.

<a id="itrace_summary_view"></a>

### Capture Summary

Instruction Trace captures open to a summary layout that provides an analysis of how the title is interacting with the memory and instruction caches in the system. Warnings, such as reads from write combined memory, are also provided.

The *Execution Summary* section of the summary page displays some basic statistics about the capture, including a breakdown of instructions by type and the amount of data loaded and stored.

![Summary and basic capture statistics](pix_instruction_trace_summary.png)

The *Cache Statistics* section of the summary page displays statistics about the data and instruction caches in the console.  The number of cache hits, cache misses and the average number of times each cache line was read are provided.  These numbers can be used to get a general sense of how code running on one core behaves with respect to cache efficiency when compared with code running on another core.  For example, in the following picture, the L1-D data miss rate is relatively high on Core 0 when compared with Core 2 (3,127 vs. 30).  The cache statistics data also shows that the number of times a cache line was read after being loaded into the cache is relatively low for Core 0 when compared with Core 2 (~43 vs. ~3795).  A high number of data misses, coupled with a low number of average cache lines reads may indicate inefficient cache usage.

![Comparision of cache statisics across cores](pix_itrace_cache_statistics.png)

The instruction trace summary analysis includes a listing of the top functions that caused L1 and L2 misses.  L3 misses are also provided when the captures was taken against a Xbox Series X Dev Kit or Xbox Series S Test Kit. Clicking on the hyperlink next to a function in the list navigates to the [**Instruction Table**](#itrace_instruction_table_view) layout, which shows the set of assembly instructions that were executed when that function ran, along with annotations describing which instructions caused cache misses.  Right clicking on the hyperlink next to a function brings up a context menu that can be used to view to the source code for the function using either [**Source**](#itrace_source_view) layout or by opening the source file in Visual Studio.

![Cache line analysis](pix_cachelineanalysis.png)

The *Cache Line Statistics* section of the **Summary** view includes an analysis of the usage of each cache line, in terms of both bytes and percentage.  The higher these numbers are, the more efficiently your data structures are laid out, resulting in more efficient cache line usage.  The following examples shows that ~74% of the data loaded into the data caches was accessed (~47 bytes of each 64 byte cache line).

![The cache line statistics section of the instruction trace summary page](pix_itrace_cache_line_statistics.png)

A listing of the functions that caused the most cache lines to be loaded, along with the set of functions that read and wrote the most cache lines is also provided.

In addition to an analysis of cache line usage, the **Summary** view also provides information on other potential performance and reliability issues.  These issues include the use of write combined memory and instances where a thread accessed the stack of a different thread.  The *Warnings* view in the upper right corner of the default layout indicate when these issues have occurred.  The *Capture Summary* view provides more details, including the callstacks from when these issues occurred.

![Reads from write combined menory and cross thread stack accesses](pix_itrace_rwc.png)

<a id="itrace_instruction_table_view"></a>

### Instruction Table

The **Instruction Table** layout is used to examine the set of CPU instructions that were executed for a given function. Execution counts and cache miss counts are provided for each instruction executed. The data types accessed by each instruction are also shown if the *Track Data Types* option was selected before starting the capture.  The **Instruction Table** layout is often navigated to by clicking on a hyperlink next to a function in the [**Summary**](#itrace_summary_view) layout.

![Instruction Table view](pix_instruction_trace_table.png)  

The set of instructions displayed in the **Instruction Table** are those instructions that ran when the function was executed, not all instructions in the function.  Specifically, the instructions for branches that were not taken are not shown.  Groups of instructions that weren't run are displayed as a row of dots in the address column.  For example, the *je* instruction in the following figure resulted in a jump that skipped some instructions, as indicated by the row of dots after the jump.

![A branch taken as displayed in the Instruction Table](pix_itrace_branch_taken.png)

Right clicking in the address column displays a context menu that can be used to navigate to the [**Source**](#itrace_source_view) layout or to open the source file in Visual Studio.

![The context menu in the Instruction Table](pix_itrace_instruction_table_context_menu.png)

The Ctrl+F key sequence can be used to bring up a search box.

![The search box in the Instruction Table](pix_itrace_instruction_table_search.png)

Text can be copied out of the **Instruction Table** and pasted into a different tool to support additional analysis scenarios.  After selecting the text to copy use Ctrl+C to copy the text to the clipboard.  Ctrl+A can be used to select all the text in the **Instruction Table**.

<a id="itrace_source_view"></a>

### Source

The **Source** layout is used to examine the C++ source for a given function. This layout is often navigated to by clicking on a hyperlink next to a function in the [**Summary**](#itrace_summary_view) layout or by selecting the *Goto Source* context menu item in either the [**Summary**](#itrace_summary_view) layout or the [**Instruction Table**](#itrace_instruction_table_view) layout.

![Go To Source](pix_instruction_trace_goto_source.png)  

Each C++ source line is annotated with the assembly language instructions corresponding to that source line, along with execution counts and cache miss counts for each instruction executed. The data types accessed by each instruction are also shown if the *Track Data Types* option was selected before starting the capture.  The name of the source file is displayed at the top of the view. The source file opened is the file specified in the PDB, including its path. Expand and collapse arrows can be used to see, or hide, all assembly instructions that are associated with a particular line of source code.

![Instruction trace source code](pix_instruction_trace_source.png)  

If the C++ source file specified in the PDB cannot be found, a message will be displayed next to the name of the source file and the view will fallback to showing only the assembly language instructions.

The **Source** view also has a "Find" feature that's used to locate specific text within the source as shown in the following figure. To open the **Find in Source** dialog box, select Ctrl+F. To find the next occurrence of the text, select F3.

![Instruction trace Find feature](pix_instruction_trace_find.png)

Text can be copied out of the **Source** view and pasted into a different tool to support additional analysis scenarios.  After selecting the text to copy use Ctrl+C to copy the text to the clipboard.  Ctrl+A can be used to select all the text in the **Source** view.

<a id="itrace_callgraph_view"></a>

### Callgraph

Instruction traces include a layout that shows the callgraph for all functions that ran during the capture. Each thread on which code was executed is a top level node in the tree.  The set of columns in the view can be used to examine various statistics about each call including the number of cache misses, a breakdown by instruction type and so on.  The set of columns to be displayed can be customized using the *Event List Counters* panel.

![Instruction trace callgraph](pix_instruction_trace_callgraph.png)

Right-clicking a function in the callgraph brings up a context menu that contains several options so you can explore the function further as shown in the following figure. Options include viewing a mix of source and assembly code for the function and the ability to open the [**Memory Regions**](#itrace_memory_regions_view) layout scoped to the memory accessed by the function.

![Callgraph view context menu](pix_instruction_trace_loops_context.png)

The callgraph can be filtered to a particular thread or core using the *Event List Options* panel.

![The Event List Options panel in the Callgraph view](pix_instruction_trace_callgraph_evp.png)

The filter bar at the top of the callgraph has a **Loops Only**  button that will filter the data to those functions that contain loops. Loops are often interesting sections of code to investigate for performance issues. Common issues include unnecessary nesting and inefficient data structure traversal.

![Instruction trace loops](pix_instruction_trace_loops.png)

By default, only loops contained in functions in which the inclusive instruction count was 1 percent or greater of all instructions executed in the capture are displayed.  This tolerance can be adjusted using the *Minimum Inclusive Instruction % for loop detection* setting, which can be found under the *CPU Instruction Trace* section of the **Settings** view.

![The Minimum Inclusive Instruction % for loop detection setting](pix_instruction_trace_loop_tolerance_setting.png)

The *Butterfly* view on the right hand side of the layout displays the callers and callees for a selected function.  Clicking on a row in the callgraph sets that function as the focus function in the butterfly view.  The focus function is displayed in the middle table of the view.  The top table in the view lists all callers of the focus function.  The bottom table in the view lists all functions called by the focus function.  Double clicking on a function in either the callers or callees table sets that function as the new focus function, thereby making it easy to navigate the callers and callees for a series of functions.

![The Butterfly view in Instruction Trace captures](pix_instruction_trace_butterfly_view.png)

<a id="itrace_memory_regions_view"></a>

### Memory Regions

The **Memory Regions** layout provides details on the memory access patterns for a set of address ranges.  These details include the set of individual bytes that were accessed in each cache line, along with the set of functions and data types associated with each memory access.  The **Memory Regions** layout is most useful when the data it displays is scoped to a particular function.  A common workflow is to identify a function that is causing data cache misses using either the [Summary](#itrace_summary_view) layout or the [Callgraph](#itrace_callgraph_view) layout, then use the context menu in [Callgraph](#itrace_callgraph_view) layout navigate to the **Memory Regions** layout.  In the following figure, a function named *UpdateCommonObjects* has been identified as a function of interest given the high cache miss counts displayed in the [Callgraph](#itrace_callgraph_view) layout.  The *Scope Memory Analysis to only this node* context menu item is used to navigate to the **Memory Regions** layout.

![Scoping the memory regions view to a particular function](pix_itrace_memory_regions_nav.png)

The *Memory Regions* table shows the set of address ranges currently analyzed.  Available columns include the region's size, the number of L2 data cache misses and the percent of the memory region that was accessed.  The size of a memory region is typically 64K.  Ranges whose size is less than 64k indicates there was a significant gap in the addresses between memory accesses.  The *!System* and *!Stack* buttons in the filter bar can be used to exclude memory regions that were only accessed by system code, or that corresponded to stack accesses.  The set of columns to display can be customized using the *Event List Counters* panel.

![The Memory Regions table](pix_itrace_memory_regions_table.png)

Selecting a row in the *Memory Regions* table populates the *Byte Access Map*, the *Accessing functions* and the *Accessed Types* views.  The *Byte Access Map* provides memory access details for individual bytes in a cache line.  Each row in the view represents one cache line.  The 64 boxes in the row represent the individual bytes in the line.  The green boxes represent bytes that were accessed, while the white boxes represent bytes that were not accessed.  Hovering over a set of boxes displays a tooltip containing data type information, if available.  Data type information will be available if the *Track Data Types* option was selected before starting a capture.

The following *Byte Access Map* shows a relatively inefficient (sparse) data access pattern as indicated by the relatively small number of green boxes and the significant gaps between the bytes that were accessed.  The tooltip shows that the highlighted set of green boxes represents an access to field *a* of a data structure named *CommonObject*.

![The Byte Access Map](pix_itrace_memory_regions_byte_access_map.png)

The *Accessing Functions* table lists the set of functions that accessed memory in the currently selected range.  If multiple functions are listed, selecting a function will update the *Byte Access Map* to highlight the accesses made by that function.

The *Accessed Types* view list the set of data types that were accessed in the currently selected range.  If a data type is a structure, the view is annotated with the percentage of time each field in the structure was accessed.  The following figure shows a type in which fields *a*, *g*, *i* and *k* were accessed 100 percent of the time, while the other fields were never accessed.

![The Accessed Types list](pix_itrace_memory_regions_accessed_types.png)

Size information for each field, along with the size of the type itself is also provided.

The sparse access pattern for the *CommonObject* structure, as indicated in both the *Byte Access Map* and the *Accessed Functions* list represents an opportunity to refactor the data type and the code that accesses it, to make more efficient use of the console's data caches.

<a id="itrace_memory_region_details_view"></a>

### Memory Region Details
The **Memory Region Details** layout provides additional level of cache line analysis by providing a *Source Memory Access* view.  This view provides the C++ source code, interleaved with assembly instructions and data type information, that shows exactly which lines in the function are impacting the memory region.  The source and assembly lines that are highlighted in green are accessing data in the memory region.  Selecting a different function in the *Accessing Functions* view updates the *Byte Access Map* and the *Source Memory Access* view with information specific to the selected function.

![The Memory Region Details layout](pix_itrace_memory_region_details_layout.png)


<a id="itrace_limitations"></a>

## Best practices and limitations  


Instruction tracing shows L1 and L2 data cache misses. L3 misses are also provided when the captures was taken against a Xbox Series X Dev Kit or Xbox Series S Test Kit These counts appear in the various layouts throughout the capture.  The cache miss counts are based on a simulation of the caches, not on actual hardware counters or events. Simulation is used because instruction trace incurs additional processing per instruction executed, which would distort any real hardware counters. There are, however, a number of factors to consider when analyzing the data produced by the cache simulation.   

   *  Caches are assumed to be cold, so initial misses might not be accurate.   
   *  Latency to load lines isn't modelled.   
   *  Memory types other than write-back (the default-cached memory) aren't modelled.   
   *  Hardware prefetchers aren't modelled.   
   *  No speculative memory access is modelled, because out-of-order execution isn't fully modelled.   

Also note that Instruction tracing can't be used if the title is currently sitting at a breakpoint in the debugger.   

<a id="ID4EOG"></a>

## See also  

 [PIX](../tools\tools-console\pix\gpu/pix-gpu-resources.md)


