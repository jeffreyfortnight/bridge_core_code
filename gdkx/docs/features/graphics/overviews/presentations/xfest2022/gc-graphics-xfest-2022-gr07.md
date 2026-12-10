---
title: "XF22: Improvements to PIX for Xbox"
description: Describes enhancements to PIX on Xbox and priorities for the future
kindex:
- Xfest summaries
- Xfest 2022
- Exciting enhancements to PIX on Xbox
- Xbox Series X|S
- Xbox Series X
- Xbox Series S
- Xbox One
- PIX
- PIX performance
- Dr. PIX
- timing data
- Shader Trace view
- Trace Tokens
- Shader Stats panel
- PDB
- Slim PDB
- Shader Duration lane
- Active Contexts lane
- Execution Duration lane
- Occupancy lanes
- GPU Trace capture
- latency
- Shader Edit and Continue
- Continuous GPU captures
- variable rate shading
- VRS
- Pipeline view
ms.topic: article
permissioned-type: private
ms.date: 02/12/2025
---

# Improvements to PIX for Xbox

This article describes the improvements that the Xbox PIX team made in 2021, the improvements that are planned for 2022, and the long-term improvements that were planned for the future.  

> [!NOTE]
> This information was current as of April 2022. Several features have changed or been updated since then. 
<!--- 
## In this topic

* [PIX team 2021 highlights](#2021-highlights)
* [PIX team 2022 planning](#2022-priorities)
* [Long-term roadmap](#infinity-and-beyond)
* [Next steps](#next-steps)
* [See also](#see-also)
--->
This article is specific to the Xbox PIX tool. 
Several of the features are specific to the {% term scarlett-family %}. 

<a id="2021-highlights"></a>

## PIX team 2021: Improvement highlights

### Data accuracy

Based on feedback, the PIX team put lots of emphasis on ensuring that PIX is correct, that PIX itself has a good user experience, and that it's fast and responsive.

As part of the data-accuracy push, the PIX team ensured that what you see in PIX is what you'd expect to see in your title, and that the numbers in PIX are accurate and consistent with each other.

#### Timing data accuracy and consistency

Improvements included the following:

* **Bottleneck** and counter timelines were overhauled for more accurate and consistent results.
* The **Bottleneck** timeline and [**Dr. PIX**](../tools\tools-console\pix\gpu/pix-drpix.md) bottleneck experiments were updated for consistency.
* The **Counters** timeline and the **Event List Counters** panel were updated for consistency.

**Figure 1.  Dr. PIX Bottlenecks experiment.**

![Dr. PIX Bottlenecks experiment](xf22-gr07-s05.png)

Figure 1 shows a screenshot of the **Dr. PIX** **Bottlenecks** experiment that improves timing, data accuracy, and consistency. 

The PIX team focused on improvements to the captures, the **Timeline** view, to counters, and to **Dr. PIX**.
However, there were issues.
For example, views had numbers that didn't agree with each other, and timings were skewed by factors that were added by PIX during data collection and scaling.
These views are now consistent with each other.

#### Resource discovery

Improvements included the following:

* Accuracy in the resource list 
* New graphics features 
* Dynamic resource detection accuracy and increased speed from minutes to seconds 

To improve data accuracy, it was important to ensure that PIX showed the resources that you'd expect in the **Pipeline** view.
For example, new graphics features such as variable-rate shading (VRS), mesh shaders, and raytracing were added. 

Critical fixes were also done for scenarios such as **Edit and Continue**, aliased descriptor ranges, and determining dynamically indexed resources.

#### Shared memory playback

Improvements included the following:

* Accurate playback of shared and aliased memory
* Accurate debugging of shared memory resources and PIX playback

Improvements to shared memory usage ensured that multiple mappings of the same physical memory to different virtual addresses were accurately reflected in PIX.

### PIX performance

PIX captures continue to take quite a bit of time.
This is made worse when several captures are opened at the same time.
The PIX team focused on improving speed and decreasing memory use during the average PIX user workflow.

UX performance improvements were made in the following areas.

* Opening captures, especially large ones
* Running analysis on captures
* Opening the resource table
* Resolving PDBs in capture.

Memory use improvements included the following:

* Idle memory savings for multiple open captures
* Reduced in-memory size for captures

### {% term scarlett %} feature parity with {% term x1 %}

When PIX was initially released for {% term scarlett %}, it was missing features, like the **Bottlenecks** timeline, that were available for {% term x1 %}.
The **Bottlenecks** timeline has since been added for {% term scarlett %}.
This timeline displays GPU bottlenecks that are based on how the hardware is used.

**Figure 2.  PIX GPU Bottlenecks timeline.**

![PIX GPU Bottlenecks timeline view](xf22-gr07-s08.png)

Figure 2 shows the **Bottlenecks** timeline view. 

The [**Shader Trace**](../tools\tools-console\pix\gpu/pix-shader-trace-scarlett.md) view was also missing when PIX was released for {% term scarlett %}. 
This view has been added. 
It displays wave-level details about instruction execution and hardware use. 

The **Shader Trace** view:

* Provides a low-level view of shader performance.
* Traces individual shader waves and their instruction execution.
* Identifies performance bottlenecks.
* Displays the use of parallel execution units.

**Figure 3.  PIX Shader Trace view.**

![PIX Shader Trace view](xf22-gr07-s09.png)

Figure 3 shows the PIX **Shader Trace** view.

The hardware use section of the parallel execution units appears in the rows at the bottom of figure 3.

To view detailed information in the **Shader Trace** panel and the **Trace Tokens** panel, select a wave in the **Shader Trace** view. 

**Figure 4.  Dr. PIX Shader Stats panel and Trace Tokens panel.**

![Dr. PIX Shader Stats panel and Trace Tokens panel](xf22-gr07-s10.png)

Figure 4 shows the **Dr. PIX** **Shader Stats** panel and the **Trace Tokens** panel that appear when a wave is selected in the **Shader Trace** view. 

**Figure 5.  Dr. PIX Shader Stats panel.**

![Dr. PIX Shader Stats panel](xf22-gr07-s11.png)

Figure 5 shows the **Dr. PIX** **Shader Stats** panel.

The **Shader Stats** panel displays per-instruction statistics. 
It also shows shader performance that's based on stalls, dependencies, and overall execution flow.
Figure 5 has a list of instructions.
Each instruction has performance information, like the number of threads that visited that instruction and the stalls that incurred there.

**Figure 6.  Dr. PIX Trace Tokens panel.**

![Dr. PIX Trace Tokens panel](xf22-gr07-s12.png)

Figure 6 shows the **Dr. PIX** **Trace Tokens** panel.

The **Trace Tokens** panel displays raw trace data from the hardware. 

**Figure 7.  Dr. PIX and derived counters for {% term scarlett %}.**

![Dr. PIX and derived counters for {% term scarlett %} ](xf22-gr07-s13.png)

Figure 7 shows **Dr. PIX** and derived counters for {% term scarlett %}.

The PIX team has added some **Dr. PIX** experiments, including more experiments for new graphics features for {% term scarlett %}.
In addition, derived counters specific to {% term scarlett %} have also been added.
In figure 7, **Dr. PIX** and the counters appear for {% term scarlett %}, just as they do for {% term x1 %}. 

**Figure 8.  Drawn Pixels visualization for {% term scarlett %}.**

![Drawn Pixels visualization on {% term scarlett %}](xf22-gr07-s15.png)

Figure 8 shows the new **Drawn Pixels** visualizations for {% term scarlett %} .

The PIX team also added texture visualizations for {% term scarlett %}.
This includes a new **Drawn Pixels** visualization that shows which pixels were changed in that draw. 
Figure 8 shows the **Drawn Pixels** visualization at the bottom of the **Visualization** list.

### PDB work

The PIX team developed *slim PDBs* to enhance performance. 
Slim PDB files are generated with the `/Zs` compiler option. 
The resulting PDB file contains only the source files and compilation arguments. 
As a result, they're significantly smaller than the full PDB because shader debugging and inline high-level shader language (HLSL) are disabled. 
We recommend using slim PDBs instead of full PDB files.
They can be generated from slim PDBs in PIX.
However, full PDBs are necessary for analyzing complete shader debugging and HLSL information. 

**Figure 9.  PIX Command panel and the Generate full PDB button.**

![PIX Command panel and the Generate full PDB button](xf22-gr07-s16.png)

Figure 9 shows the PIX **Commands** panel. 
To generate the full PDB in PIX, select the **Generate full PDB** button.
 
#### PDB search optimization

The PIX team also worked on optimizing the PDB searching and caching system in PIX.
Searching is now considerably faster.
PIX now supports .zip files for collections of PDBs. 
In multiple capture scenarios, the captures share the same PDB cache and can scale to hundreds of thousands of PDBs.

For more information, see [Shader PDBs in PIX](../tools\tools-console\pix\gpu/pix-shader-pdbs.md).

### Timeline view

The **Timeline** view has three new lanes.

* **Shader Duration** lane
* **Active Contexts** lane
* **Occupancy** lanes

#### Shader Duration lane

The **Shader Duration** lane tracks the shader duration per draw/dispatch cycle and determines how long each stage takes. 

**Figure 10.  PIX Shader Duration lane.**

![PIX Shader Duration lane](xf22-gr07-s18.png)

Figure 10 shows the PIX **Shader Duration** lane.

Each bar in figure 10 represents an individual draw or dispatch.
The gray within each bar is where the draw or dispatch was active, but no shader waves were running. 
Within each bar, there's also a color that corresponds to the time duration when specific shaders were running. 

The type of shader is specified by color. 
Decode the shaders by using the legend on the left side of the lane. 
For example, the vertex shaders are green and the geometry shaders are red. 
If you hover over a specific draw or dispatch, detailed information appears such as the **Global ID**, the **TOP** (Top-of-Pipe) to **EOP** (End-of-Pipe) information, how long all the shaders took, and then the individual shader-stage time breakdown.

#### Active Contexts lane

The **Active Contexts** lane tracks context usage and helps you reduce context rolling.

**Figure 11.  PIX Active Contexts lane.**

![PIX Active Contexts lane](xf22-gr07-s19.png)

Figure 11 shows the PIX **Active Contexts** lane. 

In figure 11, the **Active Contexts** lane, graphed over time, shows the number of graphics contexts that are in use.
Color and height show how many contexts are in use. 
The smaller the bar, or the greener the bar, the less contexts are in use. 
Hovering over the **Active Contexts** lane shows the specific contexts that are in use. 
Each context color matches the colors in the **Execution Duration** lane.

#### Occupancy lanes

The **Occupancy** lanes show the shader-related hardware state as your shaders run. 
These lanes track several occupancy types.
They include the following:

* **Wave Occupancy**
* **Thread Occupancy**
* **VGPR Occupancy** (vector general purpose register)  
* **LDS Occupancy** (local data share) 
* **Scratch Occupancy** (Graphics and Compute scratch)

All lanes other than **Wave Occupancy** are {% term scarlett %}-only
We recommend reviewing the **Occupancy** lanes to see high-level hardware performance data about your running shaders.

**Figure 12.  PIX Occupancy lanes.**

![PIX Occupancy lanes](xf22-gr07-s20.png)

Figure 12 shows the PIX **Occupancy** lanes. 

Each occupancy lane is a percentage graph that's based on resource usage relative to the maximum amount that the hardware provides. 
For example, the wave occupancy at the selected global ID in figure 12 shows that there are 298 out of the total 1,040 possible waves currently in flight, which is 28.7%. 
Each occupancy lane shows hardware information and relevant information from the shader in the tooltip that appears when you hover over the current global ID.

### Title performance overlay

The **Title Performance Overlay** provides an easy and intuitive way of finding short-duration, transient framerate drops in real time by using an overlay with your title. 

**Figure 13.  PIX Title Performance Overlay.**

![PIX Title Performance Overlay](xf22-gr07-s21.png)

Figure 13 shows the PIX **Title Performance Overlay** at the bottom of the screen, rendered over a title. 
The overlay doesn't interfere with the title's performance, memory, or variable refresh rate (VRR), and requires no title modification.

**Figure 14.  PIX Title Performance Overlay: Value (y) axis graph and value (x) axis.**

![PIX Title Performance Overlay: Value (y) axis graph and value (x) axis](xf22-gr07-s23.png)

Figure 14 shows the y-axis graph and x-axis in the **Title Performance Overlay**. 

The y-axis graph show the following:

* Average FPS (bright green)
* Frame time (blue)
* Tearing (dark red)
* GPU busy use percentage (yellow)

The x-axis shows the title-presented frames where each blue frame time bar represents one presented frame.

#### Title Performance Overlay: Enable Options

Enabling the **Title Performance Overlay** is done by using one of the following:

* `xbconfig`
* PIX System Monitor
* Xbox Manager
* Xbox Device Portal
* Controller **Share** button

Using `xbconfig`, set the `TitlePerformanceOverlay` option to either true or false, shown as follows.

`xbconfig TitlePerformanceOverlay=true` 

**Figure 15.  PIX System Monitor: Show FPS Overlay button.**

![PIX System Monitor: Show FPS Overlay button](xf22-gr07-s24.png)

Figure 15 shows the **PIX System Monitor** and the **Show FPS Overlay** button. 
Select it to switch between on or off. 

**Figure 16.  Xbox Manager and Xbox Device Portal settings.**

![Xbox Manager and Xbox Device Portal settings](xf22-gr07-s25.png)

Figure 16 shows the **Xbox Manager** and **Xbox Device Portal** settings with the **Enable title performance overlay** option selected. 
Both settings are on their respective **Debug** tabs.  

**Figure 17.  Controller Share button.**

![Controller Share button](xf22-gr07-s26.png)

Figure 17 shows the PIX **Controller Share** button in the console's **Settings**. 

The **Controller Share** button can map the console's **Share** button on your controller to turn on the title performance overlay. 

### Memory Timeline

#### Memory usage over time

The **Memory Timeline** is a completely new feature for debugging your memory use throughout a capture. 
Use this timeline to view how resources are laid out in memory over time, in either physical or virtual memory. 

**Figure 18.  PIX Memory Timeline.**

![PIX Memory Timeline](xf22-gr07-s27.png)

Figure 18 shows the PIX **Memory Timeline**. 
Resource aliasing is indicated in this figure by a crosshatch pattern, showing where resources overlap in memory.

**Figure 19.  Memory use over time.**

![Memory usage over time](xf22-gr07-s28.png)

Figure 19 shows memory use over time. 
Hover over a segment in the **Memory Timeline** to see which resources are allocated in that space at that point in time. 
In the selected portion of figure 19, two textures are aliased&mdash;an Unordered Access View (UAV) and a Shader Resource View (SRV).

#### Resources panel

The **Resources** panel lists the resources in the **Memory Timeline**.
It shows helpful information about resources.
They include links to the **API Object** table and the **Resources** table.

**Figure 20.  PIX Resources panel.**

![PIX Resources panel](xf22-gr07-s29.png)

Figure 20 shows the PIX **Resources** panel. 

#### Options panel

The **Options** panel controls what you view in the **Memory Timeline**. 
The panel filters information based on global IDs, memory type, and specific resource bindings. 

**Figure 21.  PIX Options panel.**

![PIX Options panel](xf22-gr07-s30.png)

Figure 21 shows the PIX **Options** panel. 

### GPU Capture options

Two **GPU Capture** options have been added for {% term scarlett %}.

* **Capture All GPU Mapped Memory**
* **Enable Instant Analysis**

**Figure 22.  GPU capture option: All GPU Mapped Memory.**

![GPU capture option: All GPU mapped memory](xf22-gr07-s31.png)

Figure 22 shows the **Capture All GPU Mapped Memory** options. Use them to specify what you want to capture. 

* **Capture Entire GPU Accessed Textures**
* **Capture Entire GPU Accessed Buffers**

Previously, PIX captured only access memory. 
However, you might have scenarios where you want to capture all the GPU mapped memory or the resource memory.
For example, when you use **Edit and Continue**, you might change the mips in a texture that a shader is accessing.

The other option is **Instant Analysis**.
Use it to take a capture and run analysis without exiting your title. 
This significantly accelerates capture and analysis workflow to tens of seconds. 
When the analysis is done, the title continues running and the capture is closed. 

**Figure 23.  GPU Capture: Instant Analysis option.**

![GPU Capture: Instant Analysis option](xf22-gr07-s32.png)

Figure 23 shows the **Enable Instant Analysis** option in the **GPU Capture** panel. 

**Figure 24.  PIX Instant Analysis option selected.**

![PIX Instant Analysis option selected in PIX](xf22-gr07-s33.png)

Figure 24 shows the **Instant Analysis** option selected in PIX when a title is running. 

### ExecuteIndirect PIX settings

Using `ExecuteIndirect` in PIX can be a challenge, especially if you have GPU-generated arguments that are non-deterministic. 
There are two scenarios that create this challenge: when the draw order changes and when the draw count changes.

* Changing draw order:
  * The typical scenario.
  * Dispatch output produces a different output ordering of arguments each time it executes.
  * For example, [Draw 0] of `ExecuteIndirect` might be a different draw each time.
* Changing draw count:
  * A less typical scenario, but it's more problematic than changing draw order because PIX needs to determine whether to add or subtract draws or renumber global IDs. 

To work around these scenarios, the PIX team added a PIX setting for {% term scarlett %} and another one for {% term x1 %}. 

For {% term scarlett %} we recommend that you use the **Use Captured ExecuteIndirect args** option in the **Settings** view.
This forces PIX to use the execute indirect arguments that were previously captured, making draws and bindings completely deterministic. 
This option may cause incorrect rendering when contents of generated SRV or UAV buffers change per-playback, due to mismatched captured arguments and playback arguments. 

For {% term x1 %}, we recommend that you use the **Force collapse multi-draw ExecuteIndirect packets** option.
This makes PIX collapse the executed indirect packets into a single event and eliminates non-deterministic data. 
`ExecuteIndirect` becomes an opaque monolith, obscuring individual draws.

There are caveats for both options. 
If a capture is causing the GPU to stop responding, we recommend that you turn on the settings for {% term scarlett %} or {% term x1 %} .

<a id="2022-priorities"></a>

## PIX team 2022 planning

The PIX team's planning and priorities for 2022 include the following improvements and new features.

* User-experience performance
* **GPU Trace** captures
* Raytracing
* Latency and `PresentX`
* **Continuous GPU** captures
* Shader Edit and Continue
* Memory-use tools
* **Dr. PIX** VRS experiments and a texture viewer

### User-experience performance

PIX performance is a top priority for the PIX team.
The goal is to make your interaction with PIX more responsive and improve its speed when switching between captures.
The PIX UI has been redesigned.
In particular, the layout editor has been completely redone. 

#### The new PIX look

**Figure 25.  Comparison of the new PIX layout with the previous PIX layout.**

![Comparison of the new PIX layout with the previous layout](xf22-gr07-s38.png)

Figure 25 shows the previous PIX layout and compares it to the new layout.
It has significant space savings, changing how PIX looks.

#### PIX layout editor comparison

**Figure 26.  Previous PIX layout editor.**

![Previous PIX editor](xf22-gr07-s39a.png)

Figure 26 shows the previous PIX layout editor. 

**Figure 27.  New PIX layout editor.**

![New PIX editor](xf22-gr07-s39b.png)

Figure 27 shows the new PIX layout editor. 

The layout editor is no longer a selectable dropdown list of views.
It's now a more interactive, flexible interface that's available everywhere in PIX. 
An overlay appears over each view space, describing what you can do in that space.
In the new layout, each space can contain a view, tab, or tab group. 

**Figure 28.  Example of a space within PIX.**

![Example of a space within PIX](xf22-gr07-s40.png)

Figure 28 shows an example of a space in PIX that has a tab named **State**. 
A tab can have a view.
The tab in figure 28 named **State** contains the title's Direct3D state view.
The view within a tab can be changed, and tabs can be renamed. 
Tab groups are multiple tabs within the same space. 

Available features include the following:

* Add or remove views.
* Split spaces horizontally or vertically.
* View multiple saved layouts.
* Minimize spaces.

### GPU Trace captures

**GPU Trace** captures are lightweight captures of GPU profiling data that are available on {% term scarlett-family %}. 
Use this new capture type to view your hardware counters, bottlenecks, and occupancy in real time without having to stop your title. 
Occupancy and counter data are stored in the capture. 
Review performance numbers without running the analysis on the console. 
**GPU Trace** captures are saved with the .xpix file extension.

### Raytracing

#### Raytracing: PDBs

Raytracing has three sources of PDBs: DirectX Intermediate Language (DXIL) libraries, Raytracing pipeline state objects (RTPSOs), and collections.

For DXIL libraries, embed debugging information. 
We recommend that you build collections offline because of the high cost of linking at runtime. 
Future plans include support for slim PDBs. 

For RTPSOs and collections, call the [SetCompileTimeShaderPdbPathX](/gaming/xbox-nda-docs/_content/gc/reference/graphics/d3d12_xs/interfaces/id3d12device8/methods/id3d12device8_setcompiletimeshaderpdbpathx) API to specify the PDB creation path where the PDBs will be dumped, shown as follows. 

`D3DINLINE void SetCompileTimeShaderPdbPathX(
      _In_ const wchar_t* pShaderPdbPath)`

If you compile at runtime, copy the PDBs off the console.

When you have these PDBs, pass them into PIX by using the usual PDB dialog that you see when you open a capture. 

#### Raytracing: Shader debugging

PIX supports raytracing shader debugging that's based on the ray ID. 
The debugging session starts in the scheduler and goes to your shader functions. 

The shader debugging steps are as follows.

1. Begin the debugging session by selecting the green arrow button. 
The session breaks into the first executed instruction. 
1. Search for the `s_swappc` instruction. 
1. Place a breakpoint on `s_swappc`. 
1. Select **Run**, and then step into the function. 
1. Place a breakpoint on `s_swappc`. 
1. Select **Run** again to go to the next `s_swappc` call. 
1. Repeat this process to step into all the functions that the scheduler calls. 

When PDBs are resolved, you'll see the HLSL source as you debug the shader.

PIX prompts you to resolve PDBs when it encounters functions that don't have resolved PDBs. 
After they're resolved, switch to HLSL and then select the **Current Location** button to go to the function location and continue debugging in HLSL. 
If RTPSO PDBs are in the PDB search paths, PIX resolves them as usual.

**Figure 29.  PIX with a prompt for an unresolved PDB.**

![PIX with prompt for unresolved PDB](xf22-gr07-s53.png)

Figure 29 shows PIX with an unresolved PDB. 

#### Raytracing: Resources

The **Pipeline** view and the resources table now display used resources by function instead of displaying all bound resources. 

**Figure 30.  PIX Pipeline view.**

![PIX Pipeline view](xf22-gr07-s55.png)

Figure 30 shows the PIX **Pipeline** view. 

In addition, the acceleration structure viewer has had several improvements, including several rendering options. 

* A heatmap mode shows the hotspots in the scene.
The redder the scene, the more ray intersections are computed for that particular scene.
* View your top-level acceleration structure (TLAS) boxes on different levels.
* View the rays themselves. 
Use a slider to control how long the rays are.

### Latency and PresentX

Use the  [PresentX](/gaming/xbox-nda-docs/_content/gc/reference/graphics/d3d12_x/interfaces/id3d12commandqueue/methods/id3d12commandqueue_presentx) API for explicit control over latency. 
The APIs in `PresentX` give you more precise latency tracking within PIX by using [D3D12XBOX_FRAME_PIPELINE_TOKEN](/gaming/xbox-nda-docs/_content/gc/reference/graphics/d3d12_x/enums/d3d12xbox_frame_pipeline_token) passing between the [WaitFrameEventX](/gaming/xbox-nda-docs/_content/gc/reference/graphics/d3d12_x/structs/d3d12xbox_wait_frame_object_list) and the `PresentX` calls. 
Timing captures use the token to determine where sources of latency are in your title.

### Continuous GPU captures

PIX now supports continuous GPU captures for taking very long GPU captures without interrupting your title. 
This feature helps you debug sporadic corruption that's difficult to identify in a single frame or when a GPU stops responding and is hard to debug.

### Shader Edit and Continue

The PIX team plans to improve the shader [Edit and Continue feature](../tools\tools-console\pix\gpu/pix-edit-and-continue.md) by fixing previous issues with data accuracy and crashes in PIX. 
This involves the complete replacement of the Pipeline State Object (PSO) interface to minimize the effect of edits and improve accurate timing and performance data.
We're also adding support for editing your hardware registers in the **GPU State** view. 
To make edits easier, we're adding descriptions to the registers that can be edited.
We're also adding a consolidated **Edit History View** to see your edits in chronological order, all in one place.

For more information, see [PIX Edit and Continue](../tools\tools-console\pix\gpu/pix-edit-and-continue.md).

### Memory-use tools 

The PIX team has plans to add tools that will help you better understand memory use in your titles. 
The general goal is to find what memory can be optimized and freed. 
For example, the goal includes categorizing memory for easier profiling and identifying oversized textures, buffers, and unused assets in memory.

### Dr. PIX VRS experiments and a texture viewer

The remaining items planned for 2022 are the following:

* A new **Dr. PIX** VRS experiment that tests how VRS affects your title. 
* A new texture viewer that flips your images horizontally or vertically.

<a id="infinity-and-beyond"></a>

## Long-term roadmap

The long-term roadmap for PIX improvements includes the following:

* Raytracing Edit and Continue. It will enable Edit and Continue with raytracing shaders.
* Edit-and-continue features to compare values between the edited state and the original state for the GPU State view and the Command Disassembly view.
* Memory edits will add support for editing memory within PIX.
* **Dr. PIX++**:
  * Persistent experiments that will use the Edit and Continue framework to reflect experiments throughout PIX.
  * Custom experiments where you will be able to create your own **Dr. PIX** experiments that can be shared between users.
* PIX **Checklist**:
  * Async compute usage. 
  * Mesh shader use for performance gains. 
  * VRS use for better performance at the same visual quality.
  * Generate {% term lockhart %} optimization tips in an {% term anaconda %} capture.
* Capture-level analysis:
  * Resource dependency graph for better analysis of draw dependencies across passes.
  * Custom visualizations for virtual geometry, shadows, and textures. 

This is planned work. We don't know when these features will be available.

<a id="next-steps"></a>

## Next steps

If you'd like to review information from the presentation materials related to this overview, download the following files from [Xbox Developer Download Secure Data Storage (SDS)](https://www.microsoft.com/en-us/software-download/gdk).

* Slide deck: GR07_Exciting Enhancements to PIX on Xbox.pptx in Xfest 2022 Graphics Track PowerPoints (Xfest2022GfxPPTs.ZIP)
* Video presentation: GR07.mp4 in Xfest 2022 Graphics Track Videos (Xfest2022GfxVids.ZIP)


### Download the Microsoft PowerPoint presentations and videos 

1. Go to [Game Development Kit (GDK) downloads](https://www.microsoft.com/en-us/software-download/gdk).

1. Under <b>Select file type</b>, select **Conference Materials**, and then select **Confirm**.

1. Under <b>Select build/version number</b>, choose one of the following graphics presentations.

   * Xfest 2022 Graphics Track PowerPoints

   * Xfest 2022 Graphics Track Videos

1. Select <b>Download Now</b>, and then wait for the .zip file to finish downloading.

1. Go to your local Downloads folder, and then unzip (extract) the files from the compressed folder.

<a id="gdk-graphics-samples"></a>

### Download the {% term gdkname\long %} console samples

1. Go to [Game Development Kit (GDK) downloads](https://www.microsoft.com/en-us/software-download/gdk).

1. Under <b>Select file type</b>, select **GDK**, and then select **Confirm**.

1. Under <b>Select build/version number</b>, choose the most recent **Microsoft GDKX (Sample only)** option.

1. Select <b>Download Now</b>, and then wait for the .zip file to finish downloading.

1. Go to your local Downloads folder, and then unzip (extract) the files from the compressed folder.

1. Select **GDKSamples** > **Graphics**, and then search for the sample.

<a id="see-also"></a>

## See also

[PIX](../tools\tools-console\pix/pix.md)

[Dr. PIX](../tools\tools-console\pix\gpu/pix-drpix.md)

