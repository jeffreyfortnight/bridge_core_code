---
author: stevenjpr
title: "Analyzing D3D API object usage in Timing Captures"
description: "Describes how analyze a title's use of D3D API objects using PIX Timing Captures"
ms.assetid: 2cf2d765-2836-5051-89d1-2689c317e3e4
kindex:
- D3D object
ms.author: stevenpr
ms.topic: article
edited: 01/20/2021
ms.date: '08/01/2022'
permissioned-type: private
---

# Analyzing D3D API object usage in Timing Captures

[PIX Timing Captures](./new-timing-captures.md) include an option to record information on all D3D resource and heap objects allocated and freed while the capture is running.  This option provides insight into the total memory used to hold D3D objects, and identifies the specific objects that are in memory, at any point in the capture.

The collect data on D3D API object usage, select the **GPU Timings** checkbox before starting a capture.

![Select the GPU Timing checkbox to collect D3D API object data in a Timing Capture](pix-timing-captures-d3d-option.png)

Data describing the memory used by D3D objects appears in four Timing Capture views:

* [Summary view](#D3D_object_summary_view)
* [Timeline view](#D3D_object_timeline_view)
* [Metrics view](#D3D_object_metrics_view)
* [Range Details view](#D3D_object_range_details_view)
* [Element Details view](#D3D_object_element_details_view)

<a id="D3D_object_summary_view"></a>

## Largest D3D API objects in the Summary view Lane

The [Summary view](pix-timing-capture-summary-layout.md#summary_view) includes a table listing the largest D3D API Objects sorted by size.  Clicking on the name of a resource in the table navigates to that instance in the [Range Details view](new-timing-captures.md#range_details).  One use of this table is to verify that the largest objects apply to the console type the capture was taken on.  For example, the table may help identify cases where a D3D object meant for a Xbox Series X console was loaded on a Xbox Series S  console.

![The table of the largest D3D API objects in the Summary view](pix-timing-captures-d3d-objects-summary-view-table.png)


<a id="D3D_object_timeline_view"></a>

## D3D API object memory in the Memory Usage Lane

The **Memory Usage** lane in the [Timeline view](new-timing-captures.md#timeline_view) includes a graph of the amount of memory used by D3D API objects over the duration of the capture.

![The memory usage lane shows the amount of D3D API object memory in use](pix-timing-captures-d3d-objects-memory-usage-lane.png)

Hovering over the graph displays a tooltip that shows the amount of memory in use at that point in time.  Use the gear icon to the left of the lane to change the graph's display units.


<a id="D3D_object_metrics_view"></a>

## The D3D API Object Usage Metric

The [Metrics view](./pix.md) includes a metric named **D3D API Object Usage** that shows the amount of memory used to hold D3D objects at any point in time.  This metric can be found under the **Derived System Metrics/Graphics Memory** node in the **Selector** panel.  In the following figure, the value of **D3D API Object Usage** spikes early in the capture, but then holds steady.

![The D3D API Object usage Metrics](pix-timing-captures-d3d-objects-metric.png)


The **D3D API Object Usage** metric shows the sum of memory used by D3D resources and heaps.

<a id="D3D_object_range_details_view"></a>

## D3D API object data in the Range Details view

Selecting a range of time in the [Timeline](new-timing-captures.md#timeline_view) or the [Metrics view](./pix.md) populates the **Range Details** view with data from the selected time range.  To view the D3D resources and heaps that are either active or have changed state during the selected time range, choose the **Resource API Objects** or **Heap API Objects** from the **Items to show** dropdown.  Available columns for resources include the size of the resource, the times at which it was created and freed, it's format, Mip levels and so on.  Available columns for heaps objects include the size of the heap and the times at which it was created and destroyed.

![D3D resource data in the Range Details view](pix-timing-captures-d3d-objects-range-details.png)

By default, all **Resource API Objects** or **Heap API Objects** that were active during the selected time range are displayed.  Use the **Display Options** pane to display only those objects that were created or destroyed during the time range, or to change the default display units.

![The Display Options for Resource API Objects and Heap API Objects](pix-timing-captures-d3d-objects-display-options.png)

<a id="D3D_object_element_details_view"></a>

## D3D API object data in the Element Details view

Selecting a row in the **Range Details** view populates the **Element Details** view with additional data about the resource or heap as shown in the following figure.

![The Element Details view for a resource object and a heap object](pix-timing-captures-d3d-objects-element-details.png)


## See also  

 [PIX](../tools\tools-console\pix\gpu/pix-gpu-resources.md)  


