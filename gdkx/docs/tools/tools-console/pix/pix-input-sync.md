---
ms.author: alyatsko
author: aablackm
title: "Analyzing Dynamic Latency Input performance"
description: "Describes analyzing Dynamic Latency Input performance."
kindex: Dynamic Latency Input (PIX)
ms.topic: article
edited: 00/00/0000
ms.date: '10/21/2026'
permissioned-type: private
---

# Analyzing Dynamic Latency Input performance

PIX [Timing Captures](./new-timing-captures.md) include an option to collect data on input readings and [Dynamic Latency Input (DLI)](../../../features/common/input/advanced/input-synchronization.md). When this data is collected, Timing Captures show you:
- Connected input devices
- Input readings
- Synchronization hint calls
- DLI status

Input data in Timing Captures can be used to analyze the timing of input reads and the state of DLI. Note that DLI needs time to gather data and adjust before running smoothly. For example, core gameplay in the trace may give a better representation of DLI state than initial clicking through menus and starting a game.

## Capturing Input data

To capture DLI input data, select the **Dynamic Latency Input events** check box when starting a Timing Capture.

## Analyzing DLI data in Timing Captures

### Timeline visualization

PIX creates one lane in the Timeline for every input device connected at any point during the capture. There is a name at the start of the lane to help identify the type of device and whether it supports DLI. To differentiate devices of the same type, select an input reading from a lane and the device ID (returned by [IGameInputDevice::GetDeviceId](../../../reference/input/gameinput/interfaces/igameinputdevice/methods/igameinputdevice_getdeviceid.md)) will be listed in the element details.

Each device lane consists of three sub-lanes. The top sub-lane contains markers that indicate DLI status, a system level DLI state. The middle sub-lane contains Sync Hints, which represent an API call to [SendInputSynchronizationHint](../../../reference/input/gameinput/deprecated/interfaces/igameinputdevice/methods/igameinputdevice_sendinputsynchronizationhint.md). The bottom sub-lane contains [input reading API](../../../features/common/input/overviews/input-readings.md) calls.

Analyzing input works best when zoomed in, note that when zoomed out the data aggregates and there may be missing input reads and status events.

![DLI lanes](pix_input_lane_basics.png)

There are different markers for each sub-lane, some with multiple colors for different states and reading types.

| Display| Description|
| --- | --- |
| ![Red-Yellow-Green-Circle-Sync-Status](pix_input_sync_status_marker.png)| DLI Sync Status|
| ![Orange-Square-Hint](pix_input_hint_marker.png)| Sync Hint|
| ![Blue-Diamond-Readings](pix_input_reading_marker.png)| Reading|
| ![Connected-Disconnected-Brackets](pix_input_connect_marker.png)| Controller connect/disconnect|

### Make sure that your devices are DLI capable

The lane name will specify DLI or non-DLI in parenthesis. Non-DLI devices will not have system sychronized input, but the device's input read data will still be displayed.

### Check Sync Status to see how DLI is performing

Selecting a Sync Status marker will show key DLI information in element details: Confidence, Trust and Status.

**Confidence** percentage represents how confident DLI is that it can improve controller timing at the current moment versus the default 125Hz report rate. Confidence is calculated using a variety of information from across the system, but the consistency at which input is read by a game will have the most impact. If the Confidence percentage stays too low for a set length of time, DLI will automatically turn itself off and the controller will return to a 125Hz report rate. While 100% Confidence will rarely be seen due to environmental limitations, games have a lot of control over Confidence by ensuring that they are reading input or providing a hint as accurately as possible to a regular cadence.

**Trust** percentage represents how confident DLI is that can improve input scheduling over time. While Confidence represents game consistency at a given time, Trust tracks the history of how consistent a game has been over a longer stretch of time. Trust will fall below 100% if a game is slowly changing its reading/hint cadence over time or commonly makes sudden changes in timing. When a game has a high Confidence but low Trust, DLI will remain on but revert to a higher latency mode in order provide more consistent timing despite sudden changes that may be occurring in the game.

**Status** indicates whether DLI is currently enabled or disabled, which determines whether input is being scheduled or following the default report rate.

When performing well, the Sync Status marker will show up as green. This means confidence is high and the game has consistent timing deltas between hints or input readings. Observe several segments of the timeline across a longer trace to ensure that this behavior is consistent through a variety of gameplay.

![DLI performing well](pix_input_highconfidence_nohint.png)

When confidence is low, the markers will show as yellow or red and DLI may disable itself. In the case where confidence was high and lowered over time, looking at input reading or hint call timings before the decrease can help determine the cause. For example, if a loading screen causes inconsistent frame timing (which in turn caused inconsistent input read times) for 10-20 seconds, it could temporarily lower confidence.

The Sync Status markers may show as red with DLI disabled for an extended amount of time. If not explicitly disabled by [SetInputSynchronizationState](../../../reference/input/gameinput/deprecated/interfaces/igameinputdevice/methods/igameinputdevice_setinputsynchronizationstate.md), this means DLI is not able to find enough consistency between reads. To examine further, compare timings between several adjacent readings and compare deltas. Once variation is found, further investigation into the state of the game and system at that time can be done.

![DLI performing poorly](pix_input_lowconfidence.png)

In some cases, games read input APIs at non-consistent times intentionally and may be best served by the [SendInputSynchronizationHint](../../../reference/input/gameinput/deprecated/interfaces/igameinputdevice/methods/igameinputdevice_sendinputsynchronizationhint.md). When this is called, DLI will ignore timings of input readings and instead attempt to synchronize to the hint call.

![DLI performing well with hints](pix_input_highconfidencehint.png)

### Selection

Individual readings, hint calls, and sync status events can be selected in the Timeline. When a reading or hint is selected, the Element Details view is populated with information such as time and thread ID. As noted above, when a Sync Status marker is selected, Element Details includes the DLI Confidence, Trust and Status.

![PIX Input Element Details](pix_input_element_details.png)

### Range Details

Selecting a range of time in the Timeline populates the Range Details view with the data contained in all lanes for the selected time range. The **Controller Input Events** option in the **Items to Show** drop-down list can be used to view data from all input devices for the time range that was selected. The **Selector** panel on the left side of the view can be used to filter the data shown in Range Details to a subset of the controllers.

Range Details contains one row for every marker that falls within the selected time range as shown in the following figure. Sorting by **Time** is a useful tool for comparing time deltas between adjacent readings.

![PIX Input Range Details](pix_input_range_details.png)

## See also

[Dynamic Latency Input overview](../features\common\input\advanced/input-synchronization.md)

[PIX](../tools\tools-console\pix\gpu/pix-gpu-resources.md)



