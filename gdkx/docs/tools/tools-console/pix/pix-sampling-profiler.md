---
author: aablackm
title: "Analyzing CPU samples in PIX Timing Captures"
description: "Describes how to use PIX to analyze CPU samples."
ms.assetid: 51c96aba-250e-295f-4488-eb5c72b44539
kindex:
- CPU sample
- Samples
- PMC
- Performance Monitoring Counter
ms.author: stevenpr
ms.topic: article
edited: 00/00/0000
ms.date: '08/01/2022'
permissioned-type: private
---

# Analyzing CPU samples in Timing Captures

PIX includes a CPU sampling profiler that can optionally be run when taking a [Timing Capture](./new-timing-captures.md).  Collecting CPU samples allows you to analyze how functions within your title are impacting performance.

For a video walkthrough, see [Analyzing CPU Samples in PIX Timing Captures](https://www.youtube.com/embed/Sq3-4sYh664).

CPU samples are often collected based on a sampling interval, but they can also be collected based on Performance Monitoring Counter (PMC) values.  Collecting CPU samples based on PMC rollover values allows you to find the functions in your title that caused the most data cache misses, for example.

PIX's sampling profiler also includes a C++ source code view.  The source view uses coloring to attribute the collected CPU samples with source lines, thereby identifying the hot spots within a function.

After [samples are collected](#collecting_samples), they can be analyzed in either the [**Timeline**](#timeline_samples_analysis) or the [**Range Details**](#range_details_samples_analysis) views.  Viewing samples in the **Timeline** view helps you determine what code is running on a thread or core for portions of your title that either have sparse or no instrumentation with PIX events. Diagnosing performance issues using CPU samples in this scenario is more efficient than having to add additional instrumentation to your title, rebuild and redeploy.  Viewing samples in the **Range Details** view allows you to analyze an aggregated view of the CPU samples taken over a relatively long capture.  Analyzing samples in this way can be used to find which functions are executed the most frequently and which take the longest to execute.

<a id="collecting_samples"></a>

## Collecting CPU Samples

Before collecting samples, PIX must be configured to find your title's PDBs. Symbol information in the PDBs is used to display function names for the CPU samples PIX collects. See [Configuring PIX to access CPU PDBs](./pix.md) for more information.

To collect CPU samples based on a sampling interval, select the **CPU Samples** checkbox in the **CPU** section of the Timing Capture options pane.  The sampling interval also must be specified using the **Sampling Rate** dropdown. The three built in options for sampling interval allow you to find a balance between the increased resolution you'll get with more CPU samples and the additional overhead a higher sampling rate will incur.

To collect CPU samples based on PMC data, select the **PMC Rollover Samples** checkbox.

![Collecting CPU samples in Timing Captures](pix-sampling-profiler-options.png)

When a Timing Capture is opened, PIX displays information about the samples collected in the **Timeline**, **Element Details** and **Range Details** views.

<a id="timeline_samples_analysis"></a>

## Analyzing CPU samples in the Timeline view

Individual CPU samples collected based on a sampling interval are shown on the Thread and Core lanes in the **Timeline** as vertical black lines just above the thread or core indicator bar.  Selecting a sample populates the **Element Details** view with the sample's callstack.

The following figure shows a PIX event named **RunSimulation** that takes several milliseconds to complete and has no child PIX events.  Selecting individual samples gives you more detail about what code is running during this period of time in which the title hasn't been instrumented with more granular PIX events.  For example, looking at the callstack for the selected sample in the following figure shows that a function named **UpdateEnemyPositions** is running and that it is copying memory using the **memcpy** function.

![CPU samples in the Timeline and Element Details views](pix-sampling-profiler-timeline.png)

PIX also creates a flamegraph of the CPU samples for each thread.  The flamegraph is displayed in a sublane directly under the PIX events in a thread lane.  The start and end times, along with the duration, for each function in the flamegraph are approximate as the graph is created using samples rather than instrumenting the beginning and end of each function.  Note that the higher the sampling rate chosen before starting the capture, the more accurate the flamegraph becomes.

The following figure shows the same **UpdateEnemyPositions** function running under **RunSimulation**, but the flamegraph visualization allows for more context by providing the full tree of functions that were executed.

![CPU samples flamegraph in the Timeline](pix-sampling-profiler-timeline-flamegraph.png)

The [Timeline configuration](new-timing-captures.md#lane_config) **Threads with Callstacks** automatically displays both the **PIX events** and **Sampled Functions** sublanes for each thread.

### Customizing the display of CPU Samples

The display of CPU samples can be customized using either the gear icon next to a thread or core lane, or by using the [**Lane Configuration**](new-timing-captures.md#lane_config) panel.  The height of the vertical black line that represents a sample can be customized, as well as whether samples should be shown in the lane at all as shown in the following figure.

![Customizing the display of CPU samples in the title](pix-sampling-profiler-config.png)

For thread lanes, the display of the **Sampled Functions** sublane can be toggled as well.

<a id="range_details_samples_analysis"></a>

## Analyzing aggregated CPU samples using the Range Details view

When a range of time is selected in the **Timeline**, the **Range Details** view can be used to see an aggregation of all samples that occurred in the selected time range.  The samples are aggregated across all threads and cores and can be viewed either as a stack tree or a flat function list.  Several options exist to change the set of samples that are displayed and to customize how those samples are organized in the stack tree.  See the following topics for more information.

* [Grouping by threads or cores.](#samples_grouping)
* [Analyzing samples based on PMC rollover values](#samples_pmc)
* [Restricting the set of displayed samples by one or more PIX events](#samples_pixevents)
* [Specifying a function as the *focus function*.](#samples_focused_function)


Select **Sampled Functions** from the **Items to show** dropdown in **Range Details** to view the aggregated samples.

Viewing the aggregated samples as a stack tree allows you to see which callstacks occurred most frequently in the selected time range.  The number of times a sample landed in a given function, both inclusive and exclusive, along with the inclusive and exclusive percentages are shown as columns for each function in the stack tree.

The following figure shows the aggregated stack tree for a selected range of time.  The **Inc %** column in the stack tree shows that 33.33% of the samples occurred in the **UpdateEnemyPositions** function or it's children.

![Aggregated CPU samples displayed as a stack tree in the Range Details view](pix-sampling-profiler-aggregated-range-details.png)

To view the aggregated samples as a flat list, open the **Display Options** panel and switch the slider from **Stack Tree** to **Function List**.  The **Display Options** panel can also be used to customize which columns appear in the events list.

![Aggregated CPU samples displayed as a flat function list in the Range Details view](pix-sampling-profiler-aggregated-range-details-flat-list.png)

<a id="samples_grouping"></a>

### Grouping the stack tree by threads or cores

By default, the CPU samples from all threads and cores are grouped together in the stack tree.  However, there are scenarios in which you may want to focus your analysis on the samples that were collected on only a subset of the threads and cores.  The **Group by** dropdown in the **Display Options** panel provides options to group the tree by threads, cores, or cores followed by threads.

When a grouping option is selected, the stack tree is reorganized such that there is one root node per thread or core, depending on the grouping option selected.  The following figure shows a stack tree grouped by thread.  Each root node in the tree contains the samples collected for a single thread.

![The stack tree grouped by thread](pix-sampling-profiler-aggregated-tree-group-by.png)

<a id="samples_pmc"></a>

### Analyzing samples based on PMC rollover values

By default, the stack tree and function list in the **Range Details** view is created from the CPU samples collected based on a sampling interval.  Viewing the samples based on an interval tells you which functions and callpaths took the longest to execute or were called the most frequently.

The stack tree and function list can also be built from the samples collected when a PMC value "rolls over", or reaches a certain number of occurences.  Viewing the samples based on PMC counts tells you which functions and callpaths were running when the roll over event occurred.  This analysis is used to determine which functions caused the most branch mispredictions, for example.

PIX collects samples from four built-in PMCs:

* Data Cache Misses (DcacheMisses)
* Branch Mispredictions (BranchMispredictions)
* Data Cache Accesses (DcacheAccesses)
* Total Issued Instructions (TotalIssues)

Select one of the PMCs from the **Profile Source** dropdown to view the samples based on PMC rollover values.

![Switching the sampled functions view to be based on PMC rollover](pix-sampling-profiler-pmc-profile-source.png)

CPU samples based on PMC rollover are collected every 64k times the event occurred.  For example, one CPU sample will be collected for every 64k branch mispredictions.

<a id="samples_pixevents"></a>

### Restricting the set of displayed samples using PIX events

The set of samples displayed in the stack tree or flat function list can be restricted to those samples that were collected during the period of time in which the instances of one or more PIX events were running.  Restricting the samples in this way allows you to analyze the functions that were running between calls to [PIXBeginEvent](../../../reference/tools/pix3/functions/pixbeginevent.md) and [PIXEndEvent](../../../reference/tools/pix3/functions/pixendevent.md).

Use the **PIX Events** filter control in the **Display Options** tab to select one or more PIX events.  Depending on how many events your title emits, the filter control may initially indicate that there are too many events to display.

![Too many events in the PIX event filter](pix-sampling-profiler-pix-event-too-many.png)

Enter a string in the dropdown to filter the set of PIX events.  The following figure shows the list of PIX events filtered to those that contain the string *Update*.

![Filtering by PIX events that contain the string Update](pix-sampling-profiler-pix-event-filtered.png)

Selecting one or more PIX events will cause the stack tree or function list to be recomputed using the samples that were collected when all instances of the specified event(s) were executing.  Click the **Apply** button to rebuild the stack tree or function list.

The following figure shows the stack tree for the CPU samples that were collected when instances of the PIX event **Physics::Process** were running.  The grouping options can be used to organize the tree by core or thread.

![Stack tree filtered to the sample that occurred during a PIX event](pix-sampling-profiler-stack-tree-pix-event-filtered.png)

<a id="samples_focused_function"></a>

### Focusing on a function

Selecting a function as a *focus function* rebuilds the stack tree based on all calls to that function.  The focused function becomes the top node in the tree with its entire calltree displayed as children.  Viewing samples in this way allows you to analyze a function's calltree to find the call paths that are called most frequently, take the longest time to execute and so on.

To select a function to focus on, right click on a function in the **Range Details** view and choose the **Set Focus Function** from the context menu as shown in the following figure.

![The focus function context menu option](pix-sampling-profiler-focus-function-menu-option.png)

The stack tree will be rebuilt with the selected function as the focus.  The options to group by thread and core, and to restrict the set of samples based on one or more PIX events can be used to further customize how the data is displayed.  The following figure shows a stack tree with the function **UpdateEnemyPositions** as the focus function.

![The stack tree focused on a function](pix-sampling-profiler-stack-tree-focus-function.png)

## The sampling profiler C++ source view

The sampling profiler source view is used to identify the hot spots, or the lines of code on which the majority of samples landed, for a given function.

To view the annotated source for a function, select the function in the **Range Details** view and toggle the **Element Details** view from **Details** to **Source Analysis** as shown in the following figure.

![The C++ source analysis view](pix-sample-profiler-source%20view.png)

The boldness of the highlight on a given source line is relative the percentage of samples that occurred while that line was executed.  The bolder the line the more frequently that line was executed.  By default, the source view shows sample frequency in terms of percentages.  Use the **Display Options** panel on the view to switch the display to sample counts, if desired.

![Viewing sample counts in the C++ source analysis view](pix-sampling-profiler-sample-counts.png)

The sampling profiler uses the source file paths stored in your title's PDBs to locate the matching source file.  If that file can't be found, the source analysis view will contain text stating:

*Could not find "filename".cpp with a matching checksum*

Use the **Source Paths** control in either the **Display Options** panel or the main **Settings** page to specify one or more directories that PIX should search for source files if they can't be found at the default location.

![Adding custom source search paths](pix-sampling-profiler-source-paths.png)

## See also  

[Timing Captures](./new-timing-captures.md)  

[PIX](../tools\tools-console\pix\gpu/pix-gpu-resources.md)


