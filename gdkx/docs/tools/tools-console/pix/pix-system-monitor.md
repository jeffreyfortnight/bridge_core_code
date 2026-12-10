---
author: aablackm
title: "System Monitor"
description: "Describes how the PIX System Monitor allows for real-time profiling of a title by viewing counter data live as it's streamed off the console. System Monitor is part of the default Xbox Connection layout."
kindex: System Monitor (PIX)
ms.author: stevenpr
ms.topic: article
edited: '08/29/2019'
ms.date: '08/01/2022'
permissioned-type: private
---

# System Monitor

PIX System Monitor allows for real-time profiling of a title by viewing counter data live as it's streamed off the console. System Monitor is part of the default Xbox Connection layout. Counter collection can be started and stopped while PIX is attached to the title.

The available counters are grouped by category and are listed in the Counters tab. Each counter within the tab has a description that can be viewed by hovering over its name.

![Tab descriptions viewed by hovering over a name](pix-sysmon.png)   

Counters can be added to individual graphs. Drag the name of the counter from the Counters list, and then drop it over the graph you'd like the counter added to. Counters can be removed from a graph. Drag the name of the counter from the graph's list, and then drop it back on the Counters list to the right.

In addition to the graphs that System Monitor displays by default, you can create new graphs by dragging any counter name onto the box labeled **Drag a counter here to create a new graph**. To remove a graph from the view, select the X just above the graph.

In addition to the counters that are provided by the Xbox operating systems, a title can also add its own custom counters to the list to be graphed in System Monitor. For more information about adding custom counters, see the [PIXReportCounter](../../../reference/tools/pix3/functions/pixreportcounter.md) API. Custom counters appear under the **Title Custom** category in the Counters list.

![Custom counters](pix-sysmon-custom.png)

By default, each graph has columns for line color, counter name, the most recently collected counter value, and a checkbox that can be used to toggle the graphing of the counter.  Select *Show All Columns* to add additional columns to the graph.  These columns display additional statistics about the counter, along with the ability to customize the minimum and maximum values for the y-axis.  Uncheck the *Auto Fit* checkbox and enter values in the *Y-min* and *Y-max* fields to customize the y-axis.

![Add Gizmo](pix-sysmon-gizmos.png)

The data displayed in a graph can be copied for export to other programs for addition analysis, such as Microsoft Excel. To place the data from the graph onto the clipboard, right-click a graph and select **Copy Graph Data**.

## See also

[PIX](../tools\tools-console\pix\gpu/pix-gpu-resources.md)

[Title Performance Overlay](../titleperfoverlay/titleperfoverlay.md)


