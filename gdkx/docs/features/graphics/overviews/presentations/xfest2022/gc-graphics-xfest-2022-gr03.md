---
title: "XF22: Understanding frame pacing and latency"
description: "Describes frame pacing and latency with the new GDKX APIs"
kindex:
- Xfest summaries
- Xfest 2022
- Understanding frame pacing and latency with the GDKX presentation APIs
- frame pacing
- frame pacing APIs
- frame pacing recommended usage
- frame pacing nonrecommended usage
- Present API
- frame loop
- WaitFrameEventX
- initialization
- HEAP_ALLOW_DISPLAY
- SetFrameIntervalX
- ORIGIN event
- latency
- xCloud
- GDKX presentation API
- multiple display planes
- multiple display planes extensibility
- PresentationThreshold
- ImmediateThresholdPercent
- LengthInMicroseconds
- swap chain
- command queue
- async compute
- PresentX
- ID3D12CommandQueue
- PeriodInIntervals
- IntervalOffsetInMicroseconds
- Vblank
ms.topic: article
permissioned-type: private
ms.date: 02/05/2025
---

# Understanding frame pacing and latency with the GDKX presentation APIs

This topic describes the Microsoft Game Development Kit with Xbox Extensions (GDKX) frame pacing APIs for frame scheduling. 
Goals, capabilities, and pitfalls of these APIs are covered. 
You'll learn how to use these APIs to balance game stability and latency.

> [!NOTE]
> This information was current as of April 2022. Several features might have changed or been updated since then. 
<!---
## In this topic

* [Frame pacing APIs](#frame-pacing-apis)
* [Motivation for new APIs](#motivation-for-new-apis)
* [Recommended usage of frame pacing APIs](#recommended-usage-of-frame-pacing-apis)
* [Nonrecommended usage of frame pacing APIs](#nonrecommended-usage-of-frame-pacing-apis)
* [Demos](#demos)
* [Next steps](#next-steps)
* [See also](#see-also)
--->
<a id="frame-pacing-apis"></a>

## Frame pacing APIs

The new frame pacing APIs have overhauled the process of graphics presentation. They aim to do the following.

* Provide more direct control over the creation and management of displayable resources
* Reduce end-to-end latency from input device sampling to presented frame resource scan-out
* Expand flexibility in the dynamic configuration of display planes and parameters
* Increase freedom in command queue selection for present submission
* Establish an explicit CPU throttling mechanism for fine-grained control over execution of the simulation and rendering pipeline
* Enhance frame pipeline statistics maintenance and reporting

They've been available for several years but haven't been covered much in the GDKX documentation.

**Figure 1.  Frame pacing APIs with a breaking change.**

![Frame pacing APIs](gr03-s04.png)

In figure 1, the code example has black text and magenta text. 
There was a historical breaking change that became mandatory in April 2019.
The APIs on the left in black are standard Direct3D or XDK extensions. 
If you were using the `Present` API, you'd call the black APIs on the left. 
The other two on the left were extensions that were added in the ERA time frame. 
The APIs on the right in magenta are the new APIs; for example, [PresentX](/gaming/xbox-nda-docs/_content/gc/reference/graphics/d3d12_x/interfaces/id3d12commandqueue/methods/id3d12commandqueue_presentx).

This was a breaking change, so code changes were required when moving to the GDKX. 
Moving was mandatory three years ago. 
You're already using them if you've created a game within the last three years.

### The old way&mdash;initialization

**Figure 2.  The old way&mdash;initialization.**

![The old way&mdash;initialization](gr03-s05.png)

Figure 2 represents your previous `Present` API usage. 

Previously, during the initialization period at the beginning of your game, you would create what was called a *swap chain*. 
They're no longer used in the same sense.
Note that the system allocated the swap chain buffers.

> [!NOTE]
> A swap chain is a collection of buffers that are used for displaying frames to the player. 
Each time an application presents a new frame for display, the first buffer in the swap chain takes the place of the displayed buffer. 
This process is called *swapping* or *flipping*.

### The old way&mdash;frame loop

**Figure 3.  The old way&mdash;frame loop.**

![The old way&mdash;frame loop](gr03-s06.png)

Previously, for every frame, you would use the following process. 

1. Request the swap chain for a buffer. 
2. Render the frame image to the buffer from the swap chain. 
3. Call `Present`.

`Present` was a simple API that had only a few parameters. 
Figure 3 shows `Present` and the `frameInterval` parameter. 
Its value of one meant 60 Hertz (Hz). 

Note that there is no timing control.
The system progresses as far as it can as long as it's correct.
However, in some instances `Present` might stall.

### The new way&mdash;initialization

**Figure 4.  The new way&mdash;initialization.**

![The new way&mdash;initialization](gr03-s07.png)

Figure 4 shows the present initialization. 
When you start your game, you must call more code because your title has more control than before. 
The title creates its own swap chain buffers, specifies the frame rate in advance, and then creates a frame origin event.

As shown in figure 4, instead of creating a swap chain interface, you create your own swap chain buffers one at a time, just like typical resources. 
The `HEAP_ALLOW_DISPLAY` flag indicates that you intend to use these buffers for display. 
You then call several new APIs.

A new API, [SetFrameIntervalX](/gaming/xbox-nda-docs/_content/gc/reference/graphics/d3d12_x/interfaces/id3d12device/methods/id3d12device_setframeintervalx), specifies what your target frame rate is in advance, rather than waiting until the frame is presented. 
In this case, the target frame rate is 60 Hz. 
To complete the initialization, schedule an `ORIGIN` event. 
It's going to be used for many things, including when you want your frame to begin.

That's what you do at initialization. 
For the frame loop, you now do the following once per frame. 

### The new way&mdash;frame loop

**Figure 5.  The new way&mdash;frame loop.**

![The new way&mdash;frame loop](gr03-s08.png)

As shown in figure 5, instead of just calling `Present`, first call [WaitFrameEventX](/gaming/xbox-nda-docs/_content/gc/reference/graphics/d3d12_x/interfaces/id3d12device/methods/id3d12device_waitframeeventx).
It's waiting on the `ORIGIN` event that you scheduled as shown in figure 4. 
Frames can no longer be started whenever you want them to. 
You have to wait for them.

Next, render your frame to your own swap chain buffer that you created. 
Finally, call `PresentX`, the new version of `Present`. 
`PresentX` has many parameters. 
It's no longer a simple API.

<a id="motivation-for-new-apis"></a>

## Motivation for new APIs

This section lists a series of problems that were encountered with the older APIs and how the new APIs are meant to address those problems. 
Code examples are provided, and the figures use magenta text for the solution code.

### Main theme: Latency

The main theme of the new API is control over latency, which is an important concept. 
If you frequent Digital Foundry, you'll see that their reviews try to exactly measure latency.

Using Xbox Game Streaming players can play games in the cloud. 
Latency is also important for cloud gaming. 
The previous `Present` APIs didn't function that well where latency was concerned. 
For example, when you called `Present`, the driver stalled as long as it needed to. 
This stall could occur for a long time. 
You had no control over it.

The latency at that point tended to be an integer multiple of the frame interval. 
If you were GPU-bound, you would tend to get the highest latency possible, even when you didn't need it.

The new APIs have explicit latency. 
The title can request an exact latency in microseconds rather than an integer number of frames. 
You can make that latency increase and decrease as it needs to. 
In periods of stress, you can have a higher latency and avoid dropping frames. 
In periods without stress, you can lower the latency and have a more responsive game. 

### Problem 1/10: No extensibility for multiple display planes

Xbox One first introduced the second display plane. It was exposed to titles, but it wasn't extensible. 

### Solution: Extensibility for multiple display planes

**Figure 6.  Extensibility for multiple display planes.**

![Extensibility for multiple display planes](gr03-s12.png)

Figure 6 shows some hard-coding in magenta, but not for the two display planes. 
When you call `Present` now, you pass an arbitrary number of planes, and each of them has an arbitrary number of views in it. 
This coding takes care of any hardware where there might be more than two planes or more than one display per plane. 

You can have a display plane where one view is RGBE with a shared exponent, and a second view has your alpha channel on it. Other scenarios might be possible, like using two views for split-screen or two views for spectator mode. These scenarios are currently unsupported, but the API has implicit support for them.

### Problem 2/10: No way to decouple render rate of display planes

This problem is related to display plane extensibility. 
In the past, there wasn't a way of decoupling the render rate of display planes. 
For example, one display plane could render at 60 frames per second (FPS) and the other one at 30 FPS. 
The hardware supports this, but the API didn't.

Display plane extensibility is important now for 120 Hz games, which are becoming more common. 
Rendering the UI at 120 Hz isn't necessary. 
If you're at 120 Hz, you have only a short time for a frame.

### Solution: Way to decouple render rate of display planes

**Figure 7.  Decouple render rate of display planes.**

![Decouple render rate of display planes](gr03-s14.png)

As shown in figure 7, decoupling render rates is implicit in the new API because you pass in the resources that are going to be displayed. 
As a result, you can pass in the same resource for the UI plane twice in a row. 

### Problem 3/10: No PresentationThreshold to support limited tearing

The next problem is `PresentationThreshold` from the Xbox 360 era. It's a way of trading off tearing versus frame drops.

`PresentationThreshold` was exposed by an extension on Xbox 360. 
It's a percentage of tearing from 0 to 100. 
Zero percent is the default and means never tearing. 
Fifty percent means if  the frame budget is missed and the frame is finished, when you've scanned only the top 50 percent of the frame, you would use `Present` immediately and then tear.

If more than 50 percent is used, tearing isn't needed, and you would want to wait for the next Vblank. 
The extreme other end is 100 percent, meaning that as long as the frame rate is met, don't tear. However, when the frame target is missed, tearing can take place.

### Solution: Use PresentationThreshold to support limited tearing

**Figure 8.  PresentationThreshold to support limited tearing.**

![Solution: PresentationThreshold to support limited tearing](gr03-s16.png)

Figure 8 shows the use of [ImmediateThresholdPercent](/gaming/xbox-nda-docs/_content/gc/reference/graphics/d3d12_x/structs/d3d12xbox_present_parameters) from the new API.

`PresentationThreshold` supports limited tearing. 
You can use this right now. 
Many titles use the 100 percent mode, which is probably the most common usage.

### Problem 4/10: No support for frame rates higher than 60 FPS

The previous API had no support for frame rates higher than 60 FPS. 
It couldn't be expressed because the frame interval was a UINT. 
One meant 60 FPS. 
You can't have half of 1&mdash;the half isn't an integer.

There was no way to indicate that you wanted 120 Hz with the previous API. 
A new API was needed.

The new API supports 120 Hz. 
It implicitly supports anything that's a multiple of that frame time. 
With this, you get 40 FPS, or also recently, 24 FPS for cut scenes.

### Solution: Support for frame rates higher than 60 FPS

**Figure 9.  Support for frame rates higher than 60 FPS.**

![Support for frame rates higher than 60 fps](gr03-s18.png)

As shown in figure 9, the solution is to use the [LengthInMicroseconds](/gaming/xbox-nda-docs/_content/gc/reference/graphics/d3d12_x/interfaces/id3d12device/methods/id3d12device_setframeintervalx) parameter.

It's still an unsigned integer, but it's in microseconds now. 
Any frame rate can be expressed here. 
Pass in the length in microseconds that you want, and if the length is supported, the API succeeds.

If sometime in the future 240 FPS needs to be supported, the API doesn't need to change. 
When support for 24 FPS was recently added, the API didn't change.

> [!NOTE]
> The correct way to detect 120 FPS support is by using [GetDisplayModeListX](/gaming/xbox-nda-docs/_content/gc/reference/graphics/d3d12_xs/interfaces/idxgioutput/methods/idxgioutput_getdisplaymodelist). It doesn't call [SetFrameIntervalX](/gaming/xbox-nda-docs/_content/gc/reference/graphics/d3d12_x/interfaces/id3d12device/methods/id3d12device_setframeintervalx) or check the return code.

### Problem 5/10: No way to complete the frame on compute queue

The previous API called `Present`, which was a member of the swap chain interface. 
The swap chain was implicitly a part of the graphics queue.

It's common for the last work of a frame to be all compute-based. 
It would be helpful to do that work, call `Present`, and then have already started the graphics work of the next frame. 
The graphics and the compute overlap a bit and are under-pipelined.

A sample was available that showed you how to complete the frame on a compute queue with the previous API. 
However, it was complicated because of this omission.

### Solution: Way to complete the frame on compute queue

**Figure 10.  Way to complete the frame on compute queue.**

![Way to complete the frame on compute queue](gr03-s20.png)

Figure 10 shows that with the new API, there's no longer a swap chain interface . 
`Present` has moved to the command queue so that the API can express that the frame be finished on any command queue.
`PresentX` is a method of [ID3D12CommandQueue](/gaming/xbox-nda-docs/_content/gc/reference/graphics/d3d12_x/interfaces/id3d12commandqueue/id3d12commandqueue) (base class) rather than on [IDXGISwapChain](/gaming/xbox-nda-docs/_content/gc/reference/graphics/d3d12_xs/interfaces/idxgiswapchain/idxgiswapchain), which no longer exists. 

So far, this is supported on graphics and on async compute. 
If there was ever a reason to support it on a new kind of queue or on an existing queue like direct memory access (DMA), it could be done without changing the API.

> [!NOTE]
> As of June 2023, there is a sample that demonstrates calling `PresentX` from a compute queue. 
For more information, see the PipelinedPostprocess sample in the [Microsoft GDK console samples](gdk-samples-list.md#graphics).

### Problem 6/10: Throttling has no fine-grained control
 
The previous API had no fine-grained control over throttling. 
It's is an intentional stall to prevent latency from growing without bounds.
This is render latency. 
It tended to default to an integer multiple of the frame interval.

Titles finessed this by adding a third swap chain buffer, signaling a fence at some mid-frame point, and then waiting on the CPU for that fence. 
Essentially, titles throttle manually before the driver can throttle automatically. 
However, this is inexact. 
You can throttle by one frame plus one depth prepass, but not by one frame and 4 ms. 

### Solution: Fine-grained control over throttling

**Figure 11.  Fine-grained control over throttling.**

![Fine-grained control over throttling](gr03-s22.png)

Figure 11 shows the way that the new API is controlled.
This control is done by using the two parameters that are in magenta text.
(They will be covered in more detail later in this topic.) 
The first parameter is [PeriodInIntervals](/gaming/xbox-nda-docs/_content/gc/reference/graphics/d3d12_x/interfaces/id3d12device/methods/id3d12device_setframeintervalx). 
It indicates how many intervals of the frame rate are needed to complete a frame from start to finish.

For example, if the frame rate is 60 FPS, the frame rate interval is 16.7 ms. 
More than one of those intervals might be needed from the beginning of the frame to its end.

The second parameter is [IntervalOffsetInMicroseconds](/gaming/xbox-nda-docs/_content/gc/reference/graphics/d3d12_x/interfaces/id3d12device/methods/id3d12device_scheduleframeeventx). 
Use it for a fractional frame of latency. 
Perhaps the period in intervals was two, but in reality, somewhere between one and two was needed. 
An appropriate value of the interval offset can be found to achieve this.

### Problem 7/10:  Controller input has no explicit sync

The previous API didn't allow you to synchronize with the controller. 
This is a significant contributor to latency, especially for wireless controllers. 
When a button is pushed , the game doesn't react right away.

To save battery life, wireless controllers send updates only every so often. 
A player might press a button right before an update and get that update right away. 
However, if a player presses a button right after the update, they must wait for the next update for the button press to be recognized. 
That's latency. 
In a way, it's the worst kind of latency because it's not the same every frame.

Players can compensate for latency a bit if they know what it's going to be, and it's always the same. 
If not, it makes it difficult to do things like pressing the button exactly when it's needed in a twitch game.

### Solution: Explicit sync with controller input

**Figure 12.  Explicit sync with controller input.**

![Explicit sync with controller input](gr03-s24.png)

Figure 12 shows one of the things that the ORIGIN event is good for if you predictably schedule it.
A wireless controller can send an update just in time, maybe one ms before the title needs it. 
This lowers latency, and it's the same latency for every frame.

### Problem 8/10: Significant events have no notifications

The previous API didn't allow notification of significant events, except for Vblank.

It's important for titles to know when the Vblank interrupt occurred. 
Some of this functionality has been removed. 
However, there are still ways to get notifications of significant events. 

### Solution: Notification of significant events

**Figure 13.  Notification of significant events.**

![Notification of significant events](gr03-s26.png)

As shown in figure 13, the new API supports two events by defaultâ€”the Vblank notification and the Flip notification.
The Flip event occurs when a new swap chain buffer becomes visible and is extensible. 
The Flip notification is a convenient way to know when it's safe to cycle a swap buffer again. 

More things could be added to Flip without changing the API.

> [!NOTE]
> You no longer need the Vblank notification for async presents because throttling no longer happens at `Present`. 
It now happens when you call `WaitFrameEventX`.

### Problem 9/10: PIX can't show a frame

In the past, PIX Timing Captures couldn't show (follow) an entire frame. 
The only information that PIX had about a frame was when you called `Present` with the previous API. 
There was no information about what contributed to that `Present` call or when that frame started.

### Solution: Way for PIX to show a frame

**Figure 14.  Way for PIX to show a frame.**

![Way for PIX to show a frame](gr03-s28.png)

Figure 14 shows a frame pipeline token. 
When you wait on the ORIGIN event, you receive a frame pipeline token back as a return value. 
Store it because you'll need it later. 
When you call `Present`, you pass in the same token. 
PIX now recognizes:

* The beginning of a frame and what the matching end of that frame is. 
* That other events were part of the same frame when you pass in the same token. 

### Problem 10/10: Title can't retrieve detailed timing data

The previous API can't retrieve detailed timing data. 
For your title, you might want to know how long things took or when things happened. 
For example:

* How much time was the GPU busy in a frame? 
* When did the frame start? 
* When was the ORIGIN event? 
* When was the frame presented?
* When did the `Present` call reach the GPU? 

A title can address some of these issues itself by using queries. 
However, it would be better if the driver provided all this information in one place.

### Solution: Way for a title to retrieve detailed timing data

**Figure 15.  Way for a title to retrieve detailed timing data.**

![Way for a title to retrieve detailed timing data](gr03-s30.png)

Figure 15 shows that the new API retrieves detailed timing data by using [GetFrameStatisticsX](/gaming/xbox-nda-docs/_content/gc/reference/graphics/d3d12_x/interfaces/id3d12device/methods/id3d12device_getframestatisticsx). 
It provides many statistics. 
It's also extensible in the same way that the other APIs are extensible. 
New types of statistics can be added without changing the API signature.

<a id="recommended-usage-of-frame-pacing-apis"></a>

## Recommended use of frame pacing APIs

This section shows you how to modulate latencyâ€”discover the latency you have, decide what you want it to be, and then make changes to it by using frame pacing APIs.

### Modulating latency

**Figure 16.  Modulating latency: Three easy steps.**

![Modulating latency: three easy steps](gr03-s32.png)

Figure 16 shows the recommended three steps for modulating latency. 

1. Use frame statistics to measure the ideal latency in your title.
1. Add some margin for variability.
1. Calculate your parameters.

In the first step, there are two important statistics: the ORIGIN [SignalTime](/gaming/xbox-nda-docs/_content/gc/reference/graphics/d3d12_x/structs/d3d12xbox_frame_event_statistics) that signals the start of the frame and [GPUProcessTime](/gaming/xbox-nda-docs/_content/gc/reference/graphics/d3d12_x/structs/d3d12xbox_present_statistics) that signals the end of the frame when `Present' is called and reaches the GPU.
The frame buffer you want to display is completed, and the difference between the two statistics is your ideal title latency.

In the second step, it's best to have a margin where the ideal latency isn't exactly right. 
If your margin estimate is too low and your next latency is higher, you're going to drop frames.
If your estimate is too high, your latency will be higher than it needs to be.

The third step is to use all this information to calculate the two parameters, `PeriodInIntervals` and `IntervalOffsetInMicroseconds`. 
They must be provided to the driver.

These changes are pipelined, so they take effect within a few frames. 
You might want your title to react immediately to latency rises, but react slowly to latency drops.

### Modulating latency example 

**Figure 17.  Modulating latency example.**

![Modulating latency example](gr03-s33.png)

Figure 17 shows an example of modulating latency.

This example assumes a 60 Hz title with a frame interval of 16.7 ms.
The measured latency is 30 ms based on the difference between `SignalTime` and `GPUProcessTime`.
For example, you decide that the safety margin is half a frame, or 8.3 ms.
This gives a requested total latency of 38.3 ms. 

To calculate the two parameters, `PeriodInIntervals` and `IntervalOffsetInMicroseconds`, look at the graph in figure 17. 
On the right side of the graph is the target Vblank.
This is when the frame must be ready for `Present`.
Counting backward by the 8.3 ms safety margin arrives at when the frame is predicted to finish. 
From there, count backward by the measured latency of 30 ms.
This is your ORIGIN point. 

Figure 17 calculates `PeriodInIntervals`, the period of the frame in intervals, by dividing 38.3 ms (38300) by the frame interval of 16.7 ms (16667).
The result is rounded up to three intervals. 

`IntervalOffsetInMicroseconds` is how far into that first interval the frame will start. 
The calculation in figure 17 tells you that it's 11.7 ms.

Altogether, this means that the target Vblank is the third Vblank after the ORIGIN point.
It's partway through a frame interval (11.7 ms).

This process isn't that complicated, but it could be.
It probably will be in titles where other things are done at the same time.

If your title has dynamic resolution, you have to factor that into the result. 
If you have very high latency, you might address it by dropping resolution. 
Some titles dynamically modulate their frame rate, meaning that sometimes they're 60 hertz titles and other times 120 hertz titles. 
Other titles use `ImmediateThreshold` to tear if they go over their frame budget.

You can create a very complicated algorithm to predict all of your contingencies. 

<a id="nonrecommended-usage-of-frame-pacing-apis"></a>

## Nonrecommended usage of frame pacing APIs

This section covers usage of frame pacing APIs that we don't recommend. 

### Backbuffer doesn't present within the agreed time

The issues covered so far in this topic are similar to a contract. 
You agree that a frame will be done in a certain amount of time. 
If you don't finish a frame in the agreed amount of time, issues like dropped frames can occur.
Previously, you would only drop frames if your CPU or GPU went over budget.
Now, you can make a latency prediction, fail to meet that prediction, and drop frames even though your CPU and GPU are within your time budget.

### Title uses a swap chain that is too short

When a title uses a swap chain that is too short, issues, like stalling, can occur.
The ideal swap chain size is `PeriodInIntervals` plus one.
For example, if you use `PeriodInIntervals` equals two, and `IntervalOffsetInMicroseconds` is zero, you need a swap chain of size three.
This is because you have one frame being displayed, another frame that's in the second interval of its calculation, and a third frame in its first interval of calculation.
That's three frames, all at the same time.
Technically, they need to have different swap chain buffers; otherwise, they could collide.

In some cases, there isn't a penalty for a short swap chain. Nothing happens.
However, in other cases, the CPU stalls in `PresentX` or the GPU stalls in [ResourceBarrier](/gaming/xbox-nda-docs/_content/gc/reference/graphics/d3d12/interfaces/id3d12graphicscommandlist/methods/id3d12graphicscommandlist_resourcebarrier_public).
Sometimes you get stalls that don't affect your frame rate.
Other times, the stalls affect your frame rate.

You can create examples of each of these scenarios. The one you choose depends on how your title works. 

### Title sets PeriodInIntervals and IntervalOffsetInMicroseconds only once at startup

Problems can occur if your title sets the new parameters, `PeriodInIntervals` and `IntervalOffsetInMicroseconds`, at startup and then does nothing else with them.
This is similar to the previous way of doing things where you set a target latency in advance and keep the same choices no matter what happens during the game.


Penalties can occur if you're too aggressive or too conservative in your latency choice.
Too aggressive, and you drop frames when you don't need to, even when you're within budget.
Too conservative, and you always have a higher latency than you need to.

### Title begins calculating a frame before ORIGIN event is signaled

This issue occurs when you schedule your ORIGIN event and wait for it, but the title begins its frame calculations. 
In this case, the calculations didn't start when you set them to, so your latency fluctuates back and forth,  becoming indeterminate. 
This results in no synchronization of the controller input and no possibility of frame tracking in PIX.

> [!NOTE]
> Of the issues presented in this topic, this is the most important. It's unknown why this works only sometimes&mdash;when you schedule your ORIGIN event and then wait for it.

<a id="demos"></a>

## Demos

### Frame pacing in PIX System Monitor

**Figure 19.  Frame pacing in PIX System Monitor.**

![Frame pacing in PIX System Monitor](gr03-s41.png)

Figure 19 highlights the D3D (Direct3D) section of the PIX System Monitor.
The D3D section tracks events that are important to calculating end-to-end frame latency.

The demo describes the following elements.

* **Frames per Second**: Self-explanatory.
* **Total Frame Latency**: Time from ORIGIN event until the frame was flipped and became the front buffer.
* **Frame Origin**: How long after the Vblank did the ORIGIN event happen (IntervalOffsetInMicroseconds)?
* **Present to Flip**: How early was the frame ready (`PresentX` reached the GPU) before it was flipped?
* **Wait for Signal**: How long did `WaitFrameEventX(ORIGIN)` block?

### Frame Pacing Sample

**Figure 20.  Frame Pacing Sample UI.**

![Frame Pacing Sample](gr03-s43.png)

Figure 20 shows the UI of the Frame Pacing Sample.
The sample hasn't been released to the public. 
The sample artificially creates frame times on the CPU and the GPU, and then displays the results in the UI. 

The UI is divided into the following parts.

* **Menu**:
  * Located in the upper-right corner.
  * Divided into two sections:
    * Frame load parameters.
    * Frame pacing parameters.
  * The frame loads are enforced by timers.
* **Graphs**:
  * Three line graphs located in the upper-left corner.
    * Frame time/rate.
    * Ideal latency.
    * Latency margin (safety margin).
  * A negative margin indicates a late frame.
* **Timeline**:
  * Resembles simplified PIX timing capture.
  * Displays the following information.
    * CPU update.
    * CPU render.
    * GPU graphics queue.
    * GPU compute queue.
    * Flip.
  * Flip tells you which swap chain buffer is displayed. 
  * Timeline graph is color-coded by swap chain buffer.
  * The example in figure 20 has three swap chain buffers that are represented by colors: purple, green, and yellow.

### Fractional frame of latency

The previous API didn't allow a fractional frame of latency.
However, the new API does, allowing the title to specify fractional offsets in microseconds. 

**Figure 21.  Fractional frame of latency 1/2.**

![Fractional frame of latency 1 of 2](gr03-s45.png)

Figure 21 shows the sample without a fractional frame of latency. 
Notice  that the **Frame Offset (ms)** is zero.
The CPU update (ORIGIN event) occurs at Vblank.
This means that latency is an integer number of frames.

**Figure 22.  Fractional frame of latency 2/2.**

![Fractional frame of latency 2 of 2](gr03-s46.png)

Figure 22 shows the sample where **Frame Offset (ms)** is set to three. 
This offset is the highest that can be set without dropping frames. 
This leaves a latency margin of nearly zero and is dangerously low. 
Notice that the ORIGIN events, where the CPU updates start, are no longer synchronized with the Vblanks where the Flip ends.

### Latency decoupled from swap chain size

**Figure 23.  Latency decoupled from swap chain size 1/2.**

With the new API, latency is no longer dependent on swap chain length.
This demo shows what happens when:

* The swap chain size is the size that we recommend. 
* The swap chain size is less than we recommend. 

![Latency decoupled from swap chain size 1 of 2](gr03-s48.png)

Figure 23 shows the sample where the **Frame Period** is set to two. 
This usually requires three frame buffers. 
Notice that are three colors in the timing bars on the bottom: purple, green, and yellow. 
Each color represents one swap chain buffer.

**Figure 24.  Latency decoupled from swap chain size 2/2.**

![Latency decoupled from swap chain size 2 of 2](gr03-s49.png)

Figure 24 shows the sample where the frame buffer was changed to two. 
Notice there's now two colors in the timing bars on the bottom: green, and yellow. 
Also notice it looks similar to figure 23.
In figure 24, the ideal latency in the line graph is 30.2. 
The latency margin is 3.1. 

If another frame buffer is added, (figure 23) there's no change. 
The frame latency remains the same. 
The extra frame buffer doesn't increase latency, although there is an additional cost in memory.

This demo also shows that the frame rate didn't change, even though the green Flip for frame N overlaps with the green bars for frame N+2.
The frame rate remained steady at 59.0 FPS.

Stalls might still occur.
For example, stalls might occur on [BlockOnFence_SwapThrottle](../tools\tools-console\pix/new-timing-captures.md) on the CPU if the buffer is still displayed when it is passed to `Present`.
A stall might also occur or [WaitOnSwapChainSurface](../tools\tools-console\pix/new-timing-captures.md) on the GPU if the buffer is still displayed when it is transitioned out of the PRESENT state and into writeable state.
The longer you can defer these operations, the less buffering you need. 

You can make these stalls occur in the Frame Pacing Sample by decreasing the times for the **CPU Update** and the **CPU Render**.

### Latency modulation

**Figure 25.  Latency modulation 1/4.**

![Latency modulation 1 of 4](gr03-s51.png)

Figure 25 shows the sample with the **CPU Update** increased to 14 ms.
Notice that there is a negative latency margin. 
The title is missing its frame deadlines, and frames are being dropped.
According to the Menu's **Frame load**, none of the processing steps cost less than one frame interval (16.7 ms).
This is what happens when your latency prediction is too aggressive. 

**Figure 26.  Latency modulation 2/4.**

![Latency modulation 2 of 4](gr03-s52.png)

Figure 26 shows the sample with auto-frame pacing mode started.
It fixed the frames that were dropped by increasing the **Frame Period** from two to three.
Notice that the **Frame Offset** changed from 0.00 to 7.45 ms, and the **Legacy margin** now shows 8.3 ms.

**Figure 27.  Latency modulation 3/4.**

![Latency modulation 3 of 4](gr03-s54.png)

Figure 27 shows **Auto Frame Load** enabled and a scenario where one frame goes over-budget each second. 
This *GPU glitch* causes the next frame to drop. 
This is shown on the **Frame time** graph and the gaps in the timeline. 
There's one glitch every second because the latency margin is too low. 

**Figure 28.  Latency modulation 4/4.**

![Latency modulation 4 of 4](gr03-s55.png)

Figure 28 shows the same scenario with **Auto Frame Pacing** mode on again. 
The algorithm fixes this problem by being less aggressive with latency predictions. 
The latency margin increases to 8.3 ms and avoids dropped frames. 
The latency margin graph won't drop below 0. 


<a id="next-steps"></a>

## Next steps

If you'd like to review information from the presentation materials related to this overview, download the following files from [Xbox Developer Download Secure Data Storage (SDS)](https://www.microsoft.com/en-us/software-download/gdk).

* Slide deck: GR03_Understanding Frame Pacing and Latency with the GDKX Presentation APIs.pptx in Xfest 2022 Graphics Track PowerPoints (Xfest2022GfxPPTs.ZIP)
* Video presentation: GR03.mp4 in Xfest 2022 Graphics Track Videos (Xfest2022GfxVids.ZIP)

### Download the Microsoft PowerPoint presentations and videos 

1. Go to [Game Development Kit (GDK) downloads](https://www.microsoft.com/en-us/software-download/gdk).

1. Under <b>Select file type</b>, select **Conference Materials**, and then select **Confirm**.

1. Under <b>Select build/version number</b>, choose one of the following graphics presentations.

   * Xfest 2022 Graphics Track PowerPoints

   * Xfest 2022 Graphics Track Videos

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

[Introduction to game streaming](../features\common\game-streaming/game-streaming-overview.md) 

[Game streaming latency compensation overview](../features\common\game-streaming/game-streaming-latency-compensation-overview.md)

[Game streaming latency compensation deep dive](../features\common\game-streaming/game-streaming-latency-compensation-deep-dive.md)


