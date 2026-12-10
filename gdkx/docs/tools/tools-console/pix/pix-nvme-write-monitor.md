---
author: aablackm
title: "Detecting violations of write limitations for local storage"
description: "Describes how to use PIX to detect when too much data has been written to local storage."
kindex:
- XR-133
- Local storage write limitations
ms.author: stevenpr
ms.topic: article
edited: 01/19/2021
ms.date: '08/01/2022'
permissioned-type: private
---

# Detecting violations of write limitations for local storage

This topic describes how to use PIX to detect when too much data has been written to local storage. Certification requirement XR-133 restricts the amount of data that can be written to local storage over a period of time on Xbox Series consoles.   A violation of this requirement occurs if a title writes more than 1 GB of data in a rolling 5-minute window. You can use PIX [Timing Captures](./new-timing-captures.md) to determine whether your title violated the local-storage write limitations. If a Timing Capture was created with the File accesses check box selected, the Capture contains data on file writes that you can use to determine what the title was writing when the violation occurred.

The Metrics, Timeline, and Range Details views display information about local-storage write violations.

The Metrics view includes two useful counters in the Selector panel under the Title Writes Windows category.

- Use **Bytes remaining** to determine how much of the quota remains in the 5-minute window.
- Use **Bytes written** to determine how much data has been written in the preceding 5 minutes.

A local-storage write violation occurs whenever the value of the Bytes remaining counter reaches zero, as shown at the highlighted point in figure 1.

**Figure 1.   Using the Title Writes Window counters.**  

![Screenshot that shows the Title Writes Window counters in the Metrics view](pix-timing-capture-write-monitor-metrics.png)

To go to a violation in the **Timeline** view, select a range of time in which the violation occurred. From the context menu, select **Zoom Timeline View to Selected Range** (figure 2).

**Figure 2.   Zooming to a violation in the Timeline view.**  

![Screenshot that shows selection of a time range and the menu choice to zoom to that range](pix-timing-capture-=write-monitor-nav-timeline.png)

In the Timeline view, violations appear in a lane named Write monitor. When you hover over a box that represents a violation, a tooltip indicates the amount of time the title exceeded the local-storage write limits. Selecting a violation populates the Element Details view with details about the violation. Figure 3 shows a violation in the Write monitor lane. Immediately above the Write monitor lane is the lane for file accesses on T:, the temporary local-storage drive. In this case, writes to the file named *writefile.dat* appear to be related to the violation.

**Figure 3.   A local-storage write violation in the Timeline view.**  

![Screenshot that shows a local-storage write violation and concurrent lanes in the Timeline view](pix-timing-capture-write-monitor-timeline-violation.png)

You can also use the **Range Details** view to find violations. Select a region of time. From **Items to Show**, select **Scheduler** to populate the table with data on specific violations (figure 4).

**Figure 4.   Showing local-storage write violations in the Range Details view.**  

![Screenshot that shows a local-storage write violation in the Range Details view](pix-timing-capture-write-monitor-range-details-violation.png)

> [!NOTE]
> Violations are currently shown in the **Range Details** view when you select **Scheduler** in **Items to Show**. In an upcoming release of the Microsoft Game Development Kit (GDK), local-storage write violations and GPU scheduler data will be shown separately.

## See also

[Local Storage on Xbox Consoles](../../../features/console/storage/local-storage.md)  
[Analyzing Direct Storage and Win32 file IO performance](./fileio-performance.md)  
[PIX](../tools\tools-console\pix\gpu/pix-gpu-resources.md)  


