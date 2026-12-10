---
author: aablackm
title: "Title Performance Overlay overview"
description: "Provides information about the Title Performance Overlay tool on the console, which shows a frames per second (FPS) performance graph while titles are running on development consoles."
kindex:
- TitlePerformanceOverlay
- Title Performance Overlay
- Performance Overlay
- Realtime Overlay
- Performance Graph
- GPU Performance
ms.author: copritch
ms.topic: article
edited: 03/31/2021
ms.date: '08/01/2022'
permissioned-type: private
---

# Title Performance Overlay

  
The Title Performance Overlay tool is designed to provide you with an easy and intuitive way to locate short-duration, transient frame-rate dips&mdash;even single-frame hiccups. These types of hiccups can be easy to visually miss when just playing a game. They can even be easy to miss when watching a simple frames per second (FPS) counter or tooling that's being displayed on a separate PC monitor.

This tool acts as a compliment to the existing suite of performance tooling such as [PIX System Monitor](../pix/pix-system-monitor.md). Title Performance Overlay provides the easiest way to locate where or what action within the title causes frame-rate issues. You can then identify exactly what needs further investigation by using PIX.

Most importantly, this tool doesn't interfere with the title's performance or behavior. It doesn't require any title modification and works with all versions of Direct3D, including debug, instrumented, and retail. It also neither incurs any performance or memory penalty on the title nor interferes with the operation of Variable Refresh Rate (VRR).

When enabled, Title Performance Overlay displays a graph along the bottom quarter of the display of the title's frame rate, frame time, GPU busy utilization, and tearing (figure 1).

Title Performance Overlay is only visible while a title is running with no other system rendering visible. If the guide, a notification, or other system UI appears, the overlay briefly disappears for the duration.

> [!NOTE]
> Title Performance Overlay is only available on Xbox Series X&#124;S. It's not available on the Xbox One family of consoles.

**Figure 1.  Title Performance Overlay example**  
![Screenshot of the Title Performance Overlay tool and a dolphin with an underwater blue background.](titleperfoverlay_dolphin_example.png)  

## Graphed data  

Title Performance Overlay displays four pieces of data.  

   * **Average Frames Per Second:** Graphed as the green line graph. This value is the average (over the past 60 frames) FPS of the title. The y-axis scale of the graphed data depends on the title's target frame rate. For details, see figure 2.
   * **Frame Time:** Graphed as the blue bar graph. This value is the duration that the frame was visible in milliseconds. Every bar is exactly one frame.  
   * **Tearing:** If the title causes tearing, a green/red vertical bar appears on the graph at the tearing frame. The vertical position of the green-to-red divide indicates where vertically along the display that the tear occurred. If no tearing occurred, no green/red bar is shown on the graph.
   * **GPU Busy Utilization %:** Graphed as the yellow line graph. This value is the percentage of time that the GPU was busy versus idle for this frame. This information can help you diagnose issues with dynamic resolution systems.  

   > [!NOTE] 
   > This value requires that the title be on the April 2021 Microsoft Game Development Kit (GDK) or later.  
   * **Dynamic Resolution Scaling:** Graphed as the purple bar graph. This value is the percentage of rendered resolution versus the maximum front buffer resolution. This information can help you diagnose issues with dynamic resolution systems.  For more details on how it is calculated, please see the Dyanmic Resolution Scaling section below.

   > [!NOTE] 
   > This value requires that the title be on the March 2022 Microsoft Game Development Kit (GDK) or later.  
   
**Figure 2.  Title Performance Overlay diagram**  
![A screenshot of a Title Performance Overlay diagram. It shows the following sections: Steady 60fps, Poor Frame Pacing, Tearing, Variable Refresh Rate, Low GPU Busy Utilization, Dynamic Resolution Scaling, and the Newest Frame.](titleperfoverlay_diagram.png)  


## Graph scale

Title Performance Overlay contains multiple pieces of data, each with its own graph axis scale.  

   * **X-Axis:** The x-axis of the graph is title-presented frames. If the title has a consistent frame rate, the graph advances at a constant rate. However, titles with an inconsistent frame rate or titles with higher or lower frame rates cause the graph to progress at a respective speed from left to right. This is normal and expected behavior because each blue frame time bar represents exactly one presented frame.
   * **Average Frames Per Second Y-Axis:** The y-axis scale for average FPS varies based on the title's target frame rate as set via [ID3D12Device::SetFrameIntervalX](/gaming/xbox-nda-docs/_content/gc/reference/graphics/d3d12_x/interfaces/id3d12device/methods/id3d12device_setframeintervalx). If your frame rate exceeds the graph's y-axis scale, the data isn't shown.
     * D3D12XBOX_FRAME_INTERVAL_120_HZ: the y-axis is 120 fps through 40 fps.
     * D3D12XBOX_FRAME_INTERVAL_60_HZ: the y-axis is 60 fps through 20 fps.
     * D3D12XBOX_FRAME_INTERVAL_40_HZ: the y-axis is 60 fps through 20 fps.
     * D3D12XBOX_FRAME_INTERVAL_30_HZ: the y-axis is 40 fps through 0 fps.
     * D3D12XBOX_FRAME_INTERVAL_24_HZ: the y-axis is 40 fps through 0 fps.
     * D3D12XBOX_PRESENT_FLAG_IMMEDIATE: the y-axis is 120 fps through 0 fps.
   * **Frame Time:** The y-axis scale for frame time is always a fixed 66.6 ms through 0 ms scale. If your frame time exceeds the graph's y-axis scale, the blue bar is clamped to a maximum of 66.6 ms and requires using PIX to further diagnose the long frame time.
   * **Tearing:** The y-axis for tearing represents the vertical position along the screen where the tear occurred. It's indicated by the position of the green-to-red divide in the bar. Tearing can be controlled by using [D3D12XBOX_PRESENT_PARAMETERS](/gaming/xbox-nda-docs/_content/gc/reference/graphics/d3d12_x/structs/d3d12xbox_present_parameters).
   * **GPU Busy Utilization %:** The y-axis scale for GPU busy utilization is a percentage from 100 percent to 0 percent.
   * **Dynamic Resolution Scaling %:** The y-axis scale for dynamic resolution scaling is a percentage from 100 percent to 0 percent.  The purple bar graph is inverted and extends from the top of the graph downward as the dynamic resolution drops.  For example, if the title has a maximum resolution of 3840x2160 but lowers resolution to 3200x1800, then the graph will show a dynamic resolution scaling decrease to 70 percent of the maximum resolution.


## Enabling Title Performance Overlay
 
Title Performance Overlay can be easily enabled in the following ways.

   * **xbconfig.exe:** Use the [Configuration (xbconfig.exe)](../commandlinetools/xbconfig.md) tool from an Xbox Gaming command prompt by using the following:
      ```
      xbconfig TitlePerformanceOverlay=true
      ```
   * **PIX System Monitor:** In PIX System Monitor by using the **Show FPS Overlay** button.
   * **Xbox Manager (XBOM):** In **Console Settings** under **Debug**.
   * **Xbox Device Portal:** In [Xbox Device Portal (Windows Device Portal on Xbox)](../wdp/wdp.md) in the **Settings** page under **Debug**.
   * **Share button shortcut:** For quick and easy access, the controller's **Share** button can be configured as a shortcut to immediately switch the overlay at any time. Enable this button by using the following steps.
      1. Select **Settings** > **System** > **Console info** on the console.
      1. Press&mdash;in order&mdash;the left bumper, the right bumper, the left trigger, and the right trigger.  
      1. Select the **Developer settings** button.
      1. Enable **Share button shows stats** by selecting it (figure 3).
 
**Figure 3.  Enabling the Share button shows stats shortcut for Title Performance Overlay**  
![Screenshot of the System Developer settings panel for Title Performance Overlay. Share button shows stats is outlined in green.](titleperfoverlay_settings_share_button.png)  


## Dynamic Resolution Scaling

The information for dynamic resolution scaling can be derived from one of two sources depending upon the title's needs.

   * **Automatic:** The resolution information can be determined from the dimensions of the front buffer and source rect regions.  This can be useful for titles who use the display hardware scaler for dynamic resolution scaling.
     * **Current Resolution:** The current resolution is taken from the [D3D12XBOX_PRESENT_PLANE_PARAMETERS::pSrcViewRects](/gaming/xbox-nda-docs/_content/gc/reference/graphics/d3d12_x/structs/d3d12xbox_present_plane_parameters)
     * **Maximum Resolution:** The maximum resolution is taken from the front buffer dimensions at the time it was created with the [D3D12_RESOURCE_DESC::Width and Height](/gaming/xbox-nda-docs/_content/gc/reference/graphics/d3d12_xs/structs/d3d12_resource_desc1)
   * **Title Provided:** Titles who implement custom in-engine scaling or other advanced techniques for dynamic resolution scaling have the option of providing the resolution information directly.  This can be done via providing a [D3D12XBOX_PRESENT_DESC](/gaming/xbox-nda-docs/_content/gc/reference/graphics/d3d12_x/structs/d3d12xbox_present_desc).  This option is great for many situations where the Automatic calculation is not appropriate.
     * **Current Resolution:** The current resolution is taken from [D3D12XBOX_PRESENT_TITLE_PERFORMANCE_OVERLAY::RenderResolutionWidth and Height](/gaming/xbox-nda-docs/_content/gc/reference/graphics/d3d12_x/structs/d3d12xbox_present_desc_title_performance_overlay)
     * **Maximum Resolution:** The maximum resolution is taken from [D3D12XBOX_PRESENT_TITLE_PERFORMANCE_OVERLAY::MaxResolutionWidth and Height](/gaming/xbox-nda-docs/_content/gc/reference/graphics/d3d12_x/structs/d3d12xbox_present_desc_title_performance_overlay)


## Variable Refresh Rate

The title performance overlay can be used to identify frames where Variable Refresh Rate has occurred.  This is not shown directly as a graphed value or color.  Instead, it can be inferred by the behavior of the Frame Time and Tearing graphs.  Without Variable Refresh Rate there are only two times the front buffer can flip in the hardware.  It can either flip during the vblank period without tearing and will be a multiple of 16.6ms for 60hz displays or 8.3ms for 120hz displays.  Or if it flips at any time outside of the vblank, there will be tearing.  If you see the Frame Time graph show the duration as non-multiple of the vblank without any tearing, then Variable Refresh Rate must have occurred to prevent the tearing.  An example of this can be seen above in Figure 2 Title Performance Overlay diagram.


## See also

[Configuration (xbconfig.exe)](../commandlinetools/xbconfig.md)  
[PIX System Monitor](../pix/pix-system-monitor.md)  
[ID3D12Device::SetFrameIntervalX](/gaming/xbox-nda-docs/_content/gc/reference/graphics/d3d12_x/interfaces/id3d12device/methods/id3d12device_setframeintervalx)  
[D3D12XBOX_PRESENT_PARAMETERS](/gaming/xbox-nda-docs/_content/gc/reference/graphics/d3d12_x/structs/d3d12xbox_present_parameters)  

