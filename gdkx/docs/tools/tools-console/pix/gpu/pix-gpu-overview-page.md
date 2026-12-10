---
author: aablackm
title: "Page overview"
description: "PIX GPU Capture overview."
kindex:
- PIX GPU Capture Overview
- PIX, GPU Capture Overview
- GPU Capture Overview (PIX)
ms.author: jobrow
ms.topic: article
edited: '08/15/2022'
ms.date: '08/01/2022'
permissioned-type: private
---

# GPU Capture Overview

After you've captured your GPU data or opened a previous capture, you should see the Overview page. Click the Start Analysis button in the PIX toolbar, or **Click here to start analysis** in the Timeline view, to start analyzing and collecting timing data. Note that you must be connected to the console to do so. This transfers the capture to the console and populates event timings and the timeline. After the analysis is complete the view should look like the following:

![PIX GPU Analysis data](pix_gpu_start_analysis.png)
&nbsp;

Let's look at the tabs that appear by default.

#### Events

All the events that occurred during the frame can be seen on the Events tab. Select the frame you want to analyze. Next, selecting an event here should highlight it in the Timeline view below the Overview tab. This is extremely helpful to see and find a particular API call. To investigate further, expand the event.

As you take captures over multiple frames, the list of events in this tab will grow. Use the Filter bar (the keyboard shortcut is Ctrl+E) to find all the events that have a specific name. For example, search for Draw to view all the Draw calls. There are a few ways you can filter your events list.
* Use regular expressions: .* (For example, ^[a-zA-Z0-9]+)
* Match case: Aa
* Exclude non-GPU work items: !G
* Exclude driver-defined work items: ![]

#### Screen Shot

The Screen Shot tab is on the right side of the Events window. This shows the screenshot of the current frame.

#### File Details

File Details gives you the metadata about the file, where it's saved, what console that the capture taken on, what the capture mode was, and other useful metadata.

#### Warnings

As the name suggests, warnings appear here.

#### Timeline

The Timeline shows you how long each API call took. This is a good place to start analyzing your frame.
To learn more about the Timeline view, see [GPU Timeline](../tools\tools-console\pix/pix.md).

## What's next

After you have the analysis data and have familiarized yourself with the Overview page, it's a good idea to look at the [GPU Pipeline view](../tools\tools-console\pix/pix.md).

## See also

[Analyzing title performance](../tools\tools-console\pix/analyzing-system-performance.md)

[PIX](./pix-gpu-resources.md)

[Xbox console game development (environment and tools)](../_content/TOC.md)


