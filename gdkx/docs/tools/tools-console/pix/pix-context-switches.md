---
author: aablackm
title: "Analyzing stalls and context switches"
description: "Describes how to use PIX to analyze stalls and context switches."
ms.assetid: 51c96aba-250e-295f-4488-eb5c72b44539
kindex:
- CPU stall
- context switch
- thread affinity
- thread priority
ms.author: stevenpr
ms.topic: article
edited: 01/19/2021
ms.date: '08/01/2022'
permissioned-type: private
---

# Analyzing stalls and context switches in Timing Captures

This topic describes how to use PIX to analyze stalls and context switches. A context switch occurs when a CPU core switches from executing code on one thread to executing code on a different thread or going idle. When the OS switches a thread that's running on a CPU, it must save and restore state both for the thread that's being switched out and for the thread that is being switched in. This state, or context, includes data such as the current values of all registers and the program counter. Saving and restoring this state is expensive from a performance perspective, so reducing the overall number of context switches is often key to achieving predictable, consistent frame times.

For a video walkthrough, see [Thread Dependency for PIX](https://www.youtube.com/embed/QzOsAic-GD4).

Context switches can happen for various reasons, such as a thread waiting on a synchronization object or the OS scheduler determining that a thread's quantum has expired (and another thread is ready to run on that core).

Timing Captures in PIX have several features to help you determine when context switches occur and to analyze what caused each switch.

## Collecting context switch data

To analyze context switches, you need to collect call stacks for each context switch. To collect call stacks, ensure that the **Callstacks on context switches** check box is selected (figure 1) before starting a capture. The check box is selected by default.

**Figure 1.   The Options pane for Start Timing Capture.**  

![Screenshot that shows the location of the Callstacks on context switches check box in the Options pane for Start Timing Capture](pix_newtiming_capture_cswitch_callstacks_option.png)

When Callstacks on context switches is selected, you also have the option to collect call stacks on the ready thread. If you're familiar with how your threads interact, you might be able to perform your analysis without call stacks for the ready thread. If that's the case, you can reduce the runtime overhead of taking a Timing Capture by not collecting these call stacks.

## Finding stalls and context switches

By default, context switches are displayed as small, vertical red lines in the thread and core lanes in the Timeline. Periods of time when a thread isn't running, known as *unscheduled thread time* or *stalls*, are drawn by default by using a cross-hatched pattern. Every stall is bordered by a context switch out at the beginning and a context switch back in at the end. The default visualization for context switches and stalls is shown in figure 2.

**Figure 2.   Default visualization of context switches and stalls.**  

![Annotated screenshot that shows the default visualization of context switches and stalls](pix_new_timing_capture_core_lane_cswitch.png)

If you're looking at a Timing Capture specifically to find and analyze context switches, you can change the default visualization so that the switches are easier to see. Use the **Bold Context Switches** option in the lane configuration pane to extend the vertical red lines that identify a context switch to the full height of the thread or core lane (figure 3).

**Figure 3.   Location and effect of Bold Context Switches option.**  

![Screenshot that shows the location and effect of the Bold Context Switches option](pix_new_timing_capture_bold_cswitch.png)

To quickly identify the stalls and context switches that occur during the execution of a PIX event, select the event in the **Timeline** or **Range Details** view. The information in the **Element Details** view includes a list of all the stalls in the order they occurred. For example, figure 4 shows an instance of an event named `UpdatePlayerArmor` that had eight stalls.

**Figure 4.   Displaying stalls for a selected event.**  

![Screenshot that shows an event selected in the Timeline view and a list of stalls in the Element Details pane](pix_new_timing_capture_cswitch_event_element_details.png)

Context switches also appear in the **Range Details** view. To see a list of all context switches in a time period, open the **Items to show** drop-down menu, and then select **Context switches**. To exclude specific cores from the list of context switches, use the **Selector** panel on the left side of the view (figure 5).

**Figure 5.   Context switches in the Range Details view.**  

![Screenshot that shows details about context switches in the Range Details view](pix_new_timing_capture_cswitch_range_details.png)

## Analyzing stalls and context switches

Selecting a context switch in the Timeline or Range Details view populates the Element Details view with information about the context switch. Element Details shows the core in which the switch occurred, the time at which the switch occurred, and the call stacks for the thread that was running before the switch and the thread (if any) that was running after the switch. Thread affinity and priority data for each thread is also displayed. Figure 6 shows that a call from a title's `AppMain` thread to the Win32 API `ReadFile` caused a context switch. After the call, `AppMain` transitioned from running to Idle.

**Figure 6.   Details of a context switch.**  

![Screenshot that shows details of a context switch](pix_new_timing_capture_cswitch_element_details.png)

If a thread begins to run because of an action that occurred on another thread, information from the readying thread is displayed in both the Timeline and Element Details views. The context switch in figure 7 shows that Core 0 goes from Idle to executing thread `AppMain` and that `AppMain` was readied by a thread named `Worker`. The Element Details view includes the call stack for the readying thread, the readying time, and the readying reason. In the Timeline, an arrow extends from the readying thread (`Worker`) to the thread that's now running (`AppMain`).

**Figure 7.   Details of a readying thread.**  

![Screenshot that shows information about the readying thread for a context switch](pix_new_timing_capture_cswitch_readythread.png)

If a context switch involves a non-title process, PIX shows the process name and ID in Element Details. Figure 8, from a PIX on Windows capture, shows that Core 0 switched from running the non-title process *devenv.exe* to running a title thread named `AP1`. In this case, the wait reason indicates that this switch occurred because of the operating system's thread scheduler.

**Figure 8.   Details of a context switch out of a non-title process.**  

![Screenshot that shows a context switch that involves another process](pix_new_timing_capture_cswitch_otherproc.png)

You're not limited to selecting individual context switches. You can select an entire stall to gain quick access to all three related call stacks: the call stack on the switch out, the call stack on the switch back in, and the call stack of the readying thread, if any. These call stacks are shown in Element Details along with other information about the stall, including its duration (figure 9).

**Figure 9.   Details of a selected stall.**  

![Screenshot that shows information about a selected thread stall](pix_new_timing_capture_cswitch_stallselect.png)

## See also  

[Timing Captures](./new-timing-captures.md)  
[PIX](../tools\tools-console\pix\gpu/pix-gpu-resources.md)  
  


