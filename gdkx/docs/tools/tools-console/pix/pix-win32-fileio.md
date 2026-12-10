---
author: aablackm
title: "Analyzing Win32 file IO performance"
description: "Describes how to use PIX to analyze Win32 file IO performance."
kindex: File IO Profiling (PIX)
ms.author: stevenpr
ms.topic: article
edited: 01/22/2021
ms.date: '08/01/2022'
permissioned-type: private
---

# Analyzing Win32 file IO performance

This article describes how to use PIX to analyze the performance of Win32 file IO operations. PIX [Timing Captures](./new-timing-captures.md) can collect data on your title's use of the Win32 file IO APIs to access files. The data collected for calls to APIs such as `ReadFile` and `WriteFile` includes the name of the file being accessed and the offset, size, and duration of the access itself. Full call stacks for each file access are also recorded. If your title packages individual assets into a composite archive file, PIX can show which assets within the composite file were accessed if a [mapping file](#file_io_mapping_files) is provided.

When you collect file IO data, PIX also computes storage device bandwidth and utilization metrics. You can view file IO data in the Timeline, Range Details, Element Details, and Metrics views in Timing Captures.

If you're using the [DirectStorage](../gdk-dev\console-dev\overviews\file-system/storage.md) APIs for file access, see [Analyzing DirectStorage performance](./pix.md) for information about using PIX to optimize your use of DirectStorage.

## Capturing Win32 file IO data

To capture data on Win32 file accesses, select the **File accesses** check box before starting a Timing Capture, as shown in figure 1.

**Figure 1.  File accesses check box in the Options pane.**

![Screenshot that shows the location of the File accesses check box](pix_win32_fileio__collection.png)

When you select the File accesses check box, PIX collects and analyzes file accesses that use the `DirectStorage` APIs.

## Analyzing Win32 file IO data in Timing Captures

PIX creates an IO lane in the Timeline view for each drive on the console. A colored rectangle represents each file access and displays the name of the file that was accessed. The left end of the rectangle represents the start time of the access. The length represents the duration of the access. A tooltip provides details for each access.

Figure 2 shows several reads of a file named *ExampleFileData.dat* on a drive named XrfsMap05. Several rectangles indicating accesses of *ExampleFileData.dat* overlap in time and thus are stacked. This visualization represents several concurrent reads of the file.

**Figure 2.  A file IO lane in the Timeline view.**

![Screenshot that shows a file IO lane containing multiple rectangles labeled with file names and a tooltip that provides details about a selected rectangle](pix_win32_fileio_lane.png)

> [!NOTE]
> In the April 2020 version of the Microsoft Game Development Kit (GDK), the file paths shown in PIX don't resolve to drive letters. Instead, the drives that a title is accessing are identified with the prefix XrfsMap. For example, in figure 2, the drive labeled XrfsMap05 is drive G. The mapping between underlying file paths and drive letters will be added in a future release.

To view Win32 file IO data in a table, select a range of time in the Timeline view. In the **Range Details** view, open the **Items to Show** menu, and then choose **File IO Events** (figure 3). Viewing timing data in a table is useful for certain scenarios, such as sorting the table by the file accesses that took the longest time to complete.

**Figure 3.  Viewing file IO data in a table.**

![Screenshot that shows a range of time selected in the Timeline view and a table of associated file IO events in the Range Details view](pix_win32_fileio_range_details.png)

Select a row in **Range Details** to populate the **Element Details** view with more detailed data about the file access, including the call stack in your title that initiated the access (figure 4). Use the **Show in Timeline** button to scroll the Timeline to the point when the access occurred.

**Figure 4.  Details about a selected file access.**

![Screenshot that shows a table row that describes a file access selected in the Range Details view and detailed information about that access in the Element Details view](pix_win32_fileio_element_details.png)

<a id="file_io_mapping_files"></a>

### Analyzing file accesses that occur within archive files

If your title packages individual assets into a composite archive file, PIX can show which assets within the composite file were accessed by using a mapping file. For more information, see [Analyzing file accesses that occur within archive files](./pix.md).

## Storage device bandwidth and utilization metrics

When you collect file IO data, PIX computes drive utilization and bandwidth counters for each storage device on the console. You can find these counters under the *Derived System Metrics/Drive Utilization* node in the **Metrics** view Selector Panel.

**Figure 5.  Drive utilization and bandwidth counters in the Metrics view.**

![Screenshot that shows Drive utilization and bandwidth counters in the Metrics view](pix_win32_fileio_metrics_view_counters.png)

The integration between views in PIX makes it easy to draw correlations between the disk metrics and the data on individual reads. The following picture shows a custom layout comprised of a **Metrics** view, a **Range Details** view, and an **Element Details** view. The **Range Details** view is configured to display data corresponding to the selected time range in the **Metrics** view.

You select a period of time in the **Metrics** view that corresponds to spikes in drive utilization and bandwidth. Selecting *File IO Events* from the *Items to Show* dropdown in **Range Details** view populates the table with the set of file accesses made by the title during that period of time. Selecting an individual access populates the **Element Details** view with details about that access, including the callstack of title code that initiated the access.

**Figure 6.  Correlating storage device utilization and bandwidth with individual file accesses.**

![Screenshot that shows a correlation between the storage device metrics and individual file accesses](pix_win32_fileio_custom_layout.png)

## Win32 file IO lane configurations

Use the Lane Selector panel and the Lane Configurations dialog box to customize the appearance of IO lanes (figure 5). Options include reordering lanes, displaying or hiding individual lanes, and adjusting the color and marker height.

**Figure 7.  The Lane Selector panel and the Lane Configurations dialog box.**

![Screenshot that shows the Lane Selector panel in the Timeline View and the Lane Configurations dialog box](pix_win32_fileio_lane_config.png)

## See also

[Analyzing DirectStorage performance](./pix.md)  
[Analyzing DirectStorage and Win32 file IO performance](./fileio-performance.md)  
[PIX](../tools\tools-console\pix\gpu/pix-gpu-resources.md)  


