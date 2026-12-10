---
author: deebhag
title: "GPU Debugging"
description: "Describes how GPU debugging can be done in PIX"
kindex:
- GPU debugging
- Shader debugging
- Crash investigation
- Live debugging
- Real-time debugging
ms.author: deepabh
ms.topic: article
edited: 00/00/0000
ms.date: '12/11/2023'
permissioned-type: private
---

# GPU Debugging Guidelines

You may see various issues such as rendering corruption, glitches, GPU hangs, page faults and so on during game development. Some of these issues may also manifest after releasing a game. GPU hangs could be especially difficult to repro and investigate. They may result from different shader issues, various types of corruption or other problems. Apart from hangs, you as shader authors may want to step through your complex shaders to identify bugs. Microsoft provides a range of GPU debugging options that could prove incredibly useful in all these scenarios. These options reduce the time and cost of game development and increase the quality and reliability of the game.

This is what we recommend doing with GPU debugging -

1. [Reduce the risk of GPU hangs by following best practices](#ReduceHangRisk)
1. [Further reduce the risk of GPU hangs by catching shader exceptions](#ShExcp)
    1. [Catch shader exceptions in real-time](#ShExcpLD)
    1. [Inspect shader exceptions offline with GPU captures](#ShExcpReport)
1. [If you still hit a GPU hang, investigate it to find the root cause](#GpuHang)
    1. [Debug shaders in real-time on a GPU hang](#GpuHangLD)
    1. [Investigate offline during game development](#GpuHangDump)
    1. [Investigate offline after releasing a game](#GpuHangRetail)
1. [If there is no hang but you want to investigate a shader issue, debug shaders on-demand](#ShDebug)
    1. [Debug shaders in real time on-demand](#ShDebugLD)
    1. [Debug shaders offline with GPU captures](#ShDebugOffline)

<a id="ReduceHangRisk"></a>

## Reduce the risk of GPU hangs with best practices

* Run your game on the Validated driver and fix validation errors if there are any. Use [ID3D12Device::SetDebugErrorFilterX](/gaming/xbox-nda-docs/_content/gc/reference/graphics/d3d12_x/interfaces/id3d12device/methods/id3d12device_setdebugerrorfilterx) to disable errors which you feel are false positives.
* [PIX Checklist](../../../features/graphics/overviews/presentations/xfest2022/gc-graphics-xfest-2022-gr01.md) provides automated advice for GPU performance and correctness. Take GPU captures of important frames and make sure the correctness rule violations reported by the checklist are fixed.

<a id="ShExcp"></a>

## Reduce the risk of GPU hangs by catching shader exceptions

Shader exceptions are masked by default on Xbox Series X&#124;S and may manifest later as render artifacts or random GPU hangs. This could be difficult to investigate. Consider performing a pass to detect shader exceptions as they occur to avoid GPU hangs later. Numeric exceptions including invalid (comprising NaN), float divide by zero, integer divide by zero, overflow and underflow exceptions can be detected. Memory violations due to array index out-of-bounds or writing to a read-only resource can also be detected. This should help you precisely find buffers or samplers responsible for GPU hangs and should increase your ability to repro them 100%.  

<a id="ShExcpLD"></a>

### Catch Shader Exceptions in real-time

* [Add the debug network port 4711 to MicrosoftGameConfig.mgc or MicrosoftGame.config](./pix.md) to debug shaders in real-time.
* Run the game and connect [PIX (Performance Investigator for Xbox)](./launching-and-connecting.md) to the devkit that is running it. Enable the required shader exceptions with *Live Shader Debug* tile in the *Xbox Connection* panel.
* Alternately, you can enable shader exceptions programmatically by calling the [ID3D12Device11::EnableLiveDebuggingX](/gaming/xbox-nda-docs/_content/gc/reference/graphics/d3d12_xs/interfaces/id3d12device11/methods/id3d12device11_enablelivedebuggingx) API. This is available on the Validated and Instrumented flavors of the graphics driver.
* If and when a shader throws an exception, the GPU halts and the game screen freezes. Report it with *Report GPU Halt* tile in the *Xbox Connection* panel added in the March 2024 GDK. Alternately, add code to your game to check for GPU heartbeat and if not found, report a GPU halt by calling [ID3D12Device11::ReportGpuHaltX](/gaming/xbox-nda-docs/_content/gc/reference/graphics/d3d12_xs/interfaces/id3d12device11/methods/id3d12device11_reportgpuhaltx).
* If a Validated or Instrumented flavor of the graphics driver is in use, you can [debug the shaders throwing exceptions in real-time](./pix.md). Note that live shader debugging is available on Xbox Series X&#124;S only.
* Debug HLSL code by [resolving shader PDBs](./gpu/pix-shader-pdbs.md) and try to find the source of exception(s). Building your shaders with PDBs using the /Zi or /Zs flags is helpful in this case.
* Close the live debug session after you are done debugging the shader. The game can continue execution if an option to do so is specified while reporting the GPU halt either with *Report GPU Halt* tile in the *Xbox Connection* panel or while calling [ReportGpuHaltX](/gaming/xbox-nda-docs/_content/gc/reference/graphics/d3d12_xs/interfaces/id3d12device11/methods/id3d12device11_reportgpuhaltx).
* A dump can also be created to investigate shader exceptions offline. Specify an option to create one either with *Report GPU Halt* tile in the *Xbox Connection* panel or while calling [ReportGpuHaltX](/gaming/xbox-nda-docs/_content/gc/reference/graphics/d3d12_xs/interfaces/id3d12device11/methods/id3d12device11_reportgpuhaltx). The graphics driver will create it at this point. If the GPU Hang Dump tile in PIX is enabled, click on it to open the dump for further investigations.
* Please contact us at [HixSupport@microsoft.com](mailto:HixSupport@microsoft.com) and attach the dump if you need help with investigations. Also contact us if you fix any exceptions and have some feedback or a success story to share.

<a id="ShExcpReport"></a>

### Inspect shader exceptions offline with GPU captures

* Shader exceptions in a particular frame can also be [detected offline with GPU captures](./pix.md).
* Use the Shader Exceptions view to generate a summary report of shaders throwing exceptions. Numeric exceptions including invalid (comprising NaN), float divide by zero, integer divide by zero, overflow and underflow exceptions are supported.
* You can debug a shader and see the exception(s) in action by clicking the â€œOpen in Debuggerâ€ button present for each exception log entry in the report. Use the â€œRun to Exceptionâ€ button in the offline shader debugger to quickly go to the line hitting the exception(s). You can also step backwards to find the source of exception(s).
* If you need help investigating exceptions, please send the GPU capture to [HixSupport@microsoft.com](mailto:HixSupport@microsoft.com).

<a id="GpuHang"></a>

## Investigate GPU hangs

* If you encounter a GPU hang on Xbox One, try to reproduce that hang on Xbox Series X&#124;S in native mode. GPU debugging on Xbox Series X&#124;S is more mature than on Xbox One.
* [Add the debug network port 4711 to MicrosoftGameConfig.mgc or MicrosoftGame.config](../hix/live-debugging.md) to debug shaders in real-time.
* Run the game and connect [PIX (Performance Investigator for Xbox)](./launching-and-connecting.md) to the devkit that is running it.
* The game screen freezes when the GPU hangs. Report it with *Report GPU Halt* tile in the *Xbox Connection* panel added in the March 2024 GDK. Alternately, add code to your game to check for GPU heartbeat and if not found, report a GPU halt by calling [ReportGpuHaltX](/gaming/xbox-nda-docs/_content/gc/reference/graphics/d3d12_xs/interfaces/id3d12device11/methods/id3d12device11_reportgpuhaltx).
* There are several options to investigate the hang as outlined below.

<a id="GpuHangLD"></a>

### Debug shaders in real-time on a GPU hang

* If shader execution is in progress and Validated or Instrumented flavor of the graphics driver is in use, you can [debug those shaders in real-time](../hix/live-debugging.md). Note that live shader debugging is available on Xbox Series X&#124;S only.
* Debug HLSL code by [resolving shader PDBs](./gpu/pix-shader-pdbs.md) and check for infinite loops and other potential issues. Building your shaders with PDBs using the /Zi or /Zs flags is helpful in this case.

<a id="GpuHangDump"></a>

### Investigate GPU hang offline during game development

* A GPU hang dump should be created by the graphics driver after the live debug session ends or directly after the hang if no shader waves were present at the time of the hang. Note that a hang dump is created on all (Validated, Instrumented and Release) flavors of the graphics driver. If the GPU Hang Dump tile in PIX is enabled, click on it to open the hang dump for [post-mortem investigations](../hix/hix.md).
* PIX auto-analyzes the hang dump information and tries to point to the root cause of the hang. Views such as [Hang Summary](hix.md#HangSummary) and [Checklist](hix.md#Checklist) allow deeper analysis of the hang.

<a id="GpuHangRetail"></a>

### Investigate GPU hang offline after releasing a game

* You can also check GPU hangs in released games with the help of [Partner Center](hix.md#HixInPartnerCenter). Your studioâ€™s Microsoft Developer Partner Manager (DPM) can help you get access to Partner Center.
* Hang dumps available in Partner Center Health Analytics provide an insight into retail GPU hangs customers are hitting, if any while playing your title. Note that these hang dumps are smaller than the hang dumps generated during game development. They do not contain information such as API objects, VGPRs, PSO memory and extra memory captured in the full GPU hang dump with 'xbconfig fullgpuhangdump=true' setting. But PIX views and analysis works in the exact same way for retail hang dumps.
* Adding a small number of [PIX retail events](../../../reference/tools/pix3/functions/pixbeginretailevent.md) can help greatly in locating the area of the frame that might have the hang. Also, retaining shader PDBs for the retail game would help in investigating shader related retail hangs.
* Please contact us at [HixSupport@microsoft.com](mailto:HixSupport@microsoft.com) and attach the hang dump if you need help investigating a hang. Also contact us if you fix a hang and have some feedback or a success story to share.

<a id="ShDebug"></a>

## Debug shaders on-demand

On-demand shader debugging can be used to see how a shader is executing and what is in the payload. This can be very helpful to find bugs in a complex shader. 

<a id="ShDebugLD"></a>

### Debug shaders in real time on-demand

On-demand live shader debugging can be used to debug shaders on Xbox Series X|S GPU in real-time.

* [Add the debug network port 4711 to MicrosoftGameConfig.mgc or MicrosoftGame.config](./pix.md) to debug shaders in real-time.
* You can enable on-demand live shader debugging programmatically by calling the [ID3D12GraphicsCommandList6::EnableLiveDebuggingX](/gaming/xbox-nda-docs/_content/gc/reference/graphics/d3d12_xs/interfaces/id3d12graphicscommandlist6/methods/id3d12graphicscommandlist6_enablelivedebuggingx) API just before the draw or the dispatch whose shader(s) you want to debug. This is available on the Validated and Instrumented flavors of the graphics driver.
* Run the game and connect [PIX (Performance Investigator for Xbox)](./launching-and-connecting.md) to the devkit that is running it.
* The GPU halts and the game screen freezes when the shader(s) of the draw/dispatch in question starts execution. Report it with *Report GPU Halt* tile in the *Xbox Connection* panel added in the March 2024 GDK. Alternately, add code to your game to check for GPU heartbeat and if not found, report a GPU halt by calling [ReportGpuHaltX](/gaming/xbox-nda-docs/_content/gc/reference/graphics/d3d12_xs/interfaces/id3d12device11/methods/id3d12device11_reportgpuhaltx).
* If a Validated or Instrumented flavor of the graphics driver is in use, you can [debug the shader(s) in real-time](./pix.md). Note that live shader debugging is available on Xbox Series X&#124;S only.
* Debug HLSL code by [resolving shader PDBs](./gpu/pix-shader-pdbs.md). Note that the Instruction Pointer is at the beginning of the shader so that you can debug the shader from the start.
* Close the live debug session after you are done debugging the shader. The game can continue execution if an option to do so is specified while reporting the GPU halt either with *Report GPU Halt* tile in the *Xbox Connection* panel or while calling [ReportGpuHaltX](/gaming/xbox-nda-docs/_content/gc/reference/graphics/d3d12_xs/interfaces/id3d12device11/methods/id3d12device11_reportgpuhaltx).
* Please contact us at [HixSupport@microsoft.com](mailto:HixSupport@microsoft.com) if you have any feedback or a success story to share.

<a id="ShDebugOffline"></a>

### Offline shader debugging with GPU captures

* Shaders in a particular frame can also be [debugged offline with GPU captures](./gpu/pix-shader-debugging.md). The offline shader debugger provides an option to step backwards which cannot be done in the live debugger.
* Please contact us at [PIX Customer Feedback](mailto:xb1pixteam@microsoft.com) if you have any feedback or a success story to share.

<a id="SupportedPlatforms"></a>

### Supported Platforms

* Real-time shader debugging on GPU hangs, on shader exceptions and on demand is supported only on Xbox Series X&#124;S.  
* Postmortem hang investigation with a hang dump is supported on both Xbox One and Xbox Series platforms. But the technology is more mature on Xbox Series platform than on Xbox One.
* This GPU debugging is not available on PC yet. But a set of diagnostic features called [DRED](/windows/win32/direct3d12/use-dred) is provided there.

## See also  

  [Performance Investigator for Xbox](../tools\tools-console\pix\gpu/pix-gpu-resources.md)

  [Xbox console game development (environment and tools)](../_content/TOC.md)


