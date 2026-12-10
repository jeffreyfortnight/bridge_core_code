---
title: "XF19: Responsive gaming"
description: "This topic describes take control of your game's end to end experience."
kindex:
- Xfest summaries
- Xfest 2019
- Responsive gaming
- Xbox Series X|S
- Xbox Series X
- Xbox Series S
- Xbox One
- gaming
- latency
- synchronized input
- Dynamic Latency Input
- relevant input
- effective timing
- responsive displays
- VBLANK
- Frame interval time
- Frame period
- Frame cadence
- Frame scheduling
- Variable Refresh Rate
- VRR
ms.topic: article
permissioned-type: private
ms.date: 02/05/2025
---

# Responsive gaming

This topic describes how to manage your game's end-to-end latency to ensure a responsive gaming experience.

> [!NOTE]
> This information was current as of November 2019. Several features might have changed or been updated since then. 
<!---
## In this topic

* [End-to-end latency](#end-to-end-latency)
* [Relevant controller input](#relevant-input)
* [Effective timing](#effective-timing)
* [Responsive displays](#responsive-displays)
* [Summary](#summary)
* [Next steps](#next-steps)
* [See also](#see-also)
--->
<a id="end-to-end-latency"></a>

## End-to-end latency

Players experience latency as the time between when they press a button on the controller and when something happens on the display. 

**Figure 1. Ability to detect latency.**

![Ablity to detect latency](xf19-gr04-s07.png)

Figure 1 shows the results of a detection-of-latency study. 
When it reached 175 ms, all participants could detect it. 
At 75 ms, slightly more than half of the participants could detect it. 
Below 75 ms, detecting it becomes increasingly difficult. 
With latency at 60 ms, a few participants could detect it.
A game that has latency at 60 ms is defined as responsive. 

**Figure 2. How a frame is made.**

![How a frame is made](xf19-gr04-s08.png)

Figure 2 shows a simplification of how a frame is made. 

1. The system sends the controller state to the game. 
1. The game reads the information and updates the simulation. 
1. The simulation results render a new frame. 
1. The system sends the newly rendered frame to the display. 

**Figure 3. Areas of potential latency.**

![Areas of potential latency](xf19-gr04-s09.png)

Figure 3 shows areas where latency can occur that make your game unresponsive. 

**Figure 4. Ideal conditions.**

![Ideal conditions](xf19-gr04-s10.png)

Figure 4 shows that controller input is ideally read as close to the simulation step as possible when rendering to the display. 
The system tracks when the frame was sent and when it reached the display. 

### The three-step controller input problem

The controller input problem breaks down into the following steps. 

1. Relevant controller input: Getting player input as quickly as possible. 
1. Effective timing: Processing changes to the game state and render the results as efficiently as possible. 
1. Responsive displays: Drawing the player's display as quickly as possible. 

<a id="relevant-input"></a>

## Relevant controller input

Controllers have improved and are becoming more complex. 
This complexity has added latency over time. 
Controllers add latency because of the following issues. 

* Wireless transmission:
  * Traffic
  * Data reliability  
* Interface overhead:
  * Device management
  * Security
* System/OS overhead:
  * Identifying
  * Parsing
  * Presenting

### Wired vs. wireless controllers

Most Xbox controllers are used wirelessly. 
However, this usage has the following potential problems.

* The controller might share the wireless spectrum with other devices such as a phone. 
* Because wireless controllers require batteries, their draw presents a challenge.
* Data can be lost. Games need to account for delayed transmission.
* Wired controller overhead adds only 1 ms of latency because of fast USB polling.
* Wireless controller overhead can add up to 3 ms of latency.

### Controller input sample rates and phasing

Sample rates can also cause problems when the sampled input gets out of phase with your game.

**Figure 5. Input sample rates and phasing.**

![Input sample rates and phasing](xf19-gr04-s17.png)

Figure 5 shows an example of a controller that takes samples at 125 Hertz. 
This guarantees that there will be two controller readings within a single frame. 
However, this sampling also results in gaps where you might get a reading before you want it. 
At other times, you might get a reading afterward. 
In figure 5, the latency drifts inconsistently from 0 ms to 8 ms.

Solutions where the controller polls at the maximum speed have their own set of problems.

* Battery usage: Polling a thousand times a second rapidly drains the battery. 
* Higher CPU overhead: All the polled data inputs need to be parsed and processed. 

### Dynamic Latency Input feature

Instead of the maximized polling approach, use Dynamic Latency Input, also known as *Synchronized input*. 
This feature automatically optimizes controller input timing and does the following: 

* Monitors the cadence of input queries.
* Monitors wireless and wired performance.
* Ensures that the most recent input is parsed and available when it's requested.
* Tracks rendered frame present times.
* Maintains a "confidence" level based on the cadence of input queries, wireless/wired performance, and present times. 
* Provides the confidence level in PIX for performance investigations. 

Use the confidence level to decide whether to enable or deactivate this feature.

In addition, manually flag important readings or opt out of this feature. 
It's available only on Xbox Series X&#124;S. 

### System improvements

There have been a number of system changes that help with input responsiveness and overall latency. 
These include the following: 

* A new direct memory access (DMA) based design to minimize OS involvement.
* A `GameInput` API that collects historical information from attached input devices.
* Wired controller button presses cause updates. Dynamic Latency Input is still helpful for analog inputs.
* Improved wireless data resilience.
* Tracks timing in relation to graphical frame time.

The targeted goals for input latency are as follows.

* A greater than 50 percent reduction in wireless input latency.
* A greater than 75 percent reduction in wired input latency.
* An average wired controller input latency of about 1 ms.

<a id="effective-timing"></a>

## Effective timing

**Figure 6. Frame cadence.**

![Frame Cadence](xf19-gr04-s25.png)

Figure 6 shows how frames are generated while running in parallel with other frames that are being processed. 

**Figure 7. Frame interval time.**

![Frame interval time](xf19-gr04-s26.png)

Figure 7 shows the frame interval time. 
The length of the *frame interval* determines the frequency of presentation and specifies the rate at which frames are rendered and sent to the display.  

**Figure 8. Frame period.**

![Frame period](xf19-gr04-s27.png)

Figure 8 shows the *frame period* with a value of 2. 
This means that the frame started in one interval and finished in the next interval.

### [PresentX](/gaming/xbox-nda-docs/_content/gc/reference/graphics/d3d12_x/interfaces/id3d12commandqueue/methods/id3d12commandqueue_presentx) frame cadence

`PresentX` changes the frame cadence by abstracting the expression of render and presentation frequency. 

Previously, frame time was based on the display refresh rate (VSync). 
This becomes complicated with current displays because their refresh rates change with a feature like variable refresh rate (VRR). 
In addition, the frame period was previously calculated as an indirect function of the game's swap chain count. 

In contrast, `PresentX` uses time duration to calculate the frame time and a defined pipeline depth for the frame period. 

**Figure 9. PresentX frame cadence: Targeting 60 Hz.**

![PresentX frame cadence: Targeting 60 Hz](xf19-gr04-s32.png)

Figure 9 shows a simplified `PresentX` frame cadence that is targeting a 60 Hz frame rate. 

The following code example shows the [SetFrameIntervalX](/gaming/xbox-nda-docs/_content/gc/reference/graphics/d3d12_x/interfaces/id3d12device/methods/id3d12device_setframeintervalx) API.

```cpp
HRESULT SetFrameIntervalX(
        IDXGIOutput* pOutputSyncTarget,
        UINT LengthInMicroseconds,
        UINT PeriodInIntervals,
        D3D12XBOX_FRAME_INTERVAL_FLAGS Flags)

```

The `SetFrameIntervalX` code that was used in figure 9 is as follows.

```cpp
pd3dDevice->SetFrameIntervalX(
        nullptr,
        16667, //D3D12XBOX_FRAME_INTERVAL_60_HZ
        2,
        D3D12XBOX_FRAME_INTERVAL_FLAG_NONE);
```

In the code example, note the following:

* `LengthInMicroseconds` is set to 16,667 microseconds. 
* `PeriodInIntervals` is set to 2. 
* Common frame intervals have their own defines. In this example, the define is D3D12XBOX_FRAME_INTERVAL_60_HZ. 

### PresentX frame scheduling

`PresentX` gives you formal control over CPU throttling. 
Using frame scheduling on each frame adjusts the timing so that your intervals are closer together.
With `PresentX`, you explicitly declare your wait.
The implicit runtime throttle by the graphics driver in `Present` is gone.

You have an event-based, interrupt-driven scheduling for the production of new frames for display. 
Define your frame origin time within a frame interval and make continuous origin updates that are based on the workload from statistics. 

The following code example shows the [ScheduleFrameEventX](/gaming/xbox-nda-docs/_content/gc/reference/graphics/d3d12_x/interfaces/id3d12device/methods/id3d12device_scheduleframeeventx) API.

```cpp 
HRESULT ScheduleFrameEventX(
        D3D12XBOX_FRAME_EVENT_TYPE Type,
        UINT IntervalOffsetInMicroseconds,
        D3D12XBOX_SCHEDULE_FRAME_OBJECT_LIST* pAncillarySignalList,
        D3D12XBOX_SCHEDULE_FRAME_EVENT_FLAGS Flags)
```

The `ScheduleFrameEventX` code  that was used in figure 9 is as follows.

```cpp
pd3dDevice->ScheduleFrameEventX(
        D3D12XBOX_FRAME_EVENT_ORIGIN,
        5556,
        nullptr,
        D3D12XBOX_SCHEDULE_FRAME_EVENT_FLAG_NONE);
```

 Call ID3D12Device::ScheduleFrameEventX to establish the time within a frame interval to throttle the CPU. 
 Specify a Type of D3D12XBOX_FRAME_EVENT_ORIGIN and an IntervalOffsetInMicroseconds time offset to schedule the origin event for frames. 
 The CPU is throttled until the specified IntervalOffsetInMicroseconds amount of time within the interval has elapsed. 

Now that there is an event that fires when the frame starts, poll or block on that frame's pipeline `ORIGIN` event. 
The pipeline token that identifies the frame is now created by `WaitFrameEventX`. 
This token passes through to `PresentX`. 

The following code example shows the [WaitFrameEventX](/gaming/xbox-nda-docs/_content/gc/reference/graphics/d3d12_x/interfaces/id3d12device/methods/id3d12device_waitframeeventx) API.

```cpp 
HRESULT WaitFrameEventX(
        D3D12XBOX_FRAME_EVENT_TYPE Type,
        UINT TimeOutInMs,
        D3D12XBOX_WAIT_FRAME_OBJECT_LIST* pAncillaryWaitList,
        D3D12XBOX_WAIT_FRAME_EVENT_FLAGS Flags,
        D3D12XBOX_FRAME_PIPELINE_TOKEN* pToken)
```

From the figure 9 example, the `WaitFrameEventX` code is as follows.

```cpp
pd3dDevice->WaitFrameEventX(
        D3D12XBOX_FRAME_EVENT_ORIGIN,
        0,
        nullptr,
        D3D12XBOX_WAIT_FRAME_EVENT_FLAG_NONE,
        &token);
```

This example code shows that the time-out is set to 0. 
The pipeline token appears at the end. 

### PresentX presentation

A new feature of the `PresentX` API is the potential for double-buffered latency, even if triple buffered rendering is set up. 
This means that while you can set up for triple buffering, if frames complete in time, double buffering is maintained until you exceed the frame time and need three frame buffers.

This call requires the [D3D12XBOX_FRAME_PIPELINE_TOKEN](/gaming/xbox-nda-docs/_content/gc/reference/graphics/d3d12_x/enums/d3d12xbox_frame_pipeline_token) as part of `D3D12XBOX_PRESENT_PLANE_PARAMETERS` to track end-to-end latency.
`PresentX` also supports presentation from async compute queues.

For more information, see the Xfest 19 presentation about Porting Graphics to Xbox Series X&#124;S. 

### Frame statistics step-by-step process

**Figure 10. GetFrameStatisticsX.**

![GetFrameStatisticsX](xf19-gr04-s46.png)

Figure 10 shows the `GetFrameStatisticsX` API.

This code focuses on the following:

* `D3D12XBOX_FRAME_STATISTICS_TYPE_FRAME_INPUT` 
* `D3D12XBOX_FRAME_STATISTICS_TYPE_FRAME_INTERVAL` 
* `D3D12XBOX_FRAME_STATISTICS_TYPE_FRAME_EVENT` 
* `D3D12XBOX_FRAME_STATISTICS_TYPE_RENDER` 
* `D3D12XBOX_FRAME_STATISTICS_TYPE_PRESENT` 
* `D3D12XBOX_FRAME_STATISTICS_TYPE_DISPLAY` 

This process begins with a frame, shows where it's used, and then shows why it's valuable. 

**Figure 11. Frame statistics: Frame begins.**

![Frame Statistics: Frame begins](xf19-gr04-s48.png)

Figure 11 shows where the frame begins processing in the graphics pipeline. 

**Figure 12. Frame statistics: Frame origin signaled.**

![Frame Statistics: Frame origin signaled](xf19-gr04-s49.png)

Figure 12 shows where the frame `ORIGIN` is signaled FROM and when `WaitFrameEventX` is called.

**Figure 13. Frame statistics: D3D12XBOX_FRAME_EVENT_STATISTICS.**

![Frame Statistics: D3D12XBOX_FRAME_EVENT_STATISTICS](xf19-gr04-s50.png)

Figure 13 shows where the frame event statistics become available.
For more information, see [D3D12XBOX_FRAME_EVENT_STATISTICS](/gaming/xbox-nda-docs/_content/gc/reference/graphics/d3d12_x/structs/d3d12xbox_frame_event_statistics). 

**Figure 14. Frame statistics: Query for input.**

![Frame Statistics: Query for input](xf19-gr04-s51.png)

Figure 14 shows where the query is for the input. 
The simulation is now ready to run. 

**Figure 15. Frame statistics: D3D12XBOX_INPUT_STATISTICS.**

![Frame Statistics: D3D12XBOX_INPUT_STATISTICS](xf19-gr04-s52.png)

Figure 15 shows where the input pipeline token is processed. 

For more information, see [D3D12XBOX_INPUT_STATISTICS](/gaming/xbox-nda-docs/_content/gc/reference/graphics/d3d12_x/structs/d3d12xbox_input_statistics). 

**Figure 16. Frame statistics: Simulation is done.**

![Frame Statistics: Simulation completes](xf19-gr04-s53.png)

Figure 16 shows when the simulation is done. 

**Figure 17. Frame statistics: Rendering the frame.**

![Frame Statistics: Rendering the frame](xf19-gr04-s55.png)

Figure 17 shows where the CPU begins recording and executing the command lists to render the frame.
The GPU then begins processing the command lists to render the frame.

**Figure 18. Frame statistics: PresentX.**

![Frame Statistics: PresentX function](xf19-gr04-s56.png)

Figure 18 shows the `PresentX` call when the CPU finishes rendering the frame.

**Figure 19. Frame statistics: GPU reaches the last ResourceBarrier transition.**

![Frame Statistics: GPU reaches the last ResourceBarrier transition](xf19-gr04-s57.png)

Figure 19 shows where the GPU reaches the last [ResourceBarrier](/gaming/xbox-nda-docs/_content/gc/reference/graphics/d3d12/interfaces/id3d12graphicscommandlist/methods/id3d12graphicscommandlist_resourcebarrier_public) transition from the write state of the swap resources that are used in `PresentX`.

**Figure 20. Frame statistics: D3D12XBOX_RENDER_STATISTICS.**

![Frame Statistics: D3D12XBOX_RENDER_STATISTICS](xf19-gr04-s58.png)

Figure 20 shows where the GPU is write-complete from the render statistics.
For more information, see [D3D12XBOX_RENDER_STATISTICS](/gaming/xbox-nda-docs/_content/gc/reference/graphics/d3d12_x/structs/d3d12xbox_render_statistics). 

**Figure 21. Frame statistics: GPU triggered.**

![Frame Statistics: GPU triggered](xf19-gr04-s59.png)

Figure 21 shows where the GPU is triggered to present.  

**Figure 22. Frame statistics: D3D12XBOX_PRESENT_STATISTICS.**

![Frame Statistics: D3D12XBOX_PRESENT_STATISTICS](xf19-gr04-s60.png)

Figure 22 shows the present statistics at the end of the GPU render and when the information is available for the CPU to retrieve. 
For more information, see [D3D12XBOX_PRESENT_STATISTICS](/gaming/xbox-nda-docs/_content/gc/reference/graphics/d3d12_x/structs/d3d12xbox_present_statistics).

**Figure 23. Frame statistics: VBLANK interrupt.**

![Frame Statistics: VBLANK interrupt](xf19-gr04-s61.png)

Figure 23 shows the next VBLANK interrupt that coincides with the end of the frame interval. 
The presented swap resources are flipped to the display.

**Figure 24. Frame statistics: D3D12XBOX_DISPLAY_STATISTICS.**

![Frame Statistics: D3D12XBOX_DISPLAY_STATISTICS](xf19-gr04-s62.png)

Figure 24 shows the display statistics.
For more information, see [D3D12XBOX_DISPLAY_STATISTICS](/gaming/xbox-nda-docs/_content/gc/reference/graphics/d3d12_x/structs/d3d12xbox_display_statistics).

**Figure 25. Frame statistics: D3D12XBOX_FRAME_INTERVAL_STATISTICS.**

![Frame Statistics: D3D12XBOX_FRAME_INTERVAL_STATISTICS](xf19-gr04-s64.png)

Figure 25 shows the frame-interval statistics.
For more information, see [D3D12XBOX_FRAME_INTERVAL_STATISTICS](/gaming/xbox-nda-docs/_content/gc/reference/graphics/d3d12_x/structs/d3d12xbox_frame_interval_statistics).

This process provides actionable latency data, from frame to frame, so that you can adjust and decrease the time gap that occurs when the player presses a button on the controller, and when something happens on the display.

<a id="responsive-displays"></a>

## Responsive displays

Modern displays add extra latency because of the following: 

* Transmission overhead or the amount of time that it takes to receive data from the HDMI cable. 
* The time it takes to process 4K or larger images, including manufacturer-specific image enhancements.
* The time it takes to scale an image to the display's native resolution.
* The time it takes to draw the frame to the display. 
* The time it takes to draw overlays for menus, volume controls, or anything else that the player might need to control their display.

### Auto low latency mode 

Auto low latency mode (ALLM) is a feature that was defined in the HDMI 2.1 specification.
ALLM allows the video source (in these examples, the Xbox console) to direct all compatible components to enter low-latency mode. 
Displays that use ALLM reduce image processing to minimize delays before they present the image.
This is a system-level feature, similar to VRR. 
You don't have to do anything, but players need to ensure that ALLM is enabled in the console's Display settings. 
This feature is supported on Xbox One and Xbox Series X&#124;S.

### 120 Hz displays

Xbox supports 120 Hz displays.
There are benefits for 60 frames per second (FPS) games because the HDMI transmission rate and display refresh rate are intrinsically associated.

|Display refresh rate|HDMI transmit time|VBLANK duration|Total| 
|----------|-------------|------------------------|---------------------------|
|60 Hz|16 ms|0.67 ms|16.67 ms|
|120 Hz|8 ms|0.33 ms|8.33 ms|
|Difference|8 ms|0.33 ms|8.33 ms|

### Missing a VBLANK

If your game misses a VBLANK, the player likely perceives it as stutter because the same rendered frame is displayed more than once.
On a 60 Hz display, this stutter could last up to 16.6 ms.
If your game misses a VBLANK on a 120 Hz display (because of the faster display refresh rate), the stutter could be half of 16.6 ms or up to 8.3 ms.

**Figure 26. Missing a VBLANK at 60 Hz vs. 120 Hz.**

![Missing a VBLANK at 60 Hz versus 120 Hz](xf19-gr04-s75.png)

Figure 26 compares missing a VBLANK at 60 Hz versus 120 Hz.
When a VBLANK is missed, stutter occurs, and one frame of latency is added. 
On a 120 Hz display, the VBLANKs occur more quickly. 
The next frame is also quicker, and the amount of latency added is greatly reduced as compared with a 60 Hz display. 

### 120 FPS gaming

With 120 Hz displays available, 120 FPS gaming is a possibility on Xbox Series X&#124;S.
The following code shows how to put your game into 120 Hz mode by setting the frame interval time to 8,333 microseconds.

```cpp
pd3dDevice->SetFrameIntervalX(
        nullptr,
        8333, //D3D12XBOX_FRAME_INTERVAL_120_HZ
        2,
        D3D12XBOX_FRAME_INTERVAL_FLAG_NONE);
```

### VRR

VRR is a feature that was defined in HDMI 2.1. 
Use VRR for a seamless display refresh within its supported range; for example, at 30 Hz&ndash;120 Hz rather than a forced cadence at 60 Hz. 
You don't have to do anything to use VRR, although it can be turned off in situations where a stable refresh is necessary; 
for example, on menus, or loading scenes or cinematics. 
Xbox currently supports HDMI VRR and AMD FreeSync. 
Xbox One supports the 40&ndash;60 Hz range but displays can have different VRR capabilities.
In practice, the system can smoothly present frames that go longer by about 4 ms. 

### Xbox Series X&#124;S-supported refresh rates

* 120 Hz
* 60 Hz
* 40 Hz
* 30 Hz
* 20 Hz
* 15 Hz

### Missing a VBLANK with VRR

As previously mentioned, a missed VBLANK can have up to 16.6 ms of stutter with a 60 Hz display, and up to 8.3 ms of stutter on a 120 Hz display.
However, with VRR, no stutter is observed because the display's VBLANK is delayed until the rendered frame is complete.
The only extra latency is the amount of time that the VBLANK was delayed by, rather than a fixed amount of display refresh time.

**Figure 27. Missing a VBLANK with VRR.**

![Missing a VBLANK with VRR](xf19-gr04-s81.png)

Figure 27  compares the amount of stutter on a game that has a 60 Hz display with a game that has VRR enabled.

### 40 FPS gaming

40 FPS gaming is possible with 120 Hz displays. 
The system will transmit the same rendered frame three times at the 120 Hz refresh rate. 
In other words, at 40 FPS, the frame time is 25 ms, and the system will transmit that frame three times at the 8.3 ms refresh rate&mdash;25 ms. 
We recommend that you support 40 FPS gaming because latency is reduced by 8.3 ms compared with 30 FPS.

The following code example shows how to set your frame interval time to 25,000 microseconds for 40 FPS gaming.

```cpp
pd3dDevice->SetFrameIntervalX(
        nullptr,
        25000,
        2,
        D3D12XBOX_FRAME_INTERVAL_FLAG_NONE);
```

<a id="summary"></a>

## Summary

Improvements to controller input latency result in:

* Faster, more relevant controller updates.
* Reduced OS overhead.

Improvements to frame scheduling result in:

* More direct control of timing.
* Better frame statistics and improved PIX tracking for input and graphics.

Improvements to game output latency result in:

* New display standards.
* Faster refresh rates.

For more information about responsive gaming, see the following samples. 

* [ResponsivenessSample](gdk-samples-list.md#graphics) 
* [Simple120Hz](gdk-samples-list.md#graphics)

<a id="next-steps"></a>

## Next steps

If you'd like to review information from the presentation materials related to this overview, download the following files from [Xbox Developer Download Secure Data Storage (SDS)](https://www.microsoft.com/en-us/software-download/gdk).

* Slide deck: XF2019_Graphics_04_Day1_Responsive_Gaming.pptx in Xfest 2019 Graphics Track PowerPoints ([2019.11]-Xfest2019GraphicsTrackPowerPoints.ZIP)
* Video presentation: XF2019_Graphics_04_Day1_Responsive_Gaming.mp4 in Xfest 2019 Graphics Track Videos ([2019.11]-Xfest2019GraphicsTrackVideos.ZIP)

### Download the Microsoft PowerPoint presentations and videos 

1. Go to [Game Development Kit (GDK) downloads](https://www.microsoft.com/en-us/software-download/gdk).

1. Under <b>Select file type</b>, select **Conference Materials**, and then select **Confirm**.

1. Under <b>Select build/version number</b>, choose one of the following graphics presentations.

   * Xfest 2019 Graphics Track PowerPoints

   * Xfest 2019 Graphics Track Videos

1. Select <b>Download Now</b>, and then wait for the .zip file to finish downloading.

1. Go to your local Downloads folder, and then unzip (extract) the files from the compressed folder.

<a id="gdk-graphics-samples"></a>

### Download the Microsoft Game Development Kit console samples mentioned in this article

1. Go to [Game Development Kit (GDK) downloads](https://www.microsoft.com/en-us/software-download/gdk).

1. Under <b>Select file type</b>, select **GDK**, and then select **Confirm**.

1. Under <b>Select build/version number</b>, choose the most recent **Microsoft GDKX (Sample only)** option.

1. Select <b>Download Now</b>, and then wait for the .zip file to finish downloading.

1. Go to your local Downloads folder, and then unzip (extract) the files from the compressed folder.

1. Select **GDKSamples** > **Graphics**, and then search for the sample.

<a id="see-also"></a>

## See also

[Advanced GameInput topics (contents)](../features\common\input\advanced/input-advanced-topics.md)

[GameInput Dynamic Latency Input](../features\common\input\advanced/input-synchronization.md)

[Game streaming latency compensation deep dive](../features\common\game-streaming/game-streaming-latency-compensation-deep-dive.md)

[Frame scheduling and presentation on Xbox One](../../../directx/frame-scheduling-and-presentation.md)

[Xbox Series X&#124;S graphics feature overviews](../features\graphics/graphics-newfeatures-toc.md)

[PIX](../tools\tools-console\pix/pix.md)

[PIX Integration](../tools\tools-console\pix/pix-input-sync.md)


