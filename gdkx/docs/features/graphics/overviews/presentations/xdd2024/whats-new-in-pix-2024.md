---
title: "What's new in PIX in 2024"
description: "Describes the improvements in PIX in 2024."
ms.topic: overview
ms.date: 08/22/2024
permissioned-type: private
---

# What’s new in PIX in 2024

> [!NOTE]
> This article is based on the *What's new in PIX* presentation given at Xbox Dev Days 2024. This information was current as of May 2024. Several features might have changed or been updated since then.

Both PIX on Xbox and PIX on Windows have introduced several new features and improvements to enhance game performance and debugging capabilities. This article summarizes the key updates and how they can streamline your development process.

## PIX performance

PIX performance has had significant improvements, making it a valuable tool for game development. The latest updates have focused on enhancing developer iteration time by reducing capture and analysis durations by over 50%. Most capture data now stays on the console until it's needed, which speeds up the iteration process. Also, there are new compression schemes for GPU capture files and secondary analysis capabilities by using cached data. These enhancements help ensure that you can quickly and efficiently debug and optimize your games. This gives you a smoother and more streamlined development workflow.

### PIX on Xbox and PIX on Windows: UX performance

The PIX UX performance improvements focused on enhancing the efficiency and effectiveness of the UI for PIX on Xbox and PIX on Windows. 

Reports of choppy and sluggish behavior in the PIX UI led to an investigation. It revealed suboptimal use of the UI framework called Windows Presentation Foundation (WPF). This WPF suboptimal use caused significant work on the main thread, which caused the sluggishness. To resolve this, efforts focused on making the PIX engine more asynchronous. More operations are now done in parallel, like opening files or counter collection. 

### Developer iteration time improvements in PIX on Xbox GPU captures

#### Local storage mode

*Local Storage Mode* is a feature that improves iteration times by 50% or more. This mode operates by retaining most of the captured data on the console's SSD drive. This minimizes the amount of data transferred when you open a file. As a result, you can do an analysis immediately without the delay that's typically associated with data transfer.

**Figure 1.  PIX on Xbox GPU capture.**

![PIX on Xbox GPU Capture](xdd24-gr03-s06ax.png)

Figure 1 shows the **GPU Capture** panel and the **Use Local Storage** option selected. 

A notable advantage of Local Storage Mode is the ability to take multiple captures and then decide which ones to save. This process is expedited, because taking and analyzing captures is quick. Time is spent only on copying data for the captures that are saved.

Alternatively, use the Download button on the capture to initiate a background transfer of the capture to the PC.

**Figure 2.  PIX on Xbox GPU capture Download button.**

![PIX on Xbox GPU Capture download button](xdd24-gr03-s06bx.png)

Figure 2 shows the GPU capture download button highlighted in red. 

This feature is currently off by default to allow further testing. However, you're encouraged to try the feature and provide feedback to [PIX Customer Feedback](mailto:pix@microsoft.com). 

#### Analysis performance

A new compression scheme has been implemented for GPU capture files and all PIX network transfers. This enhances the efficiency of data storage and transmission. More data is now collected in parallel, streamlining the analysis process.

A new counter collection strategy was shipped in March 2024. Previously, to get the averages, all counters at all levels and hierarchies were collected. Data collection now prioritizes top-level PIX events, displaying them first. Leaf nodes are collected later in the background. This approach ensures that critical data is readily accessible. Averaging passes have been reduced from 48 in October 2023 to 19 in March 2024. 

#### Secondary analysis capabilities using cached data

*Secondary analysis* is the second time you run an analysis on the same capture. By caching capture data to the console and using a PC-side data cache for the Timeline, you can significantly reduce the time that's required for analysis. This approach gives you parallel collection of Timeline data. Critical information is readily available but without the need for repeated data fetching. Use the cached data to quickly access and analyze performance metrics, identify bottlenecks, and make informed decisions to optimize your games. This streamlined process not only improves iteration times but also provides a more responsive and efficient analysis workflow.

### Developer iteration time improvements in PIX on Windows GPU captures

PIX on Windows has had its analysis performance improved by displaying basic data before an analysis starts. This streamlines the process. You can now get immediate access to information like bound resources and API objects, and views like state view, descriptor heaps, shader table, and the resource history view. This saves time and provides a more intuitive experience. Start-up time is now ten times faster in some scenarios compared to earlier versions of PIX on Windows. 

Additional analysis performance features include the following.

* The pipeline tab now populates more rapidly.  
* Shader Access Tracking is now an optional feature. To enable this feature, select the **Gather Accessed Resources** button.
* Updated GPU vendor plug-ins have improved data collection speeds.

We are actively working to ensure that PIX on Windows matches the capabilities of PIX on Xbox.

## PIX on Xbox GPU debugging

Previously, GPU debugging was a secondary scenario for PIX. Because of the advancements in GPU technology, it's now one of the most important scenarios. The latest updates in PIX on Xbox GPU debugging introduce several powerful features that are designed to enhance the debugging process and make it more efficient. The new features include the following:

* Shader exceptions in live debugging
* Shader exceptions in GPU captures
* Invocations window for live debugging
* Thread monitoring in Watch view
* Shader symbols views
* Support for DirectX Raytracing (DXR) shader debugging

### Shader exceptions in live debugging

You can now handle shader exceptions in live debugging. You can:

* Detect errors in shader programs running on the GPU.
* Identify issues in numerical computations.
* Catch memory access violations.

When any of these exceptions occur, the debugger pauses the execution of your game at the point of the error. You can inspect the state of the game, including variables, memory, and the call stack. They show you what went wrong and why.

**Figure 3.  PIX on Xbox Live Shader Debug.**

![PIX on Xbox Live Shader Debug](xdd24-gr03-s10x.png)

Figure 3 shows the PIX on Xbox Live Shader Debug dialog.

### Shader exceptions in GPU captures

Shader exceptions can now be viewed on GPU captures. The shader exception view provides detailed information about exceptions that occurred throughout the frame. The view is in Tools next to Dr. PIX, Shader Trace, and Memory Timeline.

This view displays a list of graphics identifiers (GIDs) where exceptions are thrown. For each GID, the view shows a list of shaders where exceptions occur, identified by their hash. Expand these entries to see all the exceptions thrown within that shader. For every exception, you get the function name, source code line, program counter value, exception hit count, and exception type. You can also go immediately to the debugger to test each shader.

Results can be further filtered. For example, you can select a range of GIDs, a subset of exception types, and see which shaders are affected.

Memory exceptions in PIX on Xbox are still being worked, but numeric exceptions are fully functional.

**Figure 4.  Shader Exceptions view.**

![Shader Exceptions view](xdd24-gr03-s11x.png)

Figure 4 shows the Shader Exceptions view.

### Invocations window for live debugging

Shader exceptions in live debugging are now visible in the Invocations and Watch windows. You can see the source code location where the exception was thrown, whether the thread was alive, the type of wave (64 versus 32), and the program counter line. 

**Figure 5.  Invocations window for live debugging.**

![Invocations window for live debugging](xdd24-gr03-s12x.png)

Figure 5 shows the Invocations window for live debugging.

### Threads in Watch view

A new Watch view feature shows all wave lanes in the Watch view. This provides you with one view of the entire wave. Previously, you had to change which invocation you were looking at to see the lanes. 

There are several configuration options to filter the results on. You can watch all lanes, a specific range, only active/inactive lanes, or the lanes belonging to a quad.

**Figure 6.  PIX Watch view.**

![PIX Watch view](xdd24-gr03-s13ax.png)

Figure 6 shows the PIX Watch view.

**Figure 7.  Lane configuration options.**

![Lane configuration options](xdd24-gr03-s13bx.png)

Figure 7 shows lane configuration options.

### Shader Symbols view

The Shader Symbols view replaces the pop-up dialog that used to appear when a capture was opened. Now, a warning appears, followed by a dedicated view. It shows which symbols are loaded and unloaded. Previously, what wasn't working was the only thing shown. There's now a comprehensive view of what's present. You can also add and remove symbol paths and rescan Program Database (PDB) paths if needed.

**Figure 8.  Shader Symbols view.**

![Shader Symbols views](xdd24-gr03-s14x.png)

Figure 8 shows a Shader Symbols view with 39 unresolved shader PDBs.

### Support for DXR shader debugging

DXR shaders on PIX on Xbox are now on par by using other debugging types for generating PDBs, discovering these PDBs in PIX, loading them, and debugging any part of the shader. 

DXR shader symbols differ slightly from what's usually recommended. For other shader stages, the recommendation is for slim PDBs. Compile by using a different set of flags to get a slim PDB, and later PIX can regenerate the debug information from it. This is convenient because full PDBs are large and expensive to use.

For DXR, we recommend using embedded PDBs. They work better by using current tooling. There are fewer DXR shaders compared to others for permutations.

When stepping into `TraceRays()`, the debugger starts at the driver’s `TraceRay` implementation. Continue stepping from there, or place breakpoints in your high-level shader language (HLSL) shaders to go immediately to where you want to investigate.

For PIX on Windows, the following shader types are now supported for debugging.

* `RayGen` shaders
* `ClosestHit` shaders
* `AnyHit` shaders
* `Miss` shaders

## GPU hang analysis

GPU hang analysis is essential for maintaining the performance and reliability of gaming graphics. It involves detecting and resolving issues that cause the GPU to stop responding. These issues can significantly affect the gaming experience. By analyzing GPU hangs, you can identify bottlenecks, optimize performance, and ensure that the game runs smoothly on various hardware configurations.

### PIX on Xbox GPU hang analysis during development

GPU hang analysis can be the most challenging aspect of game graphics development. A new GPU hang screenshot capture feature was introduced in the March 2024 GDK. It captures a screenshot of the game if a GPU hang occurs on a local kit. This feature isn’t currently supported in retail because of privacy concerns. For local developer mode captures, add a blob to the .hix file by using the `Add_Blob_to_GPU_Hang_DumpX` API. Within your handler, call this API to add custom metadata to the report.

The advantage of the blob file is that studios or publishers often have their own tracking and internal telemetry. They provide better insights into where players were in the game when the GPU hang occurred. This allows them to add context to their hang investigations.

The development PIX events and markers are as follows.

* `PIXBeginEvent`
* `PIXEndEvent`
* `PixSetMarker`

### GPU hang analysis in retail environments

In the retail environment, hang dumps (.hix files) are available in Partner Center. These files capture hardware and game information, automatically analyze the hang dump, and then point to the root cause of the hang. This unified approach to offline and live debugging in PIX enhances the efficiency of GPU debugging.

> [!NOTE]
> Please reach out to your Developer Partner Manager (DPM) to get access to the .hix files. 

The `Retail` PIX events and markers are as follows.

* `PixBeginRetailEvent`
* `PixEndRetailEvent`
* `PIXSetRetailMarker`

On debug and instrumented devices, the `Retail` APIs function the same as their non-retail counterparts. Using PIX `Retail` markers results in a performance hit, similar to standard PIX markers.

## GPU performance analysis

GPU performance analysis using PIX involves some key elements that help you optimize and debug your games for better performance and stability. The main components are as follows.

* GPU Captures: Records all Direct3D 12 API calls made by the game, including their parameter data. This gives you a range of debugging and analysis features.
* Timing Captures: Combines both CPU and GPU profiling data into a single capture for in-depth game analysis. This data is gathered while the game is running and uses minimal overhead.
* Shader Explorer: Helps improve and iterate on shader performance and register usage. You can use it from a GPU capture, an HLSL shader source, or from a shader .pdb file.
* Bottleneck identification: Provides tools like GPU Trace for occupancy measurement and bottleneck identification.
* Memory and resource management: Provides a faster API Objects Summary view, new features like the Texture MIP Statistics view and more.
* Raytracing: Includes new features like coloring by surface-area heuristic cost and per-instance heat maps for detailed analysis in the Acceleration Structure Viewer.

### PIX on Xbox performance analysis: GPU Trace

The GPU Trace tool offers a fast and comprehensive way to get a high-level overview of occupancy measurement and bottleneck counters collection. This is done without taking and replaying a GPU capture. One of this tool's key features is that the performance measurements and timelines are from the running game’s execution. GPU Trace records the performance as it was executed in the actual running game, providing more accurate data for complex overlapping workloads. This contrasts with GPU captures, which replay the GPU work and might miss small details of performance from CPU-GPU interaction and synchronization. For details about GPU Trace, see [Rapid performance investigation with GPU Trace](./xdd2024/gc-graphics-xdd-2024-gr09.md).  

**Figure 9.  GPU Trace tool.**

![GPU Trace tool](xdd24-gr03-s21x.png)


Figure 9 shows an example of the PIX on Xbox GPU Trace tool.

When capturing GPU data, start by examining the GPU command queues execution lanes. This shows the various events that ran during the capture on each active queue. 

**Figure 10.  GPU Trace execution lanes.**

![GPU Trace execution lanes](xdd24-gr03-s22x.png)

Figure 10 shows the Graphics queue, three Compute queues, and the GPU context visualizer. 

**Figure 11.  GPU Trace occupancy lanes.**

![GPU Trace occupancy lanes](xdd24-gr03-s23x.png)

Figure 11 shows the occupancy view. It reveals occupancy not only for shader engine 0, as in a regular GPU capture, but also in finer detail, like per shader array, per workgroup processor, and even per Single Instruction Multiple Data (SIMD).

Occupancy data can be color-coded based on the API stage. For example, yellow represents compute waves. Green represents vertex waves. This is the default color scheme, but it can be changed to a different visualization mode. For instance, Wave Mode shows Wave32 in one color and Wave64 in another. Active Threads color the waves based on the percentage of active threads within the wave. 

You can also expand each SIMD to view the wave distributions throughout the event. This helps you identify issues that are usually difficult to find, like wave imbalances between SIMDs. 

**Figure 12.  GPU Trace wave occupancy.**

![GPU Trace wave occupancy](xdd24-gr03-s24x.png)

Figure 12 shows the GPU Trace wave occupancy view.

Hardware and software counters can be graphed in the timeline. To capture these counters, select them before starting the GPU trace. This gives you quick and precise bottleneck identification, like high parameter cache stalls or drops in cache-hit efficiency.

**Figure 13.  GPU Trace hardware counters.**

![GPU Trace hardware counters](xdd24-gr03-s25x.png)

Figure 13 shows the GPU Trace hardware counters.

### Shader Explorer

The Shader Explorer feature became publicly available in the October 2023 GDK. Use this feature to look at factors that affect shader performance, like register pressure and lifetime, variables to registers mappings, instruction execution cost, issue rates, and more. Shader Explorer is designed for rapid iteration of shaders, so you can experiment by using different approaches and see what works best. Start using Shader Explorer from a GPU capture, an HLSL shader source, or a shader .pdb file.

Use a GPU capture to make various changes within the tool, and then return them to the capture to see the immediate effects in the frame. 

For more information about the Shader Explorer, see [Optimizing shader performance with PIX’s Shader Explorer](gc-graphics-xdd-2024-gr06.md.

### Bottleneck identification

The March 2024 GDK introduced a parameter cache bottleneck feature that helps visualize areas where the parameter cache might be under pressure. As the cache fills up, the system may slow down, which can affect the speed and efficiency of wave exports. This could lead to longer export times or even failures if the system is unable to allocate the necessary resources. Bottleneck identification is crucial for reclaiming game performance.

For more information and bottleneck examples see [GPU performance tips and tricks](gc-graphics-xdd-2024-gr08.md).

## Raytracing

### PIX on Xbox DXR: Acceleration Structure viewer 

The Acceleration Structure viewer in PIX on Xbox has been improved. New features include:

* Coloring to reflect surface area heuristic (SAH) costs or branches.
* A per-instance heat map view to easily find optimization opportunities.
* An editable top-level acceleration structure (TLAS) section for modifying TLAS inputs and seeing the resulting bounding volume hierarchy (BVH) and its effect on timings. 

**Figure 14.  PIX on Xbox Acceleration Structure viewer.**

![PIX on Xbox Acceleration Structure viewer](xdd24-gr03-s29x.png)

Figure 14 shows the PIX on Xbox Acceleration Structure viewer.

For detailed information about this view and DXR on Xbox, see [Xbox raytracing: performance and optimization](./xdd2024/gc-graphics-xdd-2024-gr07.md).

### PIX on Windows DXR: Acceleration Structure viewer

The PIX on Windows Acceleration-Structure Viewer now has a ray-visualization view, for seeing how rays are cast onto the geometry and then tracing them. Each traced ray is invoked by a specific call to `DispatchRays()` in the event list. This represents both primary and secondary rays. However, unlike PIX on Xbox, ray colors and heat map features can't be implemented here because of limited insights into BVHs. In addition, there are no time stamps in HLSL on PC.

A new hierarchy tree view is also now available. It shows the instances and geometries that make up your TLAS and bottom-level acceleration structures (BLASs). This view has information about each instance or geometry, including its size, flags, transform, and other properties. You can also show or hide each individual instance or geometry in the viewer and sort your BLASs by size within the TLAS.

**Figure 15.  PIX on Windows Acceleration Structure viewer.**

![PIX on Windows Acceleration Structure viewer](xdd24-gr03-s30x.png)

Figure 15 shows the PIX on Windows Acceleration Structure viewer.

PIX on Windows also has an Invocations view feature. Use this view to see all `ClosestHit`, `AnyHit`, `Miss`, or `Callable` shader invocations for a specific `DispatchRays()` event. This view also provides relevant information on the ray origin, dispatch indices, shader type, and direction.

**Figure 16.  PIX on Windows Invocations view.**

![PIX on Windows Invocations view](xdd24-gr03-s31x.png)

Figure 16 shows the PIX on Windows Invocations view.

## Memory and resources

PIX offers several powerful features to help you understand and optimize memory usage. This is especially important for platforms that have limited memory, like the Xbox Series S. A March 2024 GDK update provided an additional 500 MB of memory for these consoles, offering more flexibility in resource management.

### PIX on Xbox API Objects Summary view

The API Objects Summary view in PIX on Xbox shows all the Direct3D API objects in a capture. Previously, this view had performance issues and was challenging to navigate because there were lots of objects. The API view now starts with a summary view that populates faster than the detailed view. You can still toggle between the two views in the UI.

**Figure 17.  PIX on Xbox API Objects Summary view.**

![PIX on Xbox API Objects Summary view](xdd24-gr03-s33x.png)

Figure 17 shows the PIX on Xbox API Objects Summary view.

Pivots were also added to the summary view. Use them to quickly find the information you need. They make it easier to identify which elements are consuming the most memory, like resource-typed objects.

For example, use the following steps to find out which resources are taking up the most memory.

1. Go to the API Object Summary view.
1. Filter to show only resources.
1. Find the **Size** column.
1. Select the header of the size column to sort elements by size.

**Figure 18.  PIX on Xbox API Objects Summary view filtered on size.**

![PIX on Xbox API Objects Summary view filtered on size](xdd24-gr03-s34x.png)

Figure 18 shows the API Objects Summary view with the **Size** column highlighted.

#### Pipeline State Object view

The Pipeline State Object view has been available since the June 2023 GDK. The performance and accuracy of this view have been continually improved. One key feature is the filter button. It filters out all unused pipeline state objects (PSOs) in the capture, showing only what is being used. This makes the view much more useful when doing a GPU capture.

A history tab now shows which GIDs use the selected PSO. You can also select the shader stage from a dropdown menu, and the middle section displays the shaders bound to this PSO. This view also includes edits made in PIX on the shader sources.

**Figure 19.  PIX on Xbox Pipeline State Object view.**

![PIX on Xbox Pipeline State Object view](xdd24-gr03-s35x.png)

Figure 19 shows the Pipeline State Object view with the shader stage dropdown menu and the **Filter** button outlined in red.

#### PIX on Xbox Texture MIP Statistics view

The Texture MIP Statistics view provides valuable insights into how many texture fetch requests each resource has received. For a GPU capture, this view displays all the MIP requests made to that resource during playback and indicates the highest MIP level requested.

This view is useful for performance investigations. It can help identify if a resource is unnecessarily creating MIPs that are never requested or if there is a texture that only MIP 0 is requested for. These insights can be a starting point for optimizing resource usage.

**Figure 20.  Texture MIP Statistics view.**

![PIX on Xbox Texture MIP Statistics view](xdd24-gr03-s36x.png)

Figure 20 shows the Texture MIP Statistics view.

#### PIX on Xbox Edits view

The Edits view is a comprehensive tool for tracking changes. Use it to access all current edits, revert them, and view a list of all the GIDs affected by these changes. This view is especially useful for making changes without the trouble of finding them later.

Right-click any edit to compare it to the original source. This provides a difference between the original shader and the edited version. You can use your preferred file comparison tool, like WinDiff or Beyond Compare. Set this up in the general settings, and PIX will use your tool as the default for diffing edits.

**Figure 21.  Edits view.**

![PIX on Xbox Edits view](xdd24-gr03-s37x.png)

Figure 21 shows the Edits view with **Compare with original source** outlined in red.

## Memory and resource live views

New live views have been added for managing memory and resources. Previously, the System Monitor in PIX showed counters, the Remote View, and connection status. Views from GPU captures are integrated into the live view mode. 

### PIX on Xbox live GPU views


**Figure 22.  PIX on Xbox live GPU views.**

![PIX on Xbox live GPU views](xdd24-gr03-s39x.png)

Figure 22 shows the live GPU view on PIX on Xbox. The play/pause button (outlined in red) is next to the status indicator. It shows that the Development Kit is connected. 

To view the contents of the Live Tools views, pause the game. Live Tools is located in the tab next to System Monitor.

#### Live memory allocation graphs

The memory allocation graphs show detailed information about your game's memory usage. This includes the memory allocation between the game and the system and its memory usage for textures, render targets, and buffers. This feature is designed to improve memory savings on the Xbox Series S consoles.

**Figure 23.  Live memory allocation graphs.**

![PIX on Xbox Live memory allocation graphs](xdd24-gr03-s40x.png)

Figure 23 shows Live Memory allocation graphs on PIX on Xbox. 

#### Live API Objects view

The Live API Objects view has been integrated into the Live tools section. By pausing the game and sorting by size, you can quickly identify the large elements and see what is loaded versus what isn't. Do these checks directly from the Live view. This eliminates the need for a GPU capture.

**Figure 24.  PIX on Xbox Live API Objects view.**

![PIX on Xbox Live API Objects view](xdd24-gr03-s41x.png)

Figure 24 shows the Live API Objects view on PIX on Xbox.

The features that were introduced in the October 2023 GDK are now enhanced by the Texture Viewer in Live views. It was released in the March 2024 GDK. This new functionality shows you images in the Texture Viewer when you select API objects. You can evaluate pixel contents, size, format, and color distribution using the histogram section.

The goal of this view is to help you quickly identify issues, like large mono-color textures that might have been left in by mistake. This process is performed outside a GPU capture. This gives you quick investigations and improved iteration times.

**Figure 25.  PIX on Xbox live Texture viewer.**

![PIX on Xbox live Texture viewer](xdd24-gr03-s42bx.png)

Figure 25 shows the Texture viewer on PIX on Xbox. 

## PIX on Xbox Mesh and Texture Viewer extensibility

Mesh and Texture Viewer extensibility is a new feature introduced in PIX on Xbox in August 2024. PIX has various ways to visualize textures in a draw or dispatch. For instance, mesh and texture viewer extensibility can view render targets in wireframe mode, see the overdraw of each pixel, or determine which pixels were drawn versus not drawn in the current event.

This new feature provides custom visualizations by using compute shaders for buffers and textures. Whenever you select a texture or buffer resource in the PIX pipeline view, you can switch visualizations by choosing from a list of custom options that are available in the visualization dropdown menu. 

**Figure 26.  Visualization dropdown menu.**

![Visualization drop-down menu](xdd24-gr03-s44x.png)

Figure 26 shows the visualization drop-down menu and options.

Examples of how to do custom visualizations are included in the Extensibility folder within the GDK binaries directory of the GDK. These examples serve as samples that you can learn from, edit as needed, and then see the results in PIX.

#### Enable Mesh and Texture Viewer Visualization

The Mesh and Texture Viewer Visualization feature is off by default. You can reenable it in PIX settings. To locate your custom shaders, add their location to the Extensibility paths. 

You'll need to supply the relevant header files if you want to expose your project header files to the compute shaders; for example, to reference a constant buffer that you've defined in your project.

**Figure 27.  Enable Mesh and Texture Viewer visualization.**

![Enable Mesh and Texture Viewer Extensibility](xdd24-gr03-s45x.png)

Figure 27 shows the Enable Custom Mesh and Texture Viewer Visualization checkbox and the extensibility and search paths.

### Extensibility programming model

PIX compiles shaders so that you have access to all resources bound through the call. Special registers provide access to all resources that are available to the selected draw or dispatch. Examples include the following:

* `PixExt_SelectedResourceRegister`: Gives access to the resource that's currently selected in the pipeline view 
* `PixExt_RenderTargetRegister0`: RTV0 
* `PixExt_IndexBufferRegister`: Index buffer
* `PixExt_VertexBufferRegister0`: Vertex buffer 0 
* `PixExt_IndirectArgs`: Indirect arguments buffer

The resulting data is sent back to the Texture and Mesh Viewer by using special functions. Examples include the following:

* `void PixExt_StorePixel_Int(uint2 offset, int4 pixel)`
* `void PixExt_StoreVertex(uint offset, float4 vertex)`

#### Extensibility function declaration

The visualization is defined in a compute shader that you provide. PIX reinterprets the input data and generates a mesh or an image. The `PixExt_ComputeInput` struct, is an optional helper `struct` that can be supplied to the compute shader’s entry point. This must be named `main`. This `struct` encapsulates the typical compute shader system values and is shown in the following example.

```cpp
// Main function arguments
struct PixExt_ComputeInput
{
    uint3 dispatchThreadId : SV_DispatchThreadID;
    uint3 groupId : SV_GroupID;
    uint3 groupThreadId : SV_GroupThreadID;
    uint groupIndex : SV_GroupIndex;
};
```

#### Texture Viewer extensibility examples

The following is an example of a sample compute shader that's included in the March 2024 GDK. It checks for `NaN` values and uses magenta to color any found pixels.

```cpp
// Highlight Inf and NaN in a floating point texture with magenta.
Texture2D<float4> SelectedTexture : PixExt_SelectedResourceRegister;
[numthreads(8, 8, 1)]
void main(PixExt_ComputeInput input)  {
   float4 value = PixExt_ SelectedTexture.Load(int3(input.dispatchThreadId.xy, 0));
   if (	isinf(value.x) || isnan(value.x) || 
      isinf(value.y) || isnan(value.y) || 
      isinf(value.z) || isnan(value.z) || 
      isinf(value.w) || isnan(value.w)  )
      value = float4(1.0f, 0.0f, 1.0f, 1.0f);
      PixExt_StorePixel_Float(input.dispatchThreadId.xy, value);
}
```

The `PixExt_SelectedResourceRegister` API call references the selected resource in the pipeline view. This eliminates the need to manually point to this resource from the compute shader. In the following example, the value from the input texture is loaded by using the dispatch thread ID as texture coordinates.

```cpp
// Highlight Inf and NaN in a floating point texture with magenta.
[numthreads(8, 8, 1)]
void main(PixExt_ComputeInput input)  {
   float4 value = PixExt_SelectedResourceRegister.Load(int3(input.dispatchThreadId.xy, 0));
   if (	isinf(value.x) || isnan(value.x) || 
      isinf(value.y) || isnan(value.y) || 
      isinf(value.z) || isnan(value.z) || 
      isinf(value.w) || isnan(value.w)  )
      value = float4(1.0f, 0.0f, 1.0f, 1.0f);
      PixExt_StorePixel_Float(input.dispatchThreadId.xy, value);
}
```

In the next example, the `PixExt_StorePixel_Float` API call writes into the output resource. It's a texture for the texture visualizer. For the mesh visualizer, the output is an index and vertex buffer pair used by PIX to render the output mesh.

```cpp
// Highlight Inf and NaN in a floating point texture with magenta color. 
Texture2D<float4> SelectedTexture : PixExt_SelectedResourceRegister;
[numthreads(8, 8, 1)]
void main(PixExt_ComputeInput input)  {
   float4 value = SelectedTexture.Load(int3(input.dispatchThreadId.xy, 0));
   if (	isinf(value.x) || isnan(value.x) || 
      isinf(value.y) || isnan(value.y) || 
      isinf(value.z) || isnan(value.z) || 
      isinf(value.w) || isnan(value.w)  )
      value = float4(1.0f, 0.0f, 1.0f, 1.0f);
      PixExt_StorePixel_Float(input.dispatchThreadId.xy, value);
}
```

## Direct3D feature support

Direct3D feature support has been added to PIX on Xbox and PIX on Windows as shown in the following table.

| **PIX on Xbox** | **PIX on Windows** |
| ---------- | ---------- |
| Enhanced barriers | Enhanced barriers |
| Rasterized order views | Rasterized order views |
| `DirectML` | `DirectML` |
| - | Work graphs |
| - | GPU upload heaps  |
| - | Non-normalized sampling |
| - | Independent Direct3D devices |

Enhanced barriers have been part of Direct3D feature support in PIX on Xbox since the March 2023 GDK. Support for rasterized order views (ROVs) was introduced in the March 2024 GDK. This feature shows when ROVs are used in a shader. The resources bound show as ROVs instead of standard Unordered Access views (UAVs). Support for `DirectML` support in PIX on Xbox. For more information, contact your Microsoft account manager. 

PIX on Windows supports enhanced barriers, ROVs, and `DirectML`. Support was also added for work graphs, GPU upload heaps, non-normalized sampling, and multiple Direct3D devices in a game. 

## PIX Timing Capture performance

Timing Capture performance has been improved by accelerating symbol loading and overhauling PIX events to reduce CPU overhead.

### Timing Capture features

In addition to performance improvements, new features have been added to Timing Captures. These include the following.

* Summary view
* Checklist
* Circular Timing Captures
* Memory view
* Metrics view Consolidated Events Editor
* Sampled Functions Flame graph

### Summary view

The Summary view was enhanced to provide more information than before. 

**Figure 28.  Summary view.**

![Summary view](xdd24-gr03-s57x.png)

In Figure 28, the file details, including file location, recovery and GDK versions, graphics driver type, and memory pool sizes for the GPU and CPU, are displayed in the upper-left corner. CPU memory usage and availability values are shown in the top-right corner. The bottom-left corner displays the five PIX events that have the highest hit counts. CPU utilization percentages are graphed per core in the bottom-right corner.

**Figure 29.  Summary view of a GPU capture.**

![Summary view of a GPU capture](xdd24-gr03-s58x.png)

In GPU captures, no markers are displayed. Figure 29 shows the longest top-level PIX events, the longest frames, and links to the events within the capture, located in the top left, top right, and bottom views, respectively.

**Figure 30.  Summary view of the largest API Objects allocated.**

![Summary view of the largest API Objects allocated](xdd24-gr03-s59ax.png)

In Figure 30, the Summary view displays the largest API objects allocated during the capture and provides an overview of CPU thread/core usage. This displays the core utilization by different threads. Thread names are listed in the leftmost column.

The Summary view also has a more detailed view of CPU thread or core use as compared to general CPU core use as shown in Figure 31.

**Figure 31.  Summary view of CPU thread/core Use.**

![Summary view of CPU thread/core Use](xdd24-gr03-s59bx.png)

### Checklist

The PIX Checklist feature is generated by using GPU captures. Since the October 2023 GDK, it has been extended to CPU Timing Captures as well. Detection rules are being added. You'll be able to add your own custom rules.

**Figure 32.  Checklist view.**

![Checklist view](xdd24-gr03-s60x.png)

Figure 32 shows an example of the Checklist and its rules.

### Circular Timing Captures

The Circular Timing Capture mode was introduced in the October 2023 GDK. This mode was previously known as Continuous Timing Captures. Use this mode to start a capture and let it run. It saves only the last few seconds of the capture after you stop it. This mode is particularly useful for capturing long-running issues that are difficult to find, like intermittent behavior that appears to have bugs in it occurring randomly after extended periods of play.

APIs to programmatically support this mode were released in the March 2024 release. You could then integrate this mode into your automation scenarios. However, GPU time stamp data isn't supported in this mode. There are currently no plans to incorporate it. If this feature would be beneficial for you, contact the [PIX team](mailto:pix@microsoft.com). 

**Figure 33.  Circular Timing Captures.** 

![Circular Timing Captures](xdd24-gr03-s61x.png)

Figure 33 shows the dialog for enabling Circular Timing Captures. 

### Memory view

A new Memory view is now available in Timing Captures as of the March 2024 GDK. This provides a powerful tool for analyzing memory usage in your game development projects. It allows you to record detailed information about memory allocations and identify potential memory leaks. To enable this feature, activate at least one of the allocation types or page fault events.

After enabling the necessary settings, run the Timing Capture as usual. After the capture is complete, the Sample Memory Access view appears. It displays the allocations that are performed by the game during the capture. This view provides insights into where allocations occur over time and the allocation type (CPU, GPU, or tooling).

Note that this is a sampling-based approach, so it might not capture 100% of allocations.

**Figure 34.  Enable Memory view settings.**

![Enable Memory view](xdd24-gr03-s62x.png)

Figure 34 shows the Enable Memory view settings.

**Figure 35.  Sample Memory Access view.** 

![Sample Memory Access view](xdd24-gr03-s63x.png)

Figure 35 shows the allocation type that was analyzed and the selected time range at the top-right corner. The series of purple rectangles represents the memory mappings. Blue is for CPU allocations, purple is for GPU, and gray is for tooling. Each box in the map represents a memory allocation at a specific address. The size of each box is relative to the allocation size. A text description of the block is displayed when you hover over the box.

You can filter on the following properties for the allocations that are displayed. 

* Time range
* Memory page size (for example, show only 64 KB allocations)
* Designation (CPU, GPU, or tooling)

### Consolidated Events Editor

The Metrics view Consolidated Events Editor feature automatically collapses events together from multiple frames by using specified grouping patterns. Edit the regular expression to fit your naming schemes.

For example, you might name your events by using a sequential numbering pattern (update1 in frame1, update2 in frame2, and update3 in frame3). You can easily group them by using regex. Use them to analyze the set of events as a group. This is useful for identifying outliers or other patterns that might not be visible when looking at a single event.

**Figure 36.  Metrics view Consolidated Events Editor.**

![Metrics view Consolidated Events Editor](xdd24-gr03-s64x.png)

Figure 36 shows an example of the Consolidated Events Editor.

### Sampled functions flame graph

Sampled function flame graphs are a new feature in PIX. These graphs display which functions were called during an event by using the graph that appears directly below the event names. The graph is generated using samples, so a higher sampling rate results in greater precision.

Flame graphs are valuable for visualizing the entire tree of called functions and their approximate durations within the timeline.

**Figure 37.  Sampled functions flame graph.**

![Sampled functions flame graph](xdd24-gr03-s65x.png)

Figure 37 shows an example of a flame graph. 

## PIX layouts

PIX layouts can be customized. Figure 38 shows the layout of a view in PIX and highlights what can be customized. 

A view consists of a slot header and one or more slots. You can move views into any slot header and select them to display in the associated slot. If no other slots are grouped in a specific screen area, a slot can be displayed without a slot header.

**Figure 38.  PIX layout.**

![PIX layouts](xdd24-gr03-s67x.png)

### Collapsable slots

Figure 39 shows how views can be collapsed by selecting the Minus button in the slot header. Selecting this button again retrieves the slot. 

**Figure 39.  Collapsible  slots**

![Collapsible slots](xdd24-gr03-s68x.png)

### Enable layout design mode

Figure 40 shows the icon for rearranging your views. Select the Design Mode icon next to the connected devkit name and IP address to begin the process. 

**Figure 40.  Enable layout design mode.**

![Enable layout design mode](xdd24-gr03-s69ax.png)

### Design mode

Figure 41 shows the dialogue that appears when design mode is activated. Note the New Window and the New Tab buttons that are highlighted in green. For more information about Layout Design mode, see [Configuring the PIX UI](../tools\tools-console\pix/configuring-pix.md). 

The option to save your favorite layouts has been added. Occasionally, a new GDK release will reset PIX to the default layout to show relevant changes. If you install a new GDK and prefer your custom view over the default, you can easily revert to your saved layout by selecting from the menu. 

**Figure 41.  Design mode.** 

![Design mode](xdd24-gr03-s69bx.png)

### Alternate layouts dialog

Figure 42 shows the dialog for restoring alternate layouts.

**Figure 42.  Alternate layouts dialog.**

![Alternate layouts dialog](xdd24-gr03-s70x.png)

## Next steps

If you'd like to review the presentation materials related to this overview, download the following files from [Xbox Developer Download Secure Data Storage (SDS)](https://www.microsoft.com/software-download/gdk).

* Slide deck: G03.EN_Whats_New_In_PIX.XboxDevDays2024.pptx in Dev Days 2024 US Graphics Track Presentations (en-US) (May 2024) (DevDays2024USGraphicsTrackPresentations-en-US-May2024.ZIP)
* Video presentation: G03US.EN_WhatsNewInPIX.XDD2024.mp4 in DevDays2024-enGraphicsTrackVideos-DD.EN.2024.05.ZIP

### Download the Microsoft PowerPoint presentations and videos 

1. Go to [Game Development Kit (GDK) downloads](https://www.microsoft.com/en-us/software-download/gdk).

1. Under **Select file type**, select **Conference Materials**, and then select **Confirm**.

1. Under **Select build/version number**, choose the following graphics presentations.

   * Dev Days 2024 US Graphics Track Presentations (en-US) (May 2024)

   * Dev Days 2024 (en) Graphics Track Videos (DD.EN.2024.05)

1. Select **Download Now**, and then wait for the .zip file to finish downloading.

1. Go to your local Downloads folder, and unzip (extract) the files from the compressed folder.

<a id="see-also"></a>

## See also

[PIX](../tools\tools-console\pix/pix.md)

[A tour of the new PIX Checklist](../xfest2022/gc-graphics-xfest-2022-gr01.md)

[Improvements to PIX for Xbox](../xfest2022/gc-graphics-xfest-2022-gr07.md)

