---
author: aablackm
title: "PIX GPU Captures"
description: "Your code can capture GPU timing data by using the PIX GPU Capture features."
kindex:
- PIX, GPU Capture
- PIX GPU Capture
- GPU Capture (PIX)
- PIX, PIXGpuBeginCapture
- PIX, PIXGpuEndCapture
- PIX, PIXGpuCaptureNextFrame
- PIXGpuBeginCapture
- PIXGpuEndCapture
- PIXGpuCaptureNextFrame
ms.topic: article
edited: 01/08/2020
ms.date: '08/01/2022'
permissioned-type: private
---

# PIX GPU Captures

GPU Captures are used to record all of the inputs and commands sent to the GPU, and then replay them for later analysis and experimentation.  There are two ways that you can create a GPU Capture:

*  [PIX UI GPU Capture](#ID4E5): This is great for taking captures of running titles.

*  [Programmatic GPU Capture](#ID4ERC): This is great for taking captures based on gameplay scenarios. For example, capture frames when you fire the plasma rifle.

GPU Captures are saved with the *.xpix* file extension. Note that the file extension has changed from .pix3.

&nbsp;
<a id="ID4E5"></a>
## PIX UI GPU Capture

Use PIX to take a GPU capture. To get started, make sure you have a title running with an instrumented driver and are connected to the Development Kit. The PIX UI should look something like the following figure.

![PIX UI](pix_gpu_fullscreen.png)
&nbsp;

### **Capture UI**

The controls for taking a GPU capture are in the upper part of the "Xbox Connection" view, which is docked to the upper left side of the window by default. Select the Options drop-down menu as shown in the following figure. The keyboard shortcut to expand or collapse the GPU Capture options is Ctrl+Shift+N.

![Option for GPU Capture](pix_gpu_options.png)
&nbsp;

### **Capture options**

The following options are available for GPU captures:

   *  Capture frame count: Use this to specify the number of frames to capture. Note that the capture will be larger and potentially more difficult to navigate as the frame count increases.
   *  Include local timing capture: This option will instruct PIX to take a short timing capture in addition to the GPU capture, to allow comparison between game runtime timing and timing reported by analysis of the GPU capture.
   *  Capture All GPU Mapped Memory: On Xbox Series X&#124;S platforms, by default only GPU accessed memory is captured.  This option instructs PIX to capture all memory regardless of GPU usage.  Selecting this option will make the capture size much larger, but will ensure that all resources will be captured, even if they are unused.
   *  Capture Entire GPU Accessed Textures and Buffers: On Xbox Series X&#124;S platforms, if you don't select the option to capture all GPU memory, you can control the capture of GPU-accessed resources.  These options are useful for viewing texture subresources, such as unaccessed MIP levels, or parts of buffers, such as partially traversed DXR acceleration structures, while still maintaining a relatively small capture file size. 
   *  Enable instant Analysis: This option causes PIX to use "instant analysis" to immediately analyze the GPU capture after it is captured, in the context of the running title.  During analysis, the title will remain running, but all title threads will be suspended.  When you are ready to end the analysis session, the title can be resumed by stopping analysis, or closing the capture.

After specifying options, select the Camera button to take the GPU Capture.  The keyboard shortcut to take a GPU capture is Ctrl+N. A new capture tab will get opened next to the devkit tab. You can save the capture to a file by selecting **Home** > **Save**. (The keyboard shortcut is Ctrl+S.)

&nbsp;
<a id="ID4ERC"></a>
## Programmatic GPU Capture

The GPU Capture methods capture the same data as using the PIX tool. The methods provide code-level control over the frame to be captured or when the captures start and end.

There are three methods in the ID3D12CommandQueue interfaces. Information is captured to a file on the console. The file has the .xpix extension, and needs to be copied to the development PC for analysis.

   *  [ID3D12CommandQueue.PIXGpuBeginCapture](/gaming/xbox-nda-docs/_content/gc/reference/graphics/d3d12_x/interfaces/id3d12commandqueue/methods/id3d12commandqueue_pixgpubegincapture): Use this method to capture a number of frames. Each call to **PIXGpuBeginCapture** must be paired with a call to **PIXGpuEndCapture**. The file isn't saved until the **PIXGpuEndCapture** call is complete.   
   *  [ID3D12CommandQueue.PIXGpuEndCapture](/gaming/xbox-nda-docs/_content/gc/reference/graphics/d3d12_x/interfaces/id3d12commandqueue/methods/id3d12commandqueue_pixgpuendcapture): Use this method paired with **PIXGpuBeginCapture**.   
   *  [ID3D12CommandQueue.PIXGpuCaptureNextFrame](/gaming/xbox-nda-docs/_content/gc/reference/graphics/d3d12_x/interfaces/id3d12commandqueue/methods/id3d12commandqueue_pixgpucapturenextframe): Use this method to capture a single frame. The call doesn't have to be contained within calls to **PIXGpuBeginCapture** and **PIXGpuEndCapture**.   

#### Tutorial for GPU Capture methods


This tutorial adds a frame capture to the Simple Triangle application.

   1. Write the simple triangle app as described in the Simple Triangle sample under [Microsoft Game Development Kit samples](../gdk-dev\development-downloads/gdk-samples-home.md), if you haven't done so already.

   1. Ensure that the app is prepared for PIX profiling. If you haven't done so already, please go through the [Setting up and getting started](../tools\tools-console\pix/setup-getting-started.md) guide.

   1. Add the following line wherever you want to capture the next frame.
      ```cpp
      HRESULT hr = m_commandQueue->PIXGpuCaptureNextFrame(0, L"D:\\TriangleCap.xpix");
      if (!SUCCEEDED(hr))
      {
        // GPU Capture wasn't successful. Handle the failure.
      }
      ```
   1. Open the **Xbox Gaming Command Prompt**  window, and then use the [remote tools](../../commandlinetools/commandlinetools.md) to copy the data file to a suitable folder on the development PC.
      ```
      xbcp xD:\TriangleCap.xpix C:\GPUCaptures
      ```

   1. Open the `C:\GPUCaptures\TriangleCap.xpix` file in PIX.   

## GPU Capture Cache Files (.pixcache)

To improve the user experience, PIX stores temporary data related to GPU captures on the console, and on the PC used to run PIX.  These files have the extension .pixcache. The functionality is controlled with this Setting: "Enable SSD cache"

### Console pixcache files

On the console, pixcache files are stored in the XD:\DRIVES\DEVELOPMENT\PIX directory.  Each capture is identified with a GUID (also shown in the "File Details" view in PIX).  Cache files are stored in a directory with this GUID name.

All cache files on the console can be listed using the xbdir command:
```
xbdir /s XD:\DRIVES\DEVELOPMENT\PIX
```
All cache files can be expunged from the console using the xbrmdir command:
```
xbrmdir /f XD:\DRIVES\DEVELOPMENT\PIX
```

### PC pixcache files

A folder named with the capture {GUID} is created in the %TMP%\PIX folder. There are up to 4 different files in the capture folder.

- pagefile.pixcache
  - The engine slowly backs the capture data to disk. This significantly reduces the working set of the engine over time.
- resources.pixcache
  - Collecting resources can be a timing consuming operation. If resources were collected during the session, they will be saved to disk. There is a current limitation, this functionality is not available when ExecuteIndirect is used.
- sqtt.pixcache
  - Timeline and Sqtt data is cached after running analysis. The data is populated on capture open, without a need to run analysis. Data is not requested the first time running analysis after open, thus making the operation a lot faster.
- bottlenecks.pixcache
  - Bottlenecks is cached after running analysis. This feature is only available for Xbox One Series consoles.

If there are any problems with capture open for using the cache files, or if the user desires to start without them, the following option is available: "Clear pixcache files before open"

PIX will warn and offer cleanup options if the disk drive where the %TMP% folder is located gets too low. The threshold is set by this option: "Storage free space warning threshold (GB)".

## What's next

Now that you know how to take a GPU Capture, let's delve further into to analyze the capture. Start by looking at the [GPU Capture Overview](pix-gpu-overview-page.md). Later, we'll look at the [Timeline View](../tools\tools-console\pix/pix.md), the [Pipeline view](../tools\tools-console\pix/pix.md), and run experiments with [Dr. PIX](../tools\tools-console\pix/pix.md).

## See also

 [Analyzing GPU performance](../features\graphics\overviews\presentations\xdd2024/gpu-performance-tips-and-tricks.md)

 [PIX](./pix-gpu-resources.md)



