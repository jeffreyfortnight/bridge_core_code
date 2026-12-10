---
author: stevenjpr
title: "Timing Captures Metrics View"
description: "Describes the Metrics View in PIX Timing Captures."
kindex:
- Metrics view
ms.author: stevenpr
ms.topic: article
edited: 10/17/2019
ms.date: '08/01/2022'
permissioned-type: private
---

# The Metrics View in PIX Timing Captures

The Metrics View is a graphical tool that helps you analyze large volumes of data to quickly find areas of interest as they relate to performance, such as outliers in frame time or unexpected memory allocations.  Correlations can also be drawn between different portions of your title, and between your title and the system.

For a video walkthrough, see [The Metrics View in PIX Timing Captures](https://www.youtube.com/embed/jMKNU0FLdyQ).

Various types of data can be graphed in the Metrics View, including the duration, execution and stalled time of CPU PIX events, the duration of GPU PIX events, the values of counters reported through [PIXReportCounter](../../../reference/tools/pix3/functions/pixreportcounter.md), and the values of various system-defined counters.

The default Metrics layout consists of the following view and panels:
* Metrics view graph and histogram
* [Selector panel](#selector_panel)
* [Active Metrics panel](#active_metrics_panel)
* [Metric Details panel](#active_metrics_panel)


![The views and panels in the default Metrics layout](pix-metrics-view-default-layout.png)

The Metrics View can be accessed in a few different ways. First, various places in the [Timeline](new-timing-captures.md#timeline_view) allow you to graph the duration of a PIX event in the Metrics View. The context menus in the Thread lanes, Core lanes, and Range Details provide this capability as does the **Graph in Metric View** button in [Element Details](new-timing-captures.md#element_details). When one of these options is chosen, the focus switches to the Metrics View and the duration of the selected PIX event is graphed.

The Metrics View can also be accessed by directly selecting the Metrics tab in a Timing Capture. When accessing the Metrics View in this way, the Metrics to graph are added by using the [Selector panel](#selector_panel) at the right side of the view.

Metrics added to the graph using either the [Timeline](new-timing-captures.md#timeline_view) or the [Selector panel](#selector_panel) are considered "active" metrics.  The list of active metrics is displayed in the [Active Metrics panel](#active_metrics_panel) located at the bottom of the view.  The [Metric Details panel](#active_metrics_panel) is used in conjunction with the [Active Metrics panel](#active_metrics_panel) to customize various aspects of how a metric is graphed, including it's line style and color.  Performance budgets for each metric can also be defined using the [Metric Details panel](#active_metrics_panel).

The x-axis in the Metrics View represents time. The ribbon across the top of the view marks time from the beginning of the capture to the end.

The y-axis is the value of the currently selected metric. The units on the y-axis vary, based on the type of data you're graphing. For example, when graphing a counter such as CPU Busy%, the units are percentages. When graphing the duration, execution or stalled time of a PIX event, the units are nanoseconds by default.  

When hovering over a metric in the graph, a tooltip is displayed that shows the name of the metric, the values of the x and y axes, and other statistics such as the minimum, maximum and average values.

![Tooltip shown while hovering over a metric](pix_new_timing_capture_metrics_view_graph.png)

Tooltips can be pinned using the context menu.  Pinning tooltips makes it easier to compare the values from multiple points simultaneously.

![Pinning a tooltip in the Metrics View](pix_new_timing_capture_metrics_view_pinned_tooltip.png)

If multiple metrics are graphed, and some of those metrics have different units, the names of the various units are displayed in a panel on the left hand side of the view.  The following figure graphs three metrics with different units: nanoseconds (ns), percentage (%) and bytes (B).  Selecting a unit box updates the graph's y axis to the min and max values for that unit.  Hovering over a metric in the graph, or in the [**Active Metrics**](#active_metrics_panel) panel, also updates the min and max values for the y axis.  For example, while hovering over the **CPU 1** metric in the following figure, the y axis is updated to match the y axis values for that metric (between 0 and 100).

![Graphing metrics that have different units](pix_new_timing_capture_metrics_view_graph_multiple_units.png)

The display units for PIX events and for all memory-related metrics can be customized.  For example, the duration, execution and stalled time for PIX events can be graphed in milliseconds instead of the default nanoseconds.  To change the display units, select the gear icon next to the name of the units on the y axis.

![Changing the display units in the Metrics View graph](pix_new_timing_capture_metrics_view_change_graph_units.png)

The Metrics View provides the ability to zoom in and out using Ctrl-mouse wheel button in the same way that the Timeline does. Also, a context menu is provided that allows you to zoom the Metrics View to a selected range, or to zoom the Timeline to a selected range as shown in the following figure.

![Zoom the Metrics View to a selected range or zoom the Timeline](pix_new_timing_capture_metrics_view_context_menu.png)

A typical use of the Metrics View is to find areas of interest by using the graph, and then zoom the Timeline to that range to see more detail about what's happening in your title at that point in time.

## Graphing the duration, execution and stalled time of PIX CPU events

When a PIX CPU event is added to the [Active Metrics Panel](#active_metrics_panel), the duration of the event is graphed by default.  The duration is the amount of time taken from the time the event started running until the time the event stopped running.  This time includes any time that the event was not running due to a context switch.  The amount of time the event was not running is the stalled time.  The duration minus the stalled time is the execution time, or the amount of time the code in the event itself ran.

The execution time and stalled time can be graphed in addition to the duration.  Graph the stalled or execution time by expanding the row containing the name of the event in the [Active Metrics Panel](#active_metrics_panel) as shown in the following figure.

![Graphing the execution and stalled time or a PIX CPU event](pix_new_timing_capture_metrics_view_execution_time.png)

<a id="metrics_view_histogram"></a>

## The Metrics View Histogram

When a metric is graphed, a histogram is created that shows the distribution of the values of the metric over the duration of the capture.  The histogram is oriented vertically and displayed to the right of the graph.  The following figure shows a metric whose duration values largely fall into two distinct groups.  Hovering over a bucket in the histogram displays a tooltip showing the number of points near the durations represented by the bucket.

![The Metrics view histogram](pix_new_timing_capture_metrics_view_histogram.png)

Right clicking on a histogram bucket displays a context menu with a **Goto ...** option.  **Goto ...** is used to navigate to the [Timeline view](new-timing-captures.md#timeline_view) from the histogram.  Right clicking on a histogram bucket and selecting **Goto ...** will navigate the timeline to the point in time in which one of the events in the selected bucket was running.

![The Metrics view histogram context menu](pix_new_timing_capture_metrics_view_histogram_context_menu.png)

A portion of the histogram can be selected by clicking and dragging the mouse.  When a portion of the histogram is selected in this way, the **Metrics** graph is updated to include only the points in the selected region.  The selected portion of the histogram can also be dragged up and down.  The **Metrics** graph is updated accordingly.

![Selecting a portion of the Metrics view histogram](pix_new_timing_capture_metrics_view_histogram_select_portion.png)


<a id="selector_panel"></a>

## The Selector panel

The Selector panel is used to choose the set of events and counters to graph. The available Metrics are grouped into four categories: Counters, Derived System Metrics, PIX CPU Events, and PIX GPU Events. Title-defined counters (created through calls to [PIXReportCounter](../../../reference/tools/pix3/functions/pixreportcounter.md)) are under the **Title Custom** node in the Counters group. The other Metrics in the Counters group are the same counters that are available for graphing in [System Monitor](./pix.md).  The Metrics in the **Derived System Metrics** are values that PIX computed as the capture was running.  PIX computes various metrics related to cpu usage, memory, file io, and D3D API object usage.

To graph counters, either find the counter you want to graph by expanding the Counters tree or by typing the name (or partial name) of the counter you want in the filter bar at the top of the panel. After you've found the Counters you'd like to graph, select the check box next to the name of the counter with either the mouse or the spacebar to add it to the graph as shown in the following figure.

![Metrics View counter](pix_new_timing_capture_metrics_view_counters.png)

By default, the Selector panel shows only the top level PIX CPU and PIX GPU events.  The rest are hidden by default.  The potential for a large number of PIX events makes it impractical to list them all by default from a UI navigation perspective. The easiest way to find particular PIX events that aren't at the top level is to use the filter bar at the top of the panel. After entering your search text and selecting Enter, the Selector panel is populated with all events and counters that matched the search criteria. The following figure shows set the of events that were found when searching for the string **RunSimulation**.

![The CPU events that were found for the string AppController](pix_new_timing_capture_metrics_view_filter.png)

Select the check box next to the name of the events you'd like to graph. Clearing the check box causes an event to be removed from the graph.

Selecting the **Show all** check box next to CPU or GPU Events displays the full set of events available to graph.

<a id="consolidated_events"></a>

### Consolidated Events

A common practice is to name the PIX events that represent a frame of CPU work (or any other repeated set of work) with a sequential number pattern, as shown in the following figure:

![PIX events named with the Frame * pattern](pix_new_timing_capture_metrics_view_frame_star_pattern.png)

In this case, using the Metrics View to analyze an individual frame event isn't useful, but analyzing the set of events as a group can be used to find outliers in frame time.  

When populating the Selector panel, PIX uses a set of regular expressions to look for events whose names follow the pattern described by a regular expression.  Events that fit a pattern are grouped, or consolidated.  The individual events that fit the patterns are treated as the same event for purposes of graphing and analysis.

PIX has two built-in regular expressions.  Additional regular expressions can be defined by the developer.

The first built-in regular expression matches events that start with the same string, followed by one or more spaces, followed by a number.  For example, from the picture above, the events "Frame 334", "Frame 335", "Frame 336" and so on, will be consolidated and graphed as a single event in the Metrics view.

The second built-in regular expression allows for the number at the end of the pattern to be either an integer or a decimal number.  If the number is a decimal, it must have values on both sides of the ".".  For example, the events "Render 10.987" and "Render 12.789" would be consolidated.

The consolidated events are shown in a separate node in the Selector panel tree under *PIX CPU Events* and *PIX GPU Events*, as shown in the following figure.

![The Consolidated Events node in the Selector panel](pix_new_timing_capture_metrics_view_consolidated_events.png)

Clicking the checkbox next to a consolidated event will add the group of events to the [Active Metrics](#active_metrics_panel) panel just as with a standard event.  Hovering over a point in the graph will show the name of the underlying event, as shown in the following figure.

![A consolidated event in the Metrics view](pix_new_timing_capture_metrics_view_consolidated_event_graph.png)

The consolidating of events also occurs when the Metrics View is navigated to from the [Timeline view](new-timing-captures.md#timeline_view).  In the following picture, graphing the event *MainLoop 7769*, which matches the consolidation pattern, will cause the consolidated event *MainLoop \** to be added to the [Active Metrics](#active_metrics_panel) panel.

![Graphing a consolidated event from the Timeline](pix_new_timing_capture_metrics_view_consolidated_event_timeline.png)

#### Defining Custom Regular Expressions

Custom regular expressions can be defined if the two built-in regular expressions do not result in the event groupings you expect.  Use the **Consolidated Events Editor** to define custom regular expressions.  Access the editor by clicking the **Open Consolidated Event Editor** hyperlink under the **Consolidated Events** node in the **Selection Panel**.

![Accessing the Consolidated Events Edtior](pix_new_timing_capture_metrics_view_consolidated_events_button.png)

The regular expressions are listed in the **Consolidated Event Definitions**  list box.  The two built in regular expressions, *Regex for Whole Number Increments* and *Regex for Whole Number with Decimal Increments* are the first two in the list.  Expanding a regular expression displays the consolidated events that are created as a result of the regular expression.

![The Consolidated Events Edtior](pix_new_timing_capture_metrics_view_consolidated_events_editor.png)

Use the **Add New Search Pattern** hyperlink to create a new regular expression.  Enter a name, the regular expression itself, and a grouping pattern in the corresponding edit boxes.  The grouping pattern is the part of the regular expression that changes as the regular expression is being evaluated.  PIX uses the regular expression classes from the .Net Framework to process the expressions.  See the [Regular Expression Quick Reference](/dotnet/standard/base-types/regular-expression-language-quick-reference) for guidance when writing regular expressions.  PIX will group both *PIX CPU events* and *PIX GPU events* separately when regular expressions are evaluated.

Its common to use the same string for an event name on multiple threads or API Queues.  For example, you may use an event named *Frame 456* to identify a frame on your main thread, then also use the same event name on your worker threads to identify which tasks go with that frame.  In this case, consolidating all events that follow the same pattern across all threads into a single event for purposes of graphing in the metrics view isn't useful.  Checking the **Consolidate by Container** checkbox causes PIX to scope the consolidation to the events on each thread or API Queue.

Click the **Preview** button to populate the **Preview Events** list with the consolidated events that will be created as a result of applying the regular expression.  A warning is displayed if the regular expression is malformed, or results in no events being consolidated.  An event is only a candidate for consolidation if it appears exactly one time in the capture.

Expanding a consolidated event will list the individual events that are grouped to create the event.

Regular expressions can be exported from one instance of PIX and imported into another instance using the [**Settings UI**](./pix.md).

> [!NOTE]
> In versions of PIX prior to June 2023, the **Settings** tab included settings to disable consolidated events, or to group consolidated events by thread.  These settings have now been replaced by the presence (or absence) of the two built-in regular expressions and the **Consolidate by Thread** checkbox in the **Consolidated Events Editor**.

<a id="active_metrics_panel"></a>

## The Active Metrics and Metric Details panels

The **Active Metrics Panel** lists all metrics that have been added to the graph from either the **Selector** panel or the **Timeline** view.  The table of graphed metrics includes a checkbox that can be used to toggle whether a given metric is currently graphed.  When a metric is selected in the **Active Metrics Panel**, the **Metric Details panel** is populated with a set of data and controls that can be used to customize the following aspects of how a metric is graphed:

* line style
* color
* aggregation mode
* minimum and maximum values of the y-axis
* performance budgets

In addition to supporting these customizations, the **Metric Details panel** can also be used to view various statistics about a metric, both across the capture and for a selected time range.  

Given the volume of available metrics in a typical title, grouping all active metrics together in a single table makes it easier to manage the set of metrics that are currently graphed.

![The Active Metrics panel](pix_new_timing_capture_active%20metrics_panel.png)

Use the checkbox to the left of a metric to toggle the graph state.  Pressing the spacebar while a row is selected also toggles the graph state.  The up and down arrow keys can be used to navigate between rows.

Use the trash can icon to remove a metric from the active metrics panel.

Ctrl-A will select all metrics in the table.  Using Ctrl-A along with the space bar or delete key is a fast way to toggle the graph state or remove all metrics.  The context menu in the **Active Metrics** panel can also be used to quickly graph or ungraph all metrics.

![Graphing and Ungraphing all metrics in the Active Metrics panel](pix_new_timing_capture_active%20metrics_panel_graph_ungraph_all.png)

### Aggregation Mode

Depending on the volume of data in the capture, the Metrics View may not be able to draw a single point for every value of a metric that was captured.  When this occurs, a number of data points will be aggregated together. The tooltip will include the number of points that have been aggregated.

By default, the maximum value of the aggregated metrics will be graphed.  This aggregation mode can be changed using the **Aggregation** dropdown on the **Graph** tab of the **Metric Details Panel** as shown in the following figure.

![Tooltip showing the number of points that have been aggregated](pix_new_timing_capture_metrics_view_graph_agg.png)

### Customizing the minimum and maximum values for the y-axis

In most cases, the default min and max values of the y-axis are the minimum and maximum values for the metric as seen over the duration of the capture.  However, there are some cases, such as *CPU % Busy*, in which the default minimum and maximum values are known ahead of time.  In these cases, the min and max values of the y-axis are fixed.  In the CPU % Busy example, the default min and max values would be 0 and 100 respectively.  

The default min and max values of the y-axis are also influenced by the set of graphed counters that have the same units.  In this case, the min value is the minimum value from across all of the metrics and the max value is the maximum value from across all metrics.  

There are cases in which the default min and max values for the y-axis may not be optimal.  One such example occurs when the ranges of two or more graphed metrics differ significantly.  In this case, the default min and max y-axis may make it impossible to differentiate individual values for some of the metrics.  In the following figure, the graph of the *Frame (GameThread)* metric is easily readable, but the graph of the *BasePass_ViewExtensions* metric appears as a single line at the bottom of the graph.

![Graphing metrics with significantly different ranges of values](pix_new_timing_capture_metrics_view_yaxis_different.png)

The min and max values of the y-axis can be customized for each metric to make analysis easier in cases like this.  To customize the y-axis, start by selecting a metric in the **Active Metrics Panel**.  The min and max values of the y-axis can then be customized using either the mouse wheel or by entering the values manually in the **Metric Details Panel**.  To customize the y-axis using the mouse, hold down the Shift key, then use the mouse wheel to zoom in and out.  Note that changing the y-axis using the mouse wheel also works in the [histogram control](#metrics_view_histogram).

 To enter the min and max values for the y-axis manually, uncheck the **Y-Axis Auto fit** checkbox on the **Graph** tab of the **Metric Details Panel**.  Doing so causes the **Y-axis min** and **Y-axis max** fields to be editable.  Enter the custom values directly in the edit boxes.  In the following figure, the max y-axis value for *BasePass_ViewExtensions* has been customized such that the graph for that metric is now readable alongside the graph for *Frame (GameThread)*.

![Customizing the min and max y axis values for a metric](pix_new_timing_capture_metrics_view_yaxis_custom.png)

When the y-axis is customized by unchecking the **Y-Axis Auto Fit** checkbox, a new unit box is added to the panel on the left hand side of the graph.  The unit box includes the name of the metric for which the custom y-axis values apply, thereby making it easier to discover which customized y-axis values apply to which metric when several have been customized.

![A unit box for a metric with a customized y axis](pix_new_timing_capture_metrics_view_yaxis_custom_unit_box.png)

Select the **Y-Axis Auto fit** checkbox to restore the default min and max y-axis values for a metric.

<a id="metrics_view_budgets"></a>

### Specifying performance budgets

Performance budget lines in the Metrics View make it easy to quickly find points in the graph that are over their budget.  Performance budgets can be specified for any metric.  Budgets are often assigned for a variety of scenarios, including frame time, the amount of time a particular subsystem is allowed to run per-frame, or to help track memory usage.

The set of budgets for a metric are specified using the **Budgets** tab on the **Metric Details Panel**.  Budgets are drawn as horizontal lines in the graph.  The following example shows a budget for a PIX event named *OctagonFloor*.  The points above the line are those that have exceeded the performance budget.

![A performance budget line for a pix event in the Metrics View](pix-metrics-view-event-budget.png)

Some metrics, such as **Total Used Memory**, have pre-defined budgets.  In the case of **Total Used Memory** these budgets identify the amount of title memory for each retail console. These budgets make it easy to determine when the memory budget for a particular console type has been exceeded.  For example, in the following figure, the budget line makes it easy to see the point in time when the memory budget for an Xbox Series S (Lockhart) console has been exceeded.

![A memory budget line for an Xbox Series X console](pix-metrics-view-memory-budget-line.png)

To create a new budget, click on the **+** button on the **Budgets** tab of the **Metric Details Panel**.  A set of controls are provided to name the budget group and the individual budgets, customize line colors, enter the value for each budget, and specify whether or not markers should be drawn in the graph for points that are above or below the budget.  The units for the budget match the units for the type of Metric for which the budget is defined.

![Creating a budget using the Metric Details panel](pix-metrics-view-create-budget.png)

The drawing of the budget lines can be toggled using the graph control next to the name of the metric in the **Active Metrics Panel**

![Toggling the drawing of budget lines in the Metrics view](pix-metrics-view-toggle-budgets.png)  

If the value of the **Markers** dropdown for a budget is either *Above* or *Below*, annotations are added to the graph that highlight the points that fall above or below the budget line.  The **Stats** tab of the **Metric Details** panel provides a list of the values and timestamps for all points outside of the budget.  The timestamps in the table are hyperlinks.  Clicking a hyperlink navigates to a section of the [**Timeline view**](new-timing-captures.md#timeline_view) that contains that point.

![Budget statistics in the Metric Details panel](pix-metrics-view-budget-stats.png)

The contents and state of both the **Active Metrics Panel** and **Metric Details Panel** are preserved across captures and across instances of PIX.  If a capture is opened for which a metric doesn't apply (a pix event that doesn't exist, for example) that metric is removed from the **Active Metrics Panel**

## Exporting data from the Metrics view

The Metrics view supports exporting data for analysis in other tools such as Microsoft Excel.  Data is exported in csv format.  The values for all points of the currently graphed metrics are exported.  Use the context menu to export the graphed data.

![Exporting data from the Metrics view](pix-metrics-view-export-menu.png)

If no time range is selected in the graph, **Export graphed metrics...** will export data for the entire capture.

The points for each metric are exported in time order.  Columns in the csv file include the metric's name, and the timestamp and value for each point.

![A csv file of metric data exported from the Metrics view](pix-metrics-view-export-csv-data.png)

If the points for multiple metrics are exported, the data for each metric is kept in a contiguous set of rows in the csv file, with the data for a given metric following the data for the previous metric.

<a id="metrics_view_configs"></a>

## Creating and managing Metrics View configurations

The set of currently graphed metrics, along with their display properties, can be saved as a Metrics View configuration.  Creating configurations makes it easier to switch between groups of metrics that are commonly graphed together.  For example, one configuration could be created for a set of physics metrics, and another configuraton created for a set of audio metrics.  The **Configurations** dropdown in the upper left corner of the Metrics View can be used to switch between configurations.

Use the **Save as...** menu option next to the **Apply** button to save the state of the Metrics view as a configuration.

![Saving the state of the Metrics view as a configuration](pix-metrics-view-config-save-menu.png)

Enter a name for the state in the dialog. 

![The dialog used to save a Metrics View configuration](pix-metrics-view-config-save-dialog.png)

The **Configurations** dropdown can be used to switch between configurations.  Select the desired configuration from the dropdown and click **Apply**. 

![Selecting a Metrics View configuration](pix-metrics-view-config-select-config.png)

Metrics view configurations can be exported from one instance of PIX and imported into another.  See [Saving and Loading PIX Settings](./pix.md) for more information.

## See also  

 [PIX](../tools\tools-console\pix\gpu/pix-gpu-resources.md)

 [PIX Timing Captures](./new-timing-captures.md)


