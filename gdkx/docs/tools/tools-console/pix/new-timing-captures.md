---
author: aablackm
title: "Timing Captures"
description: "Describes PIX Timing Captures."
kindex:
- Timing Captures (PIX)
- CPU capture
ms.author: stevenpr
ms.topic: article
edited: 10/17/2019
ms.date: '08/01/2022'
permissioned-type: private
---

# PIX Timing Captures

*  [Overview](#timing_capture_overview)  
*  [Taking a capture](#taking_timing_capture)  
*  [Timing Capture views and panels](#views_and_panels) 
  *  [Summary View](pix-timing-capture-summary-layout.md#summary-view)
  *  [Checklist View](pix-timing-capture-summary-layout.md#checklist_view) 
  *  [Timeline View](#timeline_view)
  *  [Range Details View](#range_details)
  *  [Element Details View](#element_details)
  *  [Metrics View](./pix.md)
  *  [Lane Configuration Panel](#lane_config)
*  [Extracting portions of a capture](#capture_extraction)  


<a id="timing_capture_overview"></a>

## Overview     

PIX Timing Captures record information about when various timing-related events are executed by the CPUs and GPU.  This data is gathered in real time while the game is running, and with minimal overhead.  Timing captures allow you to visualize how work is distributed across CPU cores, the latency between graphics work being submitted by the CPU and executed by the GPU, when file IO accesses occur and so on.

Timing Captures display time-oriented data from a variety of sources both from within your title and from the system itself. Data from the instrumentation you've added to your code by using [PIX events](../../../reference/tools/pix3/functions/pixbeginevent.md) and [PIX Markers](../../../reference/tools/pix3/functions/pixsetmarker.md) are always displayed. PIX can also be configured to collect and analyze data additional data, such as CPU samples, memory allocations, file accesses, GPU timings and counter data. These additional types of data enable more profiling scenarios, but also increase the overhead of collection.

<a id="taking_timing_capture"></a>

## Taking a capture

Timing Captures can be taken from PIX in one of two modes: **Local** or **Streaming**. These two modes allow you to trade off factors, such as the length of time you're able to capture, the amount of runtime overhead the capturing process incurs, and the speed with which a capture opens on your development PC.

When capturing in **Local** mode, PIX stores the interim capture data in tooling memory on the console. **Local** captures can run in two different modes.  In **Sequential** mode, PIX will fill up the tooling memory made available, then will stop the capture (unless the capture was manually stopped by pressing the **Stop Timing Capture** first).  In **Circular** mode, PIX uses the tooling memory as a ring buffer.  PIX will capture normally until tooling memory is full, but instead of stopping the capture, the oldest data will be aged out to make room for new data.  The capture will continue to run.  **Circular** captures are designed to run for extended periods of time, while not exhausting the available tooling memory on the console.


When a **Local** capture is stopped, PIX copies the capture data back to your development PC and runs it through an analysis phase before the data can be viewed. The amount of tooling memory made available to PIX for capturing can be configured on the Timing Capture options pane.  In **Circular** mode, the amount of tooling memory made available to PIX determines the size of the ring buffer.

> [!NOTE] 
> **Circular** capture mode requires the October 2023 or later version of the Microsoft Game Development Kit (GDK) and Game OS.  If the Game OS is older that October 2023, the **Circular** vs **Sequential** mode slider is hidden.

**Local** mode incurs less runtime overhead than **Streaming** mode does. The tradeoffs of doing an **Local** capture are that capture duration is limited by the amount of tooling memory you've made available, captures take longer to open in the PIX UI, and [System Monitor](./pix.md) counters (other than the CPU counters) aren't displayed while the capture is running. Even though counter data isn't shown in [System Monitor](./pix.md), the counter data is being collected and can be viewed in the **Metrics View** of the New Timing Capture.

When capturing in **Streaming** mode, PIX offloads the data from the console to the development PC as the data is being captured. Because **Streaming** mode isn't limited by the amount of tooling memory available, capture durations can be much longer than they can be when using **Local** mode. With **Streaming** mode, capture duration is limited only by the amount of hard drive space available on your development PC. **Streaming** captures also open much more quickly than **Local** captures because the data is analyzed on the development PC as it's collected. There's no need for a final analysis pass before the data can be viewed. However, the process of streaming the capture data off the console as it's collected incurs a larger runtime impact to your title.

Regardless of whether the **Streaming** or **Local** capture mode is chosen, the duration of the capture can be controlled in one of two ways.  First, let the capture run for as long as desired after clicking the **Start Timing Capture** button.  When the desired time is reached, click **Stop Timing Capture**.  The second way to specify a capture duration is to enter the desired duration, in seconds, into the **Stop After** text box.  Note that regardless of which method is used to specify a duration, a **Local** capture may stop early if the amount of tooling memory is exhausted when running in **Sequential** mode.

In addition to selecting a capture mode, you can also specify the types of data to collect in addition to PIX events and PIX markers.  Options include the collection of:

* [CPU samples based on a sampling interval and/or PMC counts](./pix.md)
* [Callstacks for context switches](./pix.md)
* [Win32](./pix.md) and [DirectStorage file accesses](./pix.md)
* [GPU timings](#api_queue_lanes)
* [Memory allocations](./pix.md)
* [Input readings and Dynamic Latency Input](./pix.md)
* [Video frames](#video_frames_lane)

 The Capture Output Directory on your development PC can also be customized. While a capture is running, PIX stores the capture data in a file on your development PC's hard drive. Changing the default Capture Output Directory is useful for a few reasons. The first is available hard drive space. The size of the capture data can be quite large for long-running captures. For example, it's not unusual to see capture files of 10 GB or more. If the drive on which the Capture Output Directory is stored is too small, you might want to change the Capture Output Directory such that it's on another drive. You might also want to change the storage directory based on the type of hard drive hardware you have. While not required, using an SSD to store capture data is better from a performance perspective.

PIX requires access to your title's PDBs to display function information in Timing Captures. See [Configuring PIX to access PDBs for CPU Captures](./pix.md) for information on generating PDBs and configuring PIX to access them.

Timing Captures can be initiated while a title is currently running on a console, or they can be initiated when a title begins running.  To take a capture of a title that is already running, set your capture options, configure your PDB paths, and select **Start Timing Capture** as shown in the following figure.

![Timing Capture options](pix_new_timing_capture_options.png)

Starting a capture from the time a title starts running allows you to capture the title's startup sequence.  Capturing from launch is described in [Profiling a title's initialization and startup code](./pix.md)

For both **Streaming** and **Local** modes, the following slider enables you to adjust the amount of tooling memory PIX can use while capturing.

![Timing Capture tooling memory setting](pix_new_timing_capture_tooling_memory_setting.png)

Timing Captures can also be taken programmatically from your title by using the [PIXBeginCapture](../../../reference/tools/pix3/functions/pixbegincapture.md) API. Programmatic captures always use **Local** mode.  **Circular** or **Sequential** mode can be specified.

### Symbol Processing

When a Timing Capture is opened, PIX processes the PDBs for your title and for various system components based on your [symbol path settings](./pix.md).  Depending on the size and location of the PDBs, the time required to process the symbols can be significant. If you see function names that contain "unknown" it could be because PIX hasn't finished processing all PDBs.  A progress bar is displayed in the upper right-corner of the **Timeline** view indicating that symbols are still being processed, as shown in the following figure.

![The symbol loading progress bar](pix_new_timing_capture_symbol_loading_progress_bar.png)

A **Manage Symbols** menu is displayed when all symbol processing is complete.  If you make changes to your symbol path settings while a capture is open, use the **Reload Symbols** menu option to cause PIX to re-process the symbols.

![The Manage Symbols menu](pix_new_timing_capture_manage_symbols_menu.png)

When a Timing Capture is saved, the symbol data that PIX required to display the capture is saved along with it.  Saving symbolic information in a capture allows the capture to open faster the next time it is opened, and makes it easier to share captures between users that have different builds or symbol path settings.

<a id="views_and_panels"></a>

## Timing Capture views and panels

The default layout for a Timing Capture contains several UI views and panels. The Capture Summary layout contains the Summary and Checklist views as shown in the following figure.

![Timing Capture Summary layout](pix_new_timing_capture_capture_summary_layout.png)

- The [Summary View](pix-timing-capture-summary-layout.md#summary_view) provides a set of capture statistics and highlights aspects of performance that are likely candidates for additional investigation, such as the longest PIX events or longest GPU frames.
- The [Checklist View](pix-timing-capture-summary-layout.md#checklist_view) provides a set of requirements that must be met or best practices that, if followed, will maximize the performance of your title.  Details and recommended followups are provided for each checklist violation.

The Timeline layout contains the Timeline View, Range Details, Element Details, and Lane Configuration as shown in the following figure.

![Timing Capture Timeline layout](pix_new_timing_capture_default_layout1.png)

- The [Timeline View](#timeline_view) shows a graphical representation of title activity over the duration of the capture. The Timeline displays the profiling data in a series of lanes, each of which is optimized to show a particular type of data.  For example, the Core and Thread lanes are optimized to show CPU activity appear, while the Frame Events lane is tailored to show GPU frame events, for example.
- The [Range Details](#range_details) View shows the data displayed graphically in the Timeline in tabular form for a time range you specify. The Range Details View is useful for sorting by metrics like duration and for quickly navigating through all instances of a particular type of data in a time range.
- The [Element Details](#element_details) View provides details about the element that's currently selected in the Timeline or in Range Details. For example, when a CPU sample is selected, Element Details displays the full call stack for the sample. The Element Details View also allows you to navigate to the selected element in the Timeline or to graph the element in the Metrics View.
- The [Lane Configuration panel](#lane_config) is used to customize how the various lane types are displayed in the UI. Several aspects of the UI can be configured, including the ordering of lanes, and how the data in each lane is presented.

The Metrics layout contains the Metrics View as shown in the following figure.

![Metrics tab contains the Metrics View](pix_new_timing_capture_default_layout2.png)

The [Metrics View](./pix.md) is a graphical analysis tool aimed at helping you navigate large amounts of data to quickly find and diagnose anomalies in title behavior. The duration of PIX events, and the values of both system- and title-defined counters can be graphed to more quickly spot correlations between different aspects of your title.

<a id="timeline_view"></a>

### Timeline View

The Timeline View provides a graphical representation of title activity over the duration of the capture. Time-oriented data is shown in a series of lanes, each tailored to show a particular type of data.  The lane types are:

* [Core](#core_lanes)
* [Thread](#thread_lanes)
* [API Queue](#api_queue_lanes)
* [DirectStorage queue](./pix.md)
* [Win32 file accesses](./pix.md)
* [GPU Frame events](#gpu_frame_events)
* [Input](./pix.md)
* [Title memory usage](./pix.md)
* [Video frames](#video_frames_lane)
* [Critical Path for a PIX Event](./pix.md)


A ribbon displayed at the top of the Timeline shows the time range of the capture from beginning to end. The following Timeline figure shows a capture that's just under 59 minutes in duration.  

![Timeline showing a capture](pix_new_timing_capture_ribbon.png)

As you zoom in and out by using Ctrl+mouse wheel button, or scroll horizontally, the ribbon updates to show the portion of the capture you're currently viewing.

Timing Captures are zoomed all the way out when opened.  At this zoom level, PIX might not be able to show all the details, such as every event, context switch, and sample. When this happens, PIX aggregates the data and displays a tooltip, showing you the amount of data that has been aggregated as shown in the following figure.

![Data aggregation](pix_new_timing_capture_aggregation.png)

Zoom in using Ctrl+mouse wheel until you reach the desired zoom level.

<a id="core_lanes"></a>

#### Core lanes
PIX automatically creates one Core lane for each CPU in your console. Core lanes show you the following:

- Which thread, if any, is running on each core at any point in time
- When context switches occur
- CPU events (created by calling [PIXBeginEvent](../../../reference/tools/pix3/functions/pixbeginevent.md))
- CPU Markers (created by calling [PIXSetMarker](../../../reference/tools/pix3/functions/pixsetmarker.md))
- CPU samples
- API Markers used to populate GPU command lists

PIX assigns colors to Core and Thread lanes, and uses those colors to help you visualize which thread is running on each core. Hovering over a colored portion of a Core lane causes PIX to display a tooltip that identifies which thread is running. The color displayed on the Core lane matches the color of the Thread lane for the thread that's running on the core as shown in the following figure.

![Core lane thread indicator](pix_new_timing_capture_core_lane_thread_indicator.png)

Sections of the Core lanes that are white indicate that no title code is running at that time. In this case, the tooltip displays the name of the process that's running.

Selecting a colored section of a flattened core lane populates the [Element Details](#element_details) view with details about the thread that is running.  These details include the name and id of the thread, along with it's affinity settings and priority.

Hovering just below a colored section displays a tooltip that shows the stack of PIX CPU events that are running at that time.  The colors of the events in the tooltip match the colors that were assigned to the event when [PIXBeginEvent](../../../reference/tools/pix3/functions/pixbeginevent.md) was called.

![Core lane event tooltip](pix_new_timing_capture_core_lane_event_tooltip.png)

Context switches are identified by red vertical lines on the Core lanes. See [Analyzing stalls and context switches](./pix.md) for more information on identifying when context switches have occurred and what has caused them.

Several aspects of how the Core lanes are displayed can be configured by using the [Lane Configuration panel](#lane-configuration-panel). You can choose which types of data to display, whether to display hierarchical data as expanded or flattened, and so on. In the following figure, the Core lanes have been configured to display all PIX events, PIX CPU Markers, API Markers, CPU samples and context switches. CPU Markers are drawn as vertical blue lines at the bottom of the Core lane. API Markers are drawn as vertical black lines at the bottom of the Core lane. CPU samples are drawn as vertical black lines at the top of the Core lane and context switches are drawn as vertical red lines.

![Core lane configuration](pix_new_timing_capture_core_lane_alternate_config.png)

If a core lane is configured to show PIX events, additional boxes are drawn on the timeline to indicate periods of time when title code is running but is not bracketed with a PIX event, or when another process is running.  Title code outside of a PIX event is shown as a white box with crosshatches.  Non-title processes are shown as black boxes with crosshatches.  The name of the non-title process is shown in box if the zoom level is such that the box is big enough to display the process name.

![Core lane annotations](pix-timing-capture-core-annotations.png)


<a id="thread_lanes"></a>

#### Thread lanes

PIX creates one Thread lane for every thread that's running in the title process. Threads are identified in the UI by either their ID or their name. If your threads are named by using the [SetThreadDescription](/windows/desktop/api/processthreadsapi/nf-processthreadsapi-setthreaddescription) API, PIX displays the thread's name in the UI. Unnamed threads are identified by their ID. Assigning names to your threads makes it significantly easier to find them in the capture.

By default, PIX sorts threads for display in the Timeline by the amount of activity occurring on the thread. Threads with a large number of PIX events are sorted above those with relatively few events, for example. You can change this default sorting, along with several other aspects of how the Thread lanes are displayed, by using the [Lane Configuration panel](#lane-configuration-panel).

Thread lanes show you the following:

- Which core a thread is running on at any point in time
- When context switches occur
- CPU events (created by calling [PIXBeginEvent](../../../reference/tools/pix3/functions/pixbeginevent.md))
- CPU Markers (created by calling [PIXSetMarker](../../../reference/tools/pix3/functions/pixsetmarker.md))
- CPU samples
- API Markers used to populate GPU command lists

The following figure shows how these various types of data are displayed in the lane.

![Thread lanes showing various types of data](pix_new_timing_thread_lane_display.png)

An indication of which core a thread is running on is displayed in a few different ways. First, when hovering over the Core indicator on a Thread lane, a tooltip is displayed, identifying which core the thread is running on. The color of the core indicator matches the color of that core in the Core lane as shown in the following figure.

![Thread lane core indicator color](pix_new_timing_thread_lane_core_indicator.png)

Core information is also shown when you select a PIX event in the Thread lane. When an event is selected, the Core lanes are updated to show where the thread is running. This visualization makes it easy to spot threads that aren't affinitized to a single CPU core. In the following figure, an event named Frame 1719 is selected in the lane for Thread 856. The Core lanes show that the Frame event starts on Core 1 but also switches to Cores 2, and 3 while it's executing.

![Core lanes showing where the Frame event starts and switches to other Cores](pix_new_timing_thread_lane_core_lane.png)

Unscheduled time (time when the thread isn't running) is shown in the Thread lane using a shaded cross-hatched pattern. Periods of unscheduled time always begin and end with a context switch. Note that the periods of unscheduled time align with periods where the Core lanes indicate that the thread isn't running as shown in the following figure. See [Analyzing stalls and context switches](./pix.md) for more information on identifying when context switches have occurred and what has caused them.

![Unscheduled time and no activity for the Core lane](pix_new_timing_thread_lane_unscheduled.png)

The visualization that shows unscheduled time is on by default. The [Lane Configuration panel](#lane-configuration-panel) allows you to turn off this visualization.

Selecting the core indicator lane for a period of time in which a thread is running will populate the [Element Details](#element_details) view with details about the thread.  These details include the thread's name and id, along with it's priority and affinity settings.

![Element Details view for a Thread Run](pix_new_timing_thread_lane_thread_run.png)

<a id="api_queue_lanes"></a>

#### API Queue lanes

PIX creates one API Queue lane for every DirectX 12 command queue in your title process. API Queue lanes contain three types of data. The top part of an API Queue lane displays PIX GPU Events. These are the events created by calls made to [PIXBeginEvent](../../../reference/tools/pix3/functions/pixbeginevent.md) when a context is passed. The middle part of the lane shows the DirectX 12 command list executions that contain the GPU commands.  The bottom portion of an API Queue lane shows the GPU work that's executed on the command lists.

Thread lanes show the API Markers that cause GPU work to be added to the command list as shown in the following figure.

![Queue lane showing API Markers, PIX GPU events, and GPU work](pix_new_timing_capture_api_queue_lane.png)

Selecting a PIX GPU event, a command list execution, or a piece of GPU work will cause a correlation arrow to be drawn to the related element in a thread lane.  For example, the following figure shows the correlation between an API marker on a thread lane, and the corresponding piece of GPU work on the API Queue lane.

![Correlation arrow between an API marker and GPU work](pix_new_timing_capture_api_queue_correlation.png)

The types of data to display in API Queue lanes can be configured using either the gear icon next to the name of the queue, or by using the [Lane Selector Panel](#lane_config).  Use these controls to specify which types of data to display.  Options to control how the data is display are also provided.

![API Queue lane configuration options](pix_new_timing_capture_api_queue_config.png)

<a id="gpu_frame_events"></a>

#### GPU Frames lane

PIX creates a single GPU Scheduler lane for each Timing Capture. This lane, called **GPU Frames** in the Timeline, shown in the following figure, contains information on operations such as VSyncs and Flips. Information is also shown about when the GPU is being used by the system and not by your title.

![Single GPU Scheduler lane called GPU Frames](pix_new_timing_capture_gpu_scheduler_lane.png)

The markers are color coded based on the presentation token. All markers and events using the same token (being part of the same frame) are rendered with the same color. The markers shown in the image above are members of the D3D12XBOX_PRESENT_STATISTICS structure.

In addition, several relevant driver events are included:
  - WaitFrameEventX : the duration between the title calling this API and the present token being available.
  - WaitOnSwapChainSurface : the duration the driver wait because there's no swap chain buffer available. Should be close to zero.
  - BlockOnFence_SwapThrottle : similarly, not enough swap chain buffers are available if this event has a non-zero duration.

For more information on the new frame scheduling and presentation model, see also [Frame Scheduling and Presentation](../../../features/graphics/directx/frame-scheduling-and-presentation.md).

<a id="video_frames_lane"></a>

#### Video frames lane

If the option to collect video frames is selected before a capture is taken, PIX will add a lane named **Video Frames** to the **Timeline** view.  This lane will contain images that show the video frames over the duration of a capture.  Viewing video frames alongside timing data allows you to see the state of the title at the point where a performance problem occurred.

Selecting a frame populates the **Element Details** view with the detailed image.  By default, the image will be viewed in "fill" mode, in which the image will be scaled to fit in the **Element Details** window.  Switch the **Video Frame Options** to **None** using the **Display Options** panel to view the image at full size.

![The video frames lane in Timing Captures](pix_new_timing_capture_video_frames_lane.png)

Right clicking on a video frame in the **Range Details** view brings up a context menu that lets you copy the video frame to the clipboard or save it to a .bmp file as shown in the following figure.

![Video frame context menu in the Element Details view](pix_new_timing_capture_video_frame_context_menu.png)

There are some cases in which video frame data cannot be collected.  These include the cases in which no HDMI cable is connected to the console or if the video server has been displayed with the **videoserver** option in [**xbConfig**](../commandlinetools/xbconfig.md).  When this occurs, the video frames checkbox will be disabled in the UI.

<a id="range_details"></a>

### Range Details View

The Range Details View displays a tabular representation of all timing data within a selected time range. Viewing data in a table is convenient for sorting the data based on criteria like start time or duration. The Range Details View also allows you to copy the contents of the table so it can be pasted into other analysis tools like Microsoft Excel.

To select a time range, left-click an area of the timeline and drag to the right while holding the mouse button down. A highlight appears and tracks the range you're selecting. The ribbon across the top of the capture also updates to show you the duration of your selected range. After releasing the mouse button, the Range Details View is populated with the data from all lanes in the range you selected as shown in the following figure.

![Range Details View](pix_new_timing_capture_range_details_overview.png)

A time range can also be specified in various other ways using the options provided on the **Time Range** dropdown.  Options include the ability to enter a time range manually, or to specify a time range as defined by the start and end times of a selected PIX event.

![Time range in the Range Details View](pix_new_timing_capture_range_details_manual_time.png)

PIX places a limit on the amount of data that Range Details can hold. If you select a time range that contains too much data, Range Details prompts you to select a smaller time range.

By default, Range Details displays data for PIX CPU events. Other types of data, such as GPU work, DirectStorage events, memory allocations, and others can be viewed by choosing the type in the drop-down list box in the upper-right corner of the view as shown in the following figure.

![PIX CPU events drop-down list box](pix_new_timing_capture_range_details_data_type.png)

The following topics provide more detail on some of the more complex data types displayed in Range Details:

* Context Switches. [Analyzing stalls and context switches](./pix.md)
* DS Events. [Analyzing DirectStorage performance](./pix.md)
* File IO Events. [Analyzing Win32 file IO performance](./pix.md)
* Allocation Stack Tree and Virtual Memory Allocations. [Analyzing Memory usage and performance in Timing Captures](./pix.md)
* Controller Input Events. [Analyzing Dynamic Latency Input performance](./pix.md)

The contents of the table can be sorted by clicking one or more column headers. To sort by more than one column, hold down the Ctrl key while selecting. When sorting by multiple columns, PIX displays a number in the column that identifies the sort order. In the following figure, the table is sorted first by Start and then by Thread.

![Table sorted first by Start and then by Thread](pix_new_timing_capture_range_details_column_sorting.png)


The Selector pane on the left side of the view can be used to restrict the data displayed in the table to particular lanes. The contents of the Selector pane changes based on the type of data you're viewing. For example, when viewing PIX events, use the Selector pane to filter by threads. When viewing GPU work, use the Selector pane to filter by API Queues.

The colors in the Selector pane and in the table match the colors of the lanes in the timeline. This visualization helps you see the relationships between the data displayed in Range Details and that displayed in the Timeline as shown in the following figure.

![Consistent coloring in the Selector pane and the table](pix_new_timing_capture_range_details_colors.png)

By default, the contents of Range Details remains synchronized with your selection in the timeline. There might be cases where you'd rather synchronize keep the contents of Range Details fixed, regardless of the range you have selected. There may also be times when you' like to synchronize Range Details with something other than a timeline selection, such as a Metrics view selection.  The options for synchronizing the Range Details view are available in the **Time Range** dropdown as shown in the following figure.

![Range Details synchronization options](pix_new_timing_capture_range_details_display_options.png)

<a id="element_details"></a>

### Element Details View

The Element Details View provides detailed data on the currently selected item. The data shown in the Element Details View varies, based on the type of element that's currently selected. For example, Element Details displays data including the thread, start time, duration and number of stalls when a PIX event is selected as shown in the following figure.

![Element Details displaying data](pix_new_timing_capture_element_details.png)

Element Details also includes buttons to graph the duration of the selected element in the Metrics View or to jump to the element in the timeline, if applicable.

<a id="lane_config"></a>

### Lane Configuration panel

Several aspects of how PIX displays data in the Timeline lanes can be configured. For example, the color assigned to the lane, the types of data that are displayed, and the pinning behavior can all be changed either on a temporary or a more permanent basis.

To change the configuration for a single lane, select the gear icon next to the name of the lane. This brings up a panel you can use to change the display settings for that lane as shown in the following figure.

![Panel to change the display settings for a lane](pix_new_timing_capture_basic_lane_config.png)

> [!NOTE]
> Changing lane settings in this way applies only to the current UI session and the current capture. The updated settings aren't preserved if you close and reopen PIX, or switch to a different capture.

PIX supports more permanent changes to the Timeline display settings through the concept of *Configuration*. A Configuration is a group of settings that are applied to all lanes in the Timeline. The settings for the various lane types are configured separately.

Configurations are edited by using the Lane Selector. To open the Selector, select the Lane Selector icon just above the Timeline ribbon as shown in the following figure.

![Lane Selector icon in the Timeline View](pix_new_timing_capture_lane_config.png)

PIX includes three Configurations by default: **Cores pinned and flattened**, **Cores expanded**, and **API Queues pinned**. These default Configurations are oriented around the type of data that's your primary focus when looking at a capture. If your focus is on GPU data, for example, the **API Queues pinned** Configuration is likely the Configuration you'd like to start with.

These built-in Configurations can be edited, and new Configurations can be created. Configurations can also be deleted.

To edit a Configuration, select its name in the drop-down list box and then select **Edit** from the drop-down menu as shown in the following figure.

![Edit a Configuration by using the drop-down menu](pix_new_timing_capture_edit_config.png)

The settings that can be configured are displayed in a dialog box. The settings on the left side of the dialog box control the sort order of lanes in the capture. The settings on the right side of the dialog box control the settings for the various lane types.

![Dialog box showing the settings that can be configured](pix_new_timing_capture_lane_config_dialog.png)

To create a new Configuration, select **New Configuration** from the drop-down menu next to the **Apply** button. The same Configuration editing dialog box appears. You can name your Configuration and customize the various settings.

To switch between Configurations, select the Configuration you'd like to use and then select **Apply**.

To restore the default Configurations to their original state, select the **Restore Defaults** option from the drop-down menu next to the **Apply** button.

PIX retains the Configuration that was in use when you closed a capture or closed PIX itself. The next time you open a capture, the previous Configuration is restored.

The Lane Selector panel also allows you to choose which specific lanes to display, to change the order in which they are displayed, and to specify whether an individual lane should be pinned as shown in the following figure.

![Lane Selector panel customization](pix_new_timing_capture_lane_orders_and_pins.png)

Timeline configurations can be exported from one instance of PIX and imported into another.  See [Saving and Loading PIX Settings](./pix.md) for more information.

<a id="capture_extraction"></a>

## Extracting portions of a capture

Sharing a Timing Capture, or a portion of a capture, is a common workflow in many studios. For example, it may be that one developer focuses on a performance issue that they want another developer to investigate further. Given the size of a long Timing Capture, it might not be practical to easily share the entire file. This also requires the developer who's receiving the file to know exactly where the debugging issue is located in the capture.

To facilitate sharing within a studio, use PIX to extract sections of larger captures. Extracting from a capture creates a new capture that contains only the selected time range. To extract a capture, select a region of time in either the Timeline or the Metrics View, right-click, and then select **Save Selected Range** from the context menu as shown in the following figure.

![Extract a capture](pix_new_timing_capture_extract.png)

A **File Save** dialog box appears, prompting you for the file name of the new, extracted capture. The new capture automatically opens in PIX.

## See also  

 [PIX](../tools\tools-console\pix\gpu/pix-gpu-resources.md)

 [Opening programmatic Timing Captures](./open-offline-timing-captures.md)

 [Analyzing stalls and context swtiches](./pix.md)

 [Analyzing CPU samples](./pix.md)

 [Analyzing DirectStorage performance](./pix.md)

 [Analyzing Win32 file IO performance](./pix.md)

 [Detecting violations of the local storage write limitations](./pix.md)

 [Analyzing memory usage and performance](./pix.md)

 [Analyzing Dynamic Latency Input performance](./pix.md)



