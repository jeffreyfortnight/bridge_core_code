---
author: stevenjpr
title: "Analyzing the critical path for a PIX event using Timing Captures"
description: "Describes how to use PIX Timing Captures to determine the critical path for a PIX event."
ms.assetid: 51c96aba-250e-295f-4488-eb5c72b44539
kindex:
- PIX Event
- critical path
ms.author: stevenpr
ms.topic: article
edited: 00/00/0000
ms.date: '08/01/2022'
permissioned-type: private
---

# Analyzing the critical path for a PIX event using Timing Captures

PIX analyzes the context switch data collected during a [Timing Capture](./new-timing-captures.md) to compute the critical path for a selected PIX event.  The critical path is the series of PIX events and dependencies that, if shortened, would reduce the overall duration of the selected event.

The following figure shows a PIX event named *MainLoop 17864* that contains a significant amount of stalled time in the middle of the event.

![A PIX event with a significant stall](pix_critical_path_stalled_event.png)

By computing the critical path, PIX provides the information needed to reduce the amount of stalled time within the event, or to eliminate it altogether.  To compute the critical path, right click on a PIX event and choose **Calculate Critical Path for Selected PIX Event** from the contenxt menu as shown in the following figure.  The critical path may only be computed for one event at a time.

![The context menu item for creating the critical path for a PIX event](pix_critical_path_context_menu.png)

PIX displays the critical path for the event in a new lane named *Critical Path:* followed by the name of the event.  The critical path lane fills in the stalled time with information about which PIX events, threads, and cores were executing during that time, thus contributing to the stall.  Information about context switches and readying events causing the dependencies between events is provided.  CPU samples can also be used to determine what was running if the set of PIX events doesn't provide enough context.  The following critical path lane shows that one instance of the *Loader::Process* event and several instances of the *TaskWrapper* event ran during the time in which *MainLoop 17864* was stalled.

![The critical path lane for event MainLoop 17864](pix_critical_path_lane_overview.png)

Viewing the thread and core information at the top of the critical path lane makes it easy to see how the critical path jumps between threads and the cores they run on.

![Thead and core information at the top of the critical path pane](pix_critical_path_lane_threads%20and%20cores.png)

The critical path lane includes context switch and readying event data that can be used to determine what caused the various events to run.  This information, along with the data displayed in tooltips, can also be used to determine why the events ran in the order they did.

In the following figure, the timeline has been zoomed in to see what caused the *Loader::Process* event to start running.  Selecting the readying event at the end of a fragment of *MainLoop 17864* populates the **Element Details** view with a description of the event, including the relevant callstacks.  A correlation arrow is also drawn.  In this case, *Loader::Process* started to run because it was readied by *Main Loop 17864*.  Hovering over the thread indicator at the top of the critical path lane displays a tooltip that provides additional information about the thread on which *LoaderProcess* is running, including it's name and priority.

![Analyzing a readying event in the critical path lane](pix_critical_path_lane_example1.png)

As a further example, consider the sequence towards the end of *MainLoop 17864* in which the execution of *Loader::Process* ends followed by a series of *TaskWrapper* events and a single *DoneWorking* event before *MainLoop 17864* completes.

Selecting the context switches that cause the *TaskWrapper* series of events and the *DoneWorking* event to run, shows that both of the threads these events are running on were readied by the thread *Loader* thread as shown in the following figure.

![The context switch that causes the first worker thread to run](pix_critical_path_lane_example2_context_switch1.png)

![The context switch that causes the second worker thread to run](pix_critical_path_lane_example2_context_switch2.png)

Even though the series of *TaskWrapper* events the *DoneWorking* event run on different threads, the critical path lane shows them running in sequence, rather than in parallel.  The tooltips that are displayed while hovering over the thread indicators describe why the two threads weren't able to both run at the same time.  In this case, the reason is core contention.  Both threads run on Core 4 and have the same priority (8).  Thus core contention is the reason these events get serialized.  Adjusting either the core assignments or the thread priorities would allow this critical path to be shortened.

![Core contention causes events to run in a sequence rather than in parallel](pix_critical_path_lane_example2_core_contention.png)

Only one critical path lane will be created.  If a critical path lane already exists, and the option to analyze the critical path for a different event is selected, the contents of the existing critical path event will be replaced with the critical path data for the new event.

The critical path lane will often appear at the bottom of the **Timeline** view when first created.  The [Lane Configuration](new-timing-captures.md#lane_config) panel can be used to move the lane further up, to pin it at the top and so on.

## See also  

[Timing Captures](./new-timing-captures.md)  

[PIX](../tools\tools-console\pix\gpu/pix-gpu-resources.md)


