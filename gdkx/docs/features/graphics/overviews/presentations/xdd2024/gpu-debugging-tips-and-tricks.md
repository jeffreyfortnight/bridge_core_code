---
title: "GPU debugging tips and tricks for Xbox"
description: "Describes new GPU debugging tips."
ms.topic: overview
ms.date: 08/22/2024
permissioned-type: private
---
# GPU debugging tips and tricks for Xbox

> [!NOTE]
> This article is based on the ["GPU debugging tips and tricks"](https://developer.microsoft.com/en-us/games/events/devdays/en-dev-days-2024/gpu-debugging-tips-and-tricks/) presentation given at Xbox Dev Days 2024. This information was current as of May 2024. Several features might have changed or been updated since then.

During game development, you might see various graphics issues such as GPU hangs because of shader bugs, rendering corruption, or page faults. GPU hangs might also occur after the release of a game. They can be difficult to reproduce and investigate.

This article describes following techniques to debug these issues.
* Reduce the risk of graphics issues by following best practices
* Reduce the risk of GPU hangs by running an exceptions pass
* Investigate GPU hangs in PIX
* Debug shaders on-demand

These GPU debugging techniques reduce the duration and cost of game development. They also increase the quality and reliability of your game. 

## Reduce the risk of graphics issues

To reduce the risk of graphics issues, we recommend you use these best practices.

* Perform validation.
* Use a GPU capture checklist.

### Best practice: Validation

* Create a Direct3D 12 device with the `D3D12XBOX_PROCESS_DEBUG_FLAG_VALIDATED` flag.
* Examine all the validation errors the driver outputs.
* Fix as many validation errors as possible.
* Use `ID3D12Device::SetDebugErrorFilterX` API to filter out any false positives.

### Best Practice: GPU capture checklist

A GPU capture checklist provides guidance for GPU performance and correctness. 
* Take GPU captures of important frames.
* Use the PIX Checklist view to examine all the correctness rule violations.
* Fix as many violations as possible in your title code.

**Figure 1.  PIX Checklist view.**

![PIX Checklist view](xdd24-gr04-s09x.png)

Figure 1 shows the PIX Checklist view with the correctness rule violation highlighted in green.

## Reduce the risk of GPU hangs

You can reduce the risk of GPU hangs by performing an exception pass. This detects shader exceptions as they occur and reduces the possibility of hanging the GPU later. 

Exceptions are masked by default on Xbox Series X|S. They might go undetected, occurring later as render artifacts or random GPU hangs. Catching exceptions as they occur helps find the resources responsible for GPU hangs more easily. This functionality is available only on Xbox Series X|S.

### Catch shader exceptions in real time

The first option is catching shader exceptions in real-time. This is equivalent to catching Win32 exceptions in your C++ code in Visual Studio.

The real-time exception detection scenario supports the following exceptions. 

* Numeric exceptions
  * Invalid: 
    * Not a Number (NaN)
    * Out-of-range conversion from float
    * `sqrt(-x)`
    * The division of zero by zero (0/0)
    * The division of infinity by infinity (INF/INF)
  * Float divide by zero
  * Integer divide by zero
  * Overflow
  * Underflow
* Memory violations

Memory violations include writing to a read-only resource and array index out of bounds.

**Figure 2.  Select exceptions and shaders with PIX.**

![Select exceptions and shaders with PIX](xdd24-gr04-s14x.png)

Figure 2 shows the **Xbox Connection** panel with selected exceptions and shader stages.

To catch multiple exceptions with PIX in real time and debug the shaders that cause them, use the following steps.

1. Run your title on the Development Kit. The LiveDebug sample, highlighted in purple at the top of Figure 2, is used for demonstration purposes and intentionally throws numerous exceptions.
1. In the **Xbox Connection** panel, use the checkboxes on the **Live Shader Debug** pane to select the exceptions you want to detect (outlined in purple in the middle of  2).
1. Optionally, select the shader stage (outlined in purple at the bottom of figure 2). By default, the **Any** shader stage detects all shader exceptions.

**Figure 3.  Enable exceptions with the Detect button.**

![Enable exceptions with the Detect button](xdd24-gr04-s15x.png)

4. Select the **Detect** button in the **Live Shader Debug** pane (outlined in purple in figure 3).

**Figure 4.  Report GPU halt with PIX.**

![Report GPU halt with PIX](xdd24-gr04-s16x.png)

Figure 4 shows the PIX screen after an exception is thrown.

5. When a shader throws an exception, the GPU halts and the title freezes. 
1. Report the GPU halt by using the button on the pane (outlined in purple in figure 4). By default, all options are selected. Deselect the options that you don’t want. For example, deselect the **Terminate title** option if you want the title to continue after the live debug session.

<a id="figure05"></a>

**Figure 5.  Start live debugging session.**

![Start live debugging session](xdd24-gr04-s17x.png)

Figure 5 shows PIX notification that can be used to start a live debugging session. 

7. PIX displays a notification that the GPU halted with shader waves present. 
1. PIX also displays a **Start live debugging** link (outlined in purple at the top of figure 5).
1. The **Start Live Debugging** button in the **Live Shader Debug** pane becomes active (outlined in purple toward the bottom of figure 5). This pane is enabled when there are shader waves present at the time of the halt and the title is using the June 2022 or later GDK. In this example, the following exceptions are selected.

* Memory
* Invalid (for example, NaN)
* Float divide by zero
* Integer divide by zero

Note that detecting exceptions and live debugging shaders throwing them can be done in PIX without changing the game's code.

**Figure 6.  PIX live debugging session.**

![PIX Live debugging session](xdd24-gr04-s18x.png)

Figure 6 shows a PIX live debugging session. The notification (outlined in purple at the top of figure 6) shows that an invalid exception was thrown. Examine the shader code around the instruction pointer. In this case, the shader just called a function to add variable `b` and variable `c`. Examine the value of the variable `c` in the Autos view to see that it is a NaN (outlined in purple in the bottom left). This is the cause of the exception.

Live shader debugging in PIX looks like offline shader debugging in GPU captures. On the left side, there is a node for GPU instructions. If program database files (PDBs) are resolved, the high-level shader language (HLSL) source code, DXIL, and compiler options are also displayed. PIX supports full HLSL-level live debugging including HLSL variables. The Autos view at the bottom left of figure 6 displays the HLSL local variables and their values. The Invocations view at the bottom right of figure 6 lists all the shader waves that were active at the time of the halt. This view also includes an exception or Excp column that lists all the exceptions that the shader has hit. The PC column shows the current instruction pointer location at which the exception was detected. If the PDBs are resolved, the Source Location column shows the corresponding HLSL source line. 

You can use single stepping (Step Over (F10), Step In (F11), Step Out (Shift + F11)) and other debugging operations to check for more exceptions as the shader executes. For example, you can add breakpoints and run the shader to the breakpoint.

**Figure 7.  Float divide by zero exception.**

![Float divide by zero exception](xdd24-gr04-s19x.png)

Figure 7 displays the Breakpoint view, outlined in purple at the bottom right, listing all the breakpoints. Selecting the **Run to breakpoint** (F5) button hits the float divide-by-zero exception before the instruction pointers reaches the breakpoint. Examine the shader code around the instruction pointer. In this case, the shader just performed a floating point operation to divide variable `b` by variable `a`. Examine the value of the variable `a` in the Autos view to see that it is zero (outlined in purple in the bottom left). This is the cause of the exception. 

Previous statements throw overflow and underflow exceptions. However, because these exceptions weren't selected in the Live Shader Debug pane, the GPU didn't halt on them.

Select the **Run to breakpoint** button again. The instruction pointer reaches the breakpoint. Single step through the code to hit the integer divide-by-zero exception.

**Figure 8.  Integer divide-by-zero exception.**

![Integer divide by zero exception](xdd24-gr04-s20x.png)

Figure 8 shows that the shader halted because of an integer divide by zero exception. Examine the shader code around the instruction pointer. In this case, the shader is performing an operation to divide variable `x` by variable `y`. Examine the value of the variable `y` in the Watch view to see that it is zero (outlined in purple in the bottom left). This is the cause of the exception. Note that the Watch view has multiple lanes. The dropdown list on the left has the following options.

* Current Lane
* All Lanes
* Active Lanes
* Inactive Lanes
* Whole Quad

The selected option changes the lanes that are displayed in the Watch view. A custom lane range can also be specified.

The Callstack view in the bottom right shows that the exception occurred in a different function in a different file. 

Select the **Run to breakpoint** (F5) button. The shader runs until it halts on a memory exception. 

**Figure 9.  Memory exception.**

![21](xdd24-gr04-s21x.png)

Figure 9 shows that the current shader halted because of a memory exception. 

Check the shader code around the instruction pointer to see that the shader is trying to load from a UAV using variable 'g'. The Watch view shows that the value of 'g' is very high. This caused a memory exception because of an out-of-bounds index. Note that the 'Current Lane' option in the Watch view is selected. The Invocations view lists all of the lanes of the wave. It can be used to change the current lane, updating the lane displayed in the Watch view.

PIX supports a number of format specifiers. To see the complete list select, the **i** button. The `g` and `h` variables use two of the format specifiers. 

Detecting memory exceptions is useful in catching page faults and memory corruption that may result into GPU hangs.

Select the **Run to breakpoint** (F5) button. 

**Figure 10.  Invalid exception.**

![Invalid exception](xdd24-gr04-s22x.png)

Figure 10 shows that the previous shader invocation has exited and that the current shader invocation halted on an invalid exception.

**Figure 11.  All shaders have completed execution.**

![All shaders have completed execution](xdd24-gr04-s23x.png)

Figure 11 shows that all shaders completed their execution. The live debug session can be ended. The game remains running if you don't specify the `Terminate title` option when reporting a GPU halt. If a subsequent shader triggers any of the selected exceptions, the GPU halts again. You can start a new live debugging session at this point. Note that this is the same game instance, so the game is not terminated and relaunched. This significantly increases your efficiency.

Credit for this scenario goes to Patrick Labrie from Bethesda, who requested and used it extensively during Starfield development. Catching memory violations allowed Bethesda to precisely find buffers and samplers responsible for GPU hangs.

### Success story: live debugging shader exceptions

We've had good success with live debugging shader exception scenario.

One game developer was debugging texture corruption. The memory was marked as `PAGE_GRAPHICS_READONLY`, and a `CopyTextureRegion` call was made to ensure the memory was protected. However, the call failed silently. ATG suggested selecting the Memory exception option from the Live Shader Debug pane in PIX. The memory exception occurred immediately after the call was executed, resulting from an unintended write to GPU memory. This is how an unwanted write to GPU memory was detected. Other studios have also reported similar successes catching shader exceptions in real time.

For more information, see https://forums.xboxlive.com/questions/150984/copytextureregion-silently-fails-when-page-graphic.html

### Programmatic exception detection

Exception detection can be enabled programmatically by calling the `EnableLiveDebuggingX` API on the `D3D12Device` interface. `ID3D12Device11::EnableLiveDebuggingX` has the following characteristics.

* The API accepts exceptions to detect and shader stage as input.
* You can call it anytime since it's a global setting, but you only need to call it once.
* It allocates and uses 64 KB of tooling memory.
* This feature is available on the VALIDATED and INSTRUMENTED versions of the graphics driver, as it is intended for developers.

Exception detection can be disabled programmatically by using the same `EnableLiveDebuggingX` API. Pass the `D3D12XBOX_LIVE_DEBUGGING_NONE` flag to the API. It can be called anytime after enabling exception detection.

### Programmatic halt reporting

GPU halts can be reported programmatically by calling the `ReportGpuHaltX` API. The API accepts flags for actions to take after a halt, similar to the checkboxes on the **Report GPU Halt** pane in PIX. This API is available on all versions of the graphics driver and is the recommended method for reporting halts in retail.

### GPU Hang sample

The GpuHang sample is included as part of the GDK. This sample has a memory-violation case that you can use to try out these features. It also has a float divide-by-zero case that shows how to detect numeric exceptions. Both cases show how to use the `EnableLiveDebuggingX` and `ReportGpuHaltX` APIs.

### Inspect shader exceptions offline

GPU captures can be used to detect shader exceptions in a particular frame offline. This feature was added to the June 2023 GDK.

**Figure 12.  PIX Shader Exceptions view.**

![PIX Shader Exceptions view](xdd24-gr04-s31x.png)

Figure 12 shows the new PIX Shader Exceptions view on the Tools tab for GPU captures. This view has the following features.

* Allows selecting Exception Types and the Shader Stage, identical to the live debugging exceptions scenario.
* Allows selecting a range of Global IDs.
* When Detect is selected, PIX generates an exception report.

**Figure 13.  The exception report.**

![he exception report](xdd24-gr04-s32x.png)

Figure 13 shows the exception report. It displays a list of all the shaders that are throwing exceptions. The report displays the following information.

* Global ID.
* Pipeline Shader Type.
* Shader Hash. 
* PC (Program Counter) where the exception was detected.
* HLSL function name, source file name, and the line number if PDBs are resolved.
* The exceptions that were hit and the hit count.
* The last column provides a way to debug and see the exception in action.

**Figure 14.  Compute shaders in the exception report.**

![Compute shaders in the exception report](xdd24-gr04-s33x.png)

Figure 14 shows that PIX provides more details for compute shaders in the Open in Debugger column. These details include the Global ID, the Group ID in terms of `X`, `Y`, and `Z` values, and the individual hit count. When the debug session starts, these parameters are used to debug that invocation. This feature was added to the October 2023 GDK.

Select the green arrow to open the invocation in the debugger.

**Figure 15.  Offline debugging with exceptions enabled.**

![Offline debugging with exceptions enabled](xdd24-gr04-s34x.png)

Figure 15 shows an offline debugging session with exceptions enabled. The Parameters section shows that the Group ID is auto-populated from the exceptions report. You can do the regular debugging operations, but the most useful one is `Run to Exception` option outlined in purple in figure 15 that runs to the first exception in the shader. 

Figure 15 shows that the debugger ran until it hit a float divide-by-zero exception. This is because the shader is performing a division and the value of the divisor, var0, is zero.

The offline debugger can step backward to find the source of the exception.  This feature can't be used in the live debugger.

### Shader exceptions with GPU captures

All numeric exceptions that are detected during real-time debugging are detected in GPU captures. Detecting memory violation exceptions isn't supported. The GPU capture exception scenario supports the following exceptions. 

* Numeric exceptions
  * Invalid: 
    * Not a Number (NaN)
    * Out-of-range conversion from float
    * `sqrt(-x)`
    * The division of zero by zero (0/0)
    * The division of infinity by infinity (INF/INF)
  * Float divide by zero
  * Integer divide by zero
  * Overflow
  * Underflow

The numeric behavior of shaders can vary when exceptions are enabled. For example, NaNs are clamped to zero by default. However, with exceptions enabled, NaNs are passed through. This changes the clamping and saturate behavior.

## Investigate GPU hangs

Even after following best practices and running an exception pass, you might still encounter GPU hangs. 
Use the following options to investigate them.

### Debug shaders in real time

The first option is to debug the shaders in real time on a hang. This option is only available on Xbox Series X|S.

<a id="figure16"></a>

**Figure 16.  Start live shader debugging on a GPU hang.**

![Start live GPU halt debugging session](xdd24-gr04-s38x.png)

Figure 16 shows the PIX **Xbox Connection** panel interface after the GPU halts because of a hang. It's the same interface as the one shown in [figure 5](#figure05). Select the **Start live debugging** link (outlined in purple at the top of figure 16) or select the **Start Live Debugging** button in the **Live Shader Debug** pane (outlined in purple at the bottom of figure 16) to start live debugging.

**Figure 17.  HLSL-level live debugging on a hang.**

![HLSL-level live debugging on a hang](xdd24-gr04-s39x.png)

Figure 17 shows HLSL level live debugging session in a hang scenario. The debugger layout, information, and features are same as live debugging in the exception scenario. 

**Figure 18.  Low-level live debugging on a hang.**

![Low-level live debugging on a hang](xdd24-gr04-s40x.png)

Figure 18 shows that debugging at GPU instruction level is also available when live-debugging a GPU hang. Other low-level views, such as invocations and general-purpose register (GPR) decoder, are also available. 

The debugging features mentioned earlier in this article are also available in the GPU hang scenario.

GPU hang live debugging includes the following features.

* Adding and removing breakpoints, including conditional breakpoints
* Single stepping–step over, step in, step out
* Inspecting call stack
* Inspecting variables in Autos, and multi-lane Watch views
* Formatting and editing variables
* Running to breakpoints, running to end
* Debugging GPU instructions with inline source, DirectX Intermediate Language (DXIL) and compiler options
* Inspecting and decoding GPRs
* Inspecting and switching between waves and lanes

### Postmortem investigation during game development

A postmortem analysis by using GPU hang dumps is another option for investigating a GPU hang. Hang dump files have an .hix extension. HIX stands for Hang investigation for Xbox. HIX is only supported on Xbox Series X|S. HIX offers more features than Xbox Hang Investigation Technology (XHIT) on Xbox One.

**Figure 19.  New hang dump notification.**

![New hang dump notification](xdd24-gr04-s43x.png)

Figure 19 shows a notification in the **Xbox Connection** panel that's displayed when there is a new hang dump on the devkit. Selecting the Actions link expands the GPU Hang Dump pane.

**Figure 20.  GPU Hang Dump.**

![GPU hang dump](xdd24-gr04-s44x.png)

Figure 20 shows the **GPU Hang Dump** pane in the **Xbox Connection** panel after selecting the Actions link. This pane displays the time stamp of the dump.

Select the **Open** button to open the hang dump. Note that HIX files can also be opened by using **File** > **Open**. 

Two case studies for postmortem hang investigation are presented in this article.

### Case study 1: Descriptor corruption

The first case study is for descriptor corruption.

**Figure 21.  Hang dump with descriptor corruption.**

![Hang dump with descriptor corruption](xdd24-gr04-s46x.png)

Figure 21 shows a hang dump in PIX. In the upper left, the Hang Summary view shows the Autocategorized Hang Type as Descriptor corruption. The **Hang Details** field reports that a pixel shader is stuck and gives a detailed description of the issue. PIX auto-analyzes the hang dump data to find the root cause of the hang. In this case, an image write instruction at offset 68 led to the stuck instruction. The image descriptor used in this instruction is in the BC format. It's not allowed on Xbox Series X|S consoles.

Go to the Shaders view and locate offset 68 in GPU instructions as shown in figure 21 in the top right. Offset 68 is outlined in purple on line 34. The corresponding GPU instruction is an image store instruction.

**Figure 22. Instruction documentation and general purpose registers.**

![Instruction documentation and general purpose registers](xdd24-gr04-s47x.png)

Figure 22 shows the instruction documentation in the Shaders view. Hovering over the instruction shows instruction documentation. The instruction at offset 68 is an image store instruction with the image descriptor in scalar general-purpose register (SGPR) 4 through 11. 

Selecting the [wave] link opens the default wave in the GPRs view. This view shows the vector general-purpose register (VGPR) and SGPR raw values. This is outlined in purple in the bottom right corner in figure 22. But these raw values are hard to understand. Select the GPR Decoder tab to decode these values.

**Figure 23.  GPRs Decoder tab.**

![GPRs Decoder tab](xdd24-gr04-s49x.png)

Figure 23 shows the GPRs Decoder tab. Type `s[4:11]` as seen in the GPU instruction in the SGPR/VGPR Range field. Type the buffer format as `SQ_IMG_RSRC` since this is an image instruction. The SGPR range is now decoded as an image descriptor. The image format is `BC3`. But the `BC3` image format isn't supported for an Unordered Access View (UAV) on Xbox Series X|S. This is the cause of the GPU hang.

Note that the lane range can also be specified while decoding VGPRs.

**Figure 24.  Descriptor corruption Hang Summary view.**

![Descriptor corruption Hang Summary view](xdd24-gr04-s50x.png)

Figure 24 shows the first incomplete draw and dispatch IDs along with PIX brackets in the Hang Summary view. In this case, the first incomplete draw ID is 11. Locate the event in the Event List. This event is marked with a red square. Note that the same location in the Hang Summary view also displays the last completed draw and dispatch IDs, if available. These events are marked in the Event List with a green circle.

The Hang Summary view displays the Address and Hash of the shaders that are present at the time of the hang. This information can also be retrieved using the HIX command-line tool. Locate the shader and the draw in your title code and fix the format of the image descriptor.

Note that the hang dumps in PIX look like GPU captures. The earlier figures showed the Event List, Event Details and API Objects views that are also present in GPU captures. Other common views include the Command Disassembly, Shaders, and Memory views.

### Case study 2: Invalid dispatch arguments

The second case study is about a hang because of invalid dispatch arguments. This occurs if the title submits a workload that takes more than several seconds.

**Figure 25.  Hang dump because of invalid dispatch arguments.**

![Hang dump due to invalid dispatch arguments](xdd24-gr04-s53x.png)

Figure 25 shows that PIX auto-analyzed the hang dump and displayed the hang type and hang details in the Hang Summary view. In this case, a compute shader running on the graphics context never completed. `COMPUTE_DIM_X=0xFFFFFFFF`, `COMPUTE_DIM_Y=0xFFFFFFFF`, and `COMPUTE_DIM_Z=0xFFFFFFFF` indicate invalid dispatch arguments. The hang details also say that if the compute shader was invoked by an ExecuteIndirect call then the indirect arguments could be invalid. 

As mentioned in the previous case study, the Hang Summary view also lists the last completed and first incomplete draws and dispatches. Go to the Event list and locate the last completed draw/dispatch (green circle) and the first incomplete draw/dispatch (red square) events. Their parent event is indeed the `ExecuteIndirect` call.

HIX dumps are mini dumps by default. They don't capture the argument buffer used by the ExecuteIndirect calls. However, a full memory hang dump allows for checking the argument buffer values. As the Hang Details section mentions, "A full memory hang dump can be taken by setting `xbconfig fullgpuhangdump=true`". This captures all the title memory.

Go to the Command Disassembly view to see the packet corresponding to the ExecuteIndirect call. This packet contains the address of the argument buffer. Go to the Memory view and type the address of the argument buffer along with the size. Notice that the argument buffer has very large values. These values caused an extremely large dispatch. These values can arise from calculation errors, from failure to initialize, or from improper synchronization. This hang analysis makes it easier to go back to the game code and fix the issue.

As part of this case study, here are some more HIX features.

**Figure 26.  Shader Locations view.**

![Shader Locations view](xdd24-gr04-s54x.png)

Figure 26 shows the Shader Locations view. This view shows the shader waves that were present at the time of the hang.

**Figure 27.  Shader Locations view and the Source Location column.**

![Shader Locations view and the Source Location column](xdd24-gr04-s55x.png) 

Figure 27 shows the Shader Locations view scrolled to the right. If PDBs are resolved, the Source Location column displays corresponding source lines. Selecting a link takes you to the corresponding HLSL statement in the shader.

**Figure 28.  HLSL source in Shaders view.**

![HLSL source in Shaders view](xdd24-gr04-s56x.png)

Figure 28 shows the HLSL source in the Shaders view. This view is like the main view in live shader debugging and shader debugging in GPU captures.

**Figure 29.  Shader Locations view and the PC column.**

![Shader Locations view and the PC column](xdd24-gr04-s57x.png)

Figure 29 shows the Shader Locations view and the PC column. It can be used to sort the waves by locations. Selecting the link in this column takes you to the corresponding GPU instruction in the shader.

**Figure 30.  GPU instruction in Shaders view.**

![GPU instruction in Shaders view](xdd24-gr04-s58x.png)

Figure 30 shows the GPU instructions in Shaders view. This view shows a heat-map of how many waves are on which instructions at the time of the hang. In this case, some of the waves are at one of the first instructions. New waves are being launched, which means that the shader isn't stuck in a loop.

<!--- #### PDBs --->
Runtime compiled PDBs, including DirectX Raytracing (DXR) PDBs, are auto-resolved. This happens for HIX, Live Debugging, and GPU capture shaders. Full PDB generation from Slim PDBs is available. You can also save PDB information to a file and access other PDB-related options.

**Figure 31.  Inline source in Shaders view.**

![60](xdd24-gr04-s60x.png)

Figure 31 shows the HLSL source inline for HIX shaders when the mouse hovers over `[src]`. This behavior is identical to the shaders in GPU captures.

**Figure 32.  Inline call stack in Shaders view.**

![Inline callstack in Shaders view](xdd24-gr04-s61x.png)

Figure 32 shows the location of the HLSL source line in the caller function when the mouse hovers over `[inl]`. This is how you can view the call stack inline in the shader disassembly.

**Figure 33.  Checklist view.**

![Checklist view](xdd24-gr04-s62x.png)

Figure 33 shows the Checklist view that displays the checks HIX performs as part of the auto-hang analysis. Each check's description shows what can cause it to fail. This view consolidates information that would otherwise require navigating to multiple views. Multiple checks can fail, which means multiple things can go wrong at the time of the hang. However, they might not be the cause of the hang.
The Checklist view uses severity and filtering that is same as the Checklist view in GPU captures.

**Figure 34.  HIX File Details view.**

![HIX File Details view](xdd24-gr04-s63x.png)

Figure 34 shows the File Details view. This view is like the File Details view in GPU captures. It displays the following hang dump specific information.

* Dump type: indicating if it is created on the GameCore side or the host side
* Memory dump type: indicating if it is a mini dump or full dump
* Kit type: indicating if it is created on a devkit or a retail kit

**Figure 35.  Screenshot view.**

![Screenshot view](xdd24-gr04-s64x.png)

Figure 35 shows the Screenshot view. Hang dumps capture the image of the screen at the time of the hang. This is only available in the development hang dumps. This feature was added to the March 2024 GDK. The feature uses the same Screenshot view as GPU captures do.

### Benefits

There isn't a performance hit when capturing a hang dump. No instrumentation is required to start it. Because it's always available, you don't need to terminate the title when hangs occur, turn on instrumentation, or repeat the gameplay again to reproduce the hang. The hang dump is triggered every time the game hangs.

### Postmortem investigation after a game is released 

After you release your game, you can investigate the hangs that players encounter. Retail hang dumps are available in Partner Center. Your studio's Microsoft Developer Partner Manager (DPM) can help you get access to Partner Center. This makes the hang dumps fully self-serviceable, and provides insights into retail hangs. 

### HIX in Partner Center

The GPU Hangs vertical in the Insights workspace in Partner Center shows you the trend of GPU hangs.

**Figure 36.  GPU hang trend lines.**

![GPU hang trendlines](xdd24-gr04-s67ax.png)

Figure 36 shows GPU hang trend line in Partner Center. You can filter out non-GPU hangs, and then select the hang you want to investigate. This opens the Failure details page.

**Figure 37.  Failure details page.**

![Failure details page](xdd24-gr04-s67x.png)

Figure 37 shows the Failure details page. 

This page allows you to open individual packages as .zip files that contain the hang dumps. The hang dump file can be opened in PIX to investigate the issue.

### Retail hang dumps

As mentioned earlier in the article, last completed and first incomplete draws and dispatches display PIX brackets. Adding a few PIX retail events can significantly help to pinpoint the area of the frame that might have the hang. The `PIXBeginRetailEvent` and the `PIXEndRetailEvent` functions are used to mark the beginning and end of a user-defined retail events in PIX.

Retaining shader PDBs for the retail games also helps when you investigate shader-related retail hangs. 

Retail hang dumps are mini dumps, so some information isn't present in these dumps. For example, API objects, VGPRs, pipeline state object (PSO) memory, or extra memory captured in the full GPU hang dump with the `xbconfig fullgpuhangdump=true` setting. However, PIX views and auto-hang analysis works in the same way as it does for developer hang dumps.

### HIX command-line tool

The HIX command-line tool is part of the GDK. The tool can programmatically extract information present in the hang dumps as well as information auto-analyzed by PIX. The following information can be extracted. 

* Hang bucket
* Hang summary
* Shader hash
* Shader disassembly
* Command disassembly
* Registers
* Fences
* Data blobs added by using `D3D12Device8_AddBlobToGpuHangDumpX`

You can use it in your own tooling. 

We hope that all these features further reduce the time spent by you and ATG in investigating GPU hangs.

## Debug shaders on-demand

Use on-demand shader debugging to see how a shader executes and what is in the payload. 

### Real-time shader debugging

Real-time shader debugging on Xbox Series X|S consoles enables debugging both compute and graphics shaders. This is valuable when debugging DXR shaders and complex nanite shaders. 

To enable on-demand live debugging, use the same named `EnableLiveDebuggingX` API. However, note that this API is on the command list and command queue interfaces.

* `ID3D12CommandQueue::EnableLiveDebuggingX`
* `ID3D12GraphicsCommandList6::EnableLiveDebuggingX`

This API has the following capabilities.

* Input: Shader stage and stage-specific parameters
* Call just before the draw/dispatch whose shaders you want to debug
* Title can continue to run afterward
* Available on VALIDATED and INSTRUMENTED graphics driver

#### Example: Enable on-demand live debugging

```cpp
if (debugShader)
{
    D3D12XBOX_LIVE_DEBUGGING_PARAMETERS liveDebugParams;
    liveDebugParams.Type = D3D12XBOX_LIVE_DEBUGGING_SHADER_STAGE_VERTEX;
    liveDebugParams.VS.VertexID = 2;
    pCmdList6->EnableLiveDebuggingX(&liveDebugParams);
}
pCmdList->DrawIndexedInstanced(3, 1, 0, 0, 0);
```

The example code enables live debugging of a vertex shader with `VertexID=2`.

#### Start live debugging

The PIX interface to start the live debug session is the same as in the previous scenarios ([figure 16](#figure16)). The debugger layout, information, and features are also the same as live debugging in the exception and hang scenarios. However there are two differences.

* Program Counter is at the beginning of the shader, making it possible to debug the shader from the start.
* There are special variables – `ShaderStage` and stage-specific variables. In figure 38, the Watch view shows the `ShaderStage` is a vertex shader (VS) and that it has `VertexID=2`.

**Figure 38.  HLSL-level live debugging on-demand.**

![HLSL-level live debugging](xdd24-gr04-s75x.png)

Figure 38 shows the HLSL-level on-demand live debugging session. 

**Figure 39.  Low-level live debugging on-demand.**

![Low-level live debugging on-demand](xdd24-gr04-s76x.png)

Figure 39 shows the GPU Instruction level on-demand live debugging session. The Autos view displays the register values. The Invocations view displays the waves and threads.

If you are debugging a vertex shader, you can single step into the fetch shader. Fetch shader is the driver internal shader.

**Figure 40.  Live debugging a fetch shader.**

![Live debugging a fetch shader](xdd24-gr04-s77x.png)

Figure 40 shows a fetch shader being debugged live. 

After the end of a shader stage, single-stepping or selecting `Go` moves the debugger to the next shader stage.

**Figure 41.  Live debugging the next shader stage.**

![Live debugging the next shader stager](xdd24-gr04-s78x.png)

Figure 41 shows the notification (outlined in purple at the top) indicating that the previous shader has completed debugging and exited. The debugger has moved on to the next shader stage. In this case, a hull shader (HS) is running as a hardware HS. Note that for combined shader stages like this one, debugging always starts with the first stage. 

After you finish debugging, close the debugger. If the option to not terminate the title was specified while reporting the GPU halt, the game will continue executing.

#### Features for on-demand live debugging

All the debugging features that were mentioned earlier in this article are available in the on-demand live debugging scenario.

* Adding and removing breakpoints, including conditional breakpoints
* Single stepping–step over, step in, step out
* Inspecting call stack
* Inspecting variables in Autos, and multi-lane Watch views
* Formatting and editing variables
* Running to breakpoints, running to end
* Debugging GPU instructions with inline source, DirectX Intermediate Language (DXIL) and compiler options
* Inspecting and decoding GPRs
* Inspecting and switching between waves and lanes

### On-demand offline debugging with GPU captures

You can debug shaders on-demand offline with GPU captures. This is present for a long time and is also available on Xbox One and PC PIX. Starting the debugging session in this case is different from previous debugging scenarios. Go to the PIX **Pipeline** view, select the shader you want to debug, and then select the **Open in Debugger** option.

**Figure 42.  Start debugging session.**

![Start debugging session](xdd24-gr04-s81x.png)

Figure 42 shows how to start a debugging session by using the **Open in Debugger** option. 

#### Offline shader debugging

**Figure 43.  Offline shader debugging.**

![Offline shader debugging](xdd24-gr04-s82x.png)

Figure 43 shows the offline shader debugging session. It's like the live debugging session.

### Developer responsibility for live debugging

Following are some important points about live debugging.

* Enable communication between the game and PIX by adding debug port 4711. Note that this is no longer required starting with June 2024 GDK.
* Use a VALIDATED or INSTRUMENTED graphics driver.
* Attach a CPU debugger such as Visual Studio or PIX. This avoids starting live debugging in automated scenarios.
* Check the GPU heartbeat.
* Report a GPU halt by using PIX or by calling the API if the GPU isn't responsive.

**Figure 44.  MicrosoftGameConfig.mgc editor tool.**

![MicrosoftGameConfig.mgc editor tool](xdd24-gr04-s83x.png)

Figure 44 shows how to add debug port 4711 using the MicrosoftGameConfig.mgc editor tool. 

### Live debug server

Consider the following for live shader debugging.

* The live debug server runs whenever shader waves are present on a hang, exception, or on-demand live debugging.
* Live debug session can be started in PIX at this point.
* Live debug server is active until the debug session ends.
* Titles can check the status of the debug server by calling the `ID3D12Device11::IsLiveDebugServerActiveX` API and handle the watchdog accordingly.

## Takeaways

**Figure 45.  Takeaways.**

![Takeaways](xdd24-gr04-s85x.png)

Figure 45 shows the takeaways from this article.

* Reduce the risk of graphics issues by following best practices.
* Reduce the risk of GPU hangs by performing an exceptions pass.
  * Debug shader exceptions in real time or inspect them offline by using GPU captures.
* If the GPU still hangs, investigate it by using different options.
  * Debug the hangs in real time if it occurs during development and the shaders are present.
  * Investigate hangs offline with the development hang dumps.
  * If the hang occurs after releasing the game, investigate it with the retail hang dumps.
* If you want to debug shaders while you're writing them, debug them either in real time or offline by using GPU captures.

## Call for action

* Contact us at <HIXSupport@microsoft.com> or <xb1PixTeam@microsoft.com>.
* Send the hang dump if you need help investigating a hang.
* Send a GPU capture if you need help with exception report or offline shader debugging.
* Provide feedback on hang investigation or shader debugging features.
* Share a success story.

## Next steps

If you'd like to review the presentation materials related to this article, download the following files from [Xbox Developer Download Secure Data Storage (SDS)](https://www.microsoft.com/en-us/software-download/gdk).

* PowerPoint presentation: G04.EN_GPU_Debugging_Tips_And_Tricks.XboxDevDays2024.pptx in Dev Days 2024 (en) Graphics Track Presentations (DD.EN.2024.05) 
* Video presentation: G04US.EN_GPUDebuggingTipsAndTricks.XDD2024.mp4 in DevDays2024-enGraphicsTrackVideos-DD.EN.2024.05

### Download the Microsoft PowerPoint presentations and videos 

1. Go to [Game Development Kit (GDK) downloads](https://www.microsoft.com/software-download/gdk).

1. Under **Select file type**, select **Conference Materials**, and then select **Confirm**.

1. Under **Select build/version number**, choose the following graphics presentations.

   * Dev Days 2024 (en) Graphics Track Presentations (DD.EN.2024.05)

   * Dev Days 2024 (en) Graphics Track Video (DD.EN.2024.05)

   * Dev Days 2024 (ja) Graphics Track Presentations (DD.JA.2024.05)

1. Select **Download Now**, and then wait for the .zip file to finish downloading.

1. Go to your local Downloads folder, and unzip (extract) the files from the compressed folder.

<a id="see-also"></a>

## See also

[Live Shader Debugging for Hang Investigation](../tools\tools-console\hix/live-debugging.md) 

