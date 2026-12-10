---
author: stevenjpr
title: "The Timing Capture Summary Layout"
description: "Describes the views in the PIX Timing Capture Summary Layout"
ms.assetid: 51c96aba-250e-295f-4488-eb5c72b44539
kindex:
- Summary layout
- Summary view
ms.author: stevenpr
ms.topic: article
edited: '08/27/2019'
ms.date: '08/01/2022'
permissioned-type: private
---

# The Timing Capture Summary Layout

When a Timing Capture is opened, PIX performs an initial analysis that produces capture statistics and a set of potential candidates for additional performance analysis.  The analysis is grouped into several sections.  The Summary layout consists of two views: the **Summary** view and the **Checklist** view.

<a id="summary_view"></a>

## Summary View

![Timing Capture Summary view](pix_new_timing_capture_summary_view.png)

The following sections make up the summary view.

* **File Details.** A set of capture statistics, including the capture length, mode and the version of PIX that capture was taken with.

![The File Details section of the Summary view](pix_new_timing_capture_summary_view_file_details.png)

* **Longest Top-Level PIX Events.** A table listing the PIX events that have the longest durations in the capture.  The longest instances are recorded for each event.  Clicking on an event name in the table graphs the event in the [Metrics view](./pix.md).  Clicking on an event instance in the table navigates to that instance in the [Timeline view](new-timing-captures.md#timeline_view).

![The Longest Top-Level PIX Events section of the Summary view](pix_new_timing_capture_summary_view_longest_pix_events.png)

* **Longest GPU Frames.** A table listing the longest GPU frames as displayed in the [GPU Frames lane](new-timing-captures.md#gpu_frame_events).

![The Longest GPU Events section of the Summary view](pix_new_timing_capture_summary_view_longest_gpu_frames.png)


* **CPU Utilization %.** The utilization of each CPU as determined by CPU sampling.

![The CPU Utilization % section of the Summary view](pix_new_timing_capture_summary_view_cpu_utilization.png)

* **Top PIX Events by Count.** The top PIX events that occurred most frequently in the capture.

![The Top PIX Events by Count section of the Summary view](pix_new_timing_capture_summary_view_top_pix_events.png)

* **Top PIX Markers by Count.** The top PIX markers that occurred most frequently in the capture.

![The Top PIX Markers by Count section of the Summary view](pix_new_timing_capture_summary_view_top_pix_markers.png)

* **CPU Memory.** An analysis of the amount of title memory used during the capture.

![The CPU Memory section of the Summary view](pix_new_timing_capture_summary_view_cpu_memory.png)

* **CPU Thread and Core Usage.** A table listing the utilization of each CPU and thread as determined by CPU sampling.

![The CPU Thread and Core Usage section of the Summary view](pix_new_timing_capture_summary_view_cpu_thread_core.png)

* **Largest API Objects Allocated.** A table listing the largest D3D API Objects sorted by size.  Clicking on the name of a resource in the table navigates to that instance in the [Range Details view](new-timing-captures.md#range_details).

![The Largest API Objects Allocated section of the Summary view](pix_new_timing_capture_summary_view_cpu_d3d_objects.png)

* **Bookmarks**. A list of the bookmarks in the capture.

![The Bookmarks section of the Summary view](pix_new_timing_capture_summary_view_bookmarks.png)

<a id="checklist_view"></a>

## Checklist View

The Checklist view provides a set of requirements that must be met or best practices that, if followed, will maximize the performance of your title.  For example, certification requirement [XR-133](./pix.md) restricts the amount of data that can be written to local storage over a period of time on Xbox Series consoles.  The checklist view indicates whether the title is within the tolerances allowed by XR-133.

For each checklist item that does not pass, the list of specific violations can be found by expanding the checklist item.  Hyperlinks are provided to the location in the capture where the violation occurred.

![Timing Capture Checklist view](pix_new_timing_capture_checklist_view.png)

Individual checklist items can be disabled if they are determined to be acceptable to the title, or to reduce noise.  Disable a checklist item using the context menu.

![Disabling a Timing Capture Checklist item](pix_new_timing_capture_checklist_disable.png)

## See also  

 [PIX](../tools\tools-console\pix\gpu/pix-gpu-resources.md)

 [PIX Timing Captures](./new-timing-captures.md)



