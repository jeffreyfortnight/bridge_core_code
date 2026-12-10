---
author: stevenjpr
title: "Profiling a title's initialization and startup code"
description: "Describes how to use PIX to profile a title's startup code."
kindex:
- Profiling Startup (PIX)
- Profiling Initialization (PIX)
ms.author: stevenpr
ms.topic: article
edited: 05/12/2020
ms.date: '08/01/2022'
permissioned-type: private
---

# Profiling a title's initialization and startup code

A title's startup sequence typically involves numerous memory allocations and file IO operations, along with other initialization tasks. The ability to profile your title from the time it's launched can help you tune your startup code and verify that your title is ready for gameplay.  The ability to "capture from launch" is supported for [Timing Captures](./new-timing-captures.md) but not [GPU Captures](./gpu/gpu-performance.md). The Direct3D device hasn't been initialized when these early captures are started, hence GPU Captures can't be supported.

> [!NOTE]
> The USE_PIX preprocessor directive must be supplied when the title is built in order to enable capturing from launch.

A title's startup code can be profiled by using the **Capture Title Startup** checkbox and associated games list in the Timing Capture options pane.  Selecting **Capture Title Startup** populates the games list with the names of the titles installed on the console.  A dropdown of the list of executables for each title, and an edit box for entering command line parameters are also provided.

![The list of installed titles when Capture Title Start is selected](pix-capture-from-launch-ui1.png)

After a title is selected, and any command parameters are entered, click the **Start Timing Capture** button to start the capture.

After the **Stop Timing Capture** button is selected, PIX opens the capture document as it usually would. The Timeline in Timing Captures shows a period of no activity early in the capture. Data is displayed, starting at the point in time where the title's execution was continued. The following screenshot shows a Timing Capture of a title that was captured from launch. After the period of inactivity at the beginning of the capture, the Timeline is populated with data from the title's startup sequence. In this screenshot, the first several samples are from the title's `WinMain` function.

![Screenshot that shows a Timing Capture of a title that was captured from launch](pix-capture-from-launch.png)


## Capturing from launch using xbApp deferExecution

The ability to capture a title's launch sequence directly from PIX was added in the March 2022 version of the Microsoft Game Development Kit (GDK).  If you are using an older version of the Microsoft Game Development Kit (GDK), capturing from launch is supported using a combination
of PIX and the [xbapp](../commandlinetools/xbapp.md) command-line tool.

Capturing from launch using [xbapp](../commandlinetools/xbapp.md) involves the following steps.

1. Use [xbapp](xbapp.md#xbapp_launch) to launch your title in the deferred execution state.
2. Switch to PIX, and then start your capture.
3. Continue your title's execution by using [xbapp](xbapp.md#xbapp_continueexecution).
4. Stop the PIX capture when needed. Your capture opens as it usually would in PIX.

The `xbapp` `launch` command includes an option called `/deferExecution` that launches a title with execution deferred. When a title is launched in this way, the process is created. However, the main thread is created in a suspended state. The following is an example of launching a title with deferred execution.

```
xbapp launch /deferExecution xD:\Drives\Development\SimpleMSAA.exe
```
After launching a title with deferred execution, switch to PIX and start a capture as you usually would. PIX attaches to the title and starts collecting data when execution begins.

Use the `xbapp` `continueExecution` verb to start executing your title, as shown in the following example.

```
xbapp continueExecution
```

## See also

[xbapp](../commandlinetools/xbapp.md)

[PIX](../tools\tools-console\pix\gpu/pix-gpu-resources.md)


