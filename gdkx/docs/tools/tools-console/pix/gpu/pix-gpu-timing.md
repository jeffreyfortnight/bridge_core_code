---
author: aablackm
title: "PIX Bottlenecks"
description: "Describes how timing works in PIX GPU captures."
kindex: pix gpu timing
ms.author: jobrow
ms.topic: article
edited: 00/00/0000
ms.date: '08/01/2022'
permissioned-type: private
---

# PIX GPU Timing

PIX displays timing for every Global ID in the **Events** view. The default is EOP to EOP Duration, and additional timing counters are available by opening the **Event List Counters** panel from the **Events** view toolbar.

![Screenshot of the event list counters panel in PIX](pix-gpu-timing-counters.png)

| Counter | Description|
| --- | --- |
| EOP to EOP Duration | Time from the previous item's EOP (End-of-Pipe) timestamp to this item's EOP timestamp. Work items running in parallel will appear shorter than if they ran in isolation. |
| TOP to EOP Duration | Time from this item's TOP (Top-of-Pipe) timestamp to this item's EOP timestamp. Work items running in parallel will appear longer than if they ran in isolation due to GPU contention. |
| EOP Start Time | The previous item's EOP timestamp. |
| Execution Start Time | This item's TOP timestamp. |


## When is timing collected?
PIX collects timings when analysis is started and occupancy data is collected. Collecting occupancy introduces some profiling overhead, so captures analyzed on Xbox Series X&#124;S consoles have two modes for collecting data. You can toggle between these two modes from the **Events** view and the **Timeline** view.

![Screenshot of the occupancy graph in the timeline view](pix-gpu-timing-occupancy.png)

The default mode collects occupancy data and timing data in a single playback of the capture. The profiling overhead is reported in the **Events** view once the occupancy data has populated. This mode is useful if you want to look at occupancy (waves, threads, VGPRs, LDS, etc.) across the capture.

![Screenshot of the profiling overhead in the events view](pix-gpu-timing-refresh-eventlist.png)

The second mode does not collect occupancy data in order to measure the most accurate timing as possible.

![Screenshot showing that occupancy profiling is disabled in the timeline](pix-gpu-timing-refresh-timeline.png)


## Variations in timing
Various features, such as **Dr. PIX** and **Shader Trace**, play back the capture on the console while enabling or disabling hardware features. This can result in slightly different timings than the **Events** view timings, or from one run to the next, but some slight variation between runs is expected.