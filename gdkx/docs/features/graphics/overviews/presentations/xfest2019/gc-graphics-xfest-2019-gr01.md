---
title: "XF19: Xbox Series X&#124;S GPU overview presentation"
description: "Describes the Xbox Series X&#124;S GPU"
kindex:
- Xfest summaries
- Xfest 2019
- Xbox Series X|S GPU overview presentation
- Xbox Series X|S
- Xbox Series X
- Xbox Series S
- Xbox One
- Direct3D 11
- Direct3D 12
- DirectX Shader Compiler
- DXC
- Shader Model 6
- Sample feedback
- HTile
- Deferred Primitive Batch Binning
- DPBB
- HDR render target format
- Texture compatibility
- Full tile wave break
- Hardware display planes
- Conservative rasterization
- Rasterization Ordered View
- ROV
- Post-depth coverage mask
- UHD30
ms.topic: article
permissioned-type: private
ms.date: 02/05/2025
---

# Xbox Series X&#124;S GPU overview presentation

This topic describes the architecture of the Xbox Series X&#124;S GPUs and theoretical performance of the Xbox Series X, Xbox Series S, and Xbox One consoles. 
The Xbox Series X&#124;S GPUs have different hardware feature sets as compared with the Xbox One GPU. 
To take full advantage of the Xbox Series X&#124;S GPUs and to achieve the best in-game performance, it's important to understand its hardware. 

These details are subject to change in future Microsoft Game Development Kit (GDK) updates. 

> [!NOTE]
> This information was current as of November 2019. Several features might have changed or been updated since then. 
<!---
## In this topic

* [Hardware and software platforms](#hardware-and-software-platforms)
* [Xbox One and Xbox Series X&#124;S GPU architecture](#term-x1-and-term-scarlett-gpu-architecture)
* [Theoretical performance](#theoretical-performance)
* [New hardware features](#new-hardware-features)
* [Next steps](#next-steps)
* [See also](#see-also)
--->
<a id="hardware-and-software-platforms"></a>

## Hardware and software platforms

### Xbox Series X&#124;S hardware platforms

Xbox Series S is the new smallest, sleekest console from Microsoft. Xbox Series S is the successor to the Xbox One S with the design goal of 1440p at 60 frames per second (FPS). 

Xbox Series X is the most powerful console ever from Microsoft. Xbox Series X is the successor to Xbox One X with a design goal of 4K at 60 FPS.

Xbox Series S and Xbox Series X are cross compatible. They have the same:

* Hardware feature set.
* Executable and driver.
* Shaders and assets.
* Packages and disc.

Comparing Xbox Series X&#124;S with Xbox One:

* Xbox Series X&#124;S titles don't need to support Xbox One and vice versa.
* Xbox Series X&#124;S native titles are:
  * Direct3D 12.x only.
  * DirectX Shader Compiler (DXC) and Shader Model 6.0 or later only.
  * GDK only.
* Non-Xbox Series X&#124;S&ndash; native Xbox One titles run by way of the compatibility layer.
  * Xbox Series S follows the Xbox One S code path.
  * Xbox Series X follows the Xbox One X code path.
  * Performance is between Xbox One and Xbox Series X&#124;S-native.
* Compatibility supports:
  * Direct3D 11.x and Direct3D 12.x.
  * Direct3D Compiler (FXC) and DXC.
  * Xbox One Software Development Kit and GDK.
* Xbox One and Xbox Series X&#124;S compatibility break:
  * Various hardware feature sets.
  * Various executables and drivers.
  * Various shaders and assets.
  * Various packages and discs.

### Development hardware

Xbox Series X&#124;S has a new Development Kit, the Xbox Series X Dev Kit.
It has the following features.

* Extra memory (40 GB).
* Accurately emulates the Xbox Series X GPU.
* Conservatively emulates the Xbox Series S GPU.

The Xbox One Dev Kit is still required for Xbox One titles. 
The Xbox Series X Dev Kit can't emulate the Xbox One family GPU.

> [!NOTE] 
> Xbox Series X and Xbox Series S emulation isn't in the November 2019 GDK. 

### GPU reservation

GPU reservation has changed, but it still exists. 
There isn't a Kinect reservation, so you don't need to disable it. 
There is still a system reservation that occurs when the system renders something. 
System reservation is only taken as needed, uses up to two percent of the GPU, and is always variable.
System reservation can occur as follows.

* Interrupt at 60 FPS (old way)
* Synchronously at GPU `Present` at 30 FPS or 60 FPS (new way)

<a id="term-x1-and-term-scarlett-gpu-architecture"></a>

## Xbox One and Xbox Series X&#124;S GPU architecture

The Xbox One S and Xbox Series X&#124;S GPU architecture is represented in the following simplified block diagrams.

**Figure 1.  Xbox One S GPU simplified block diagram.**

![Xbox One S GPU simplified block diagram](xf19-gr01-s13.png)

Figure 1 represents the Xbox One S GPU. 
Note that the compute units are orange, the fixed function hardware is gray, and the memory caches are blue.

**Figure 2.  Xbox One X GPU simplified block diagram.**

![Xbox One X GPU simplified block diagram](xf19-gr01-s14.png)

Figure 2 represents the Xbox One X GPU. 
There is now more of everything.
Functional changes were also made. 
Notice that ESRAM was removed and that draw balancing was introduced to handle the increase in fixed geometry units at the front of the pipeline. 

**Figure 3.  Xbox Series S GPU simplified block diagram.**

![Xbox Series S GPU simplified block diagram](xf19-gr01-s15.png)

Figure 3 represents the Xbox Series S GPU. 
There are big differences as compared with the Xbox One block diagrams. 

* A new geometry engine (GE) at the beginning of the pipeline. 
* New groupings called *shader arrays* (SAs) that are outlined in orange. 
* Each SA has Work Group Processors (WGPs) that run shaders and render blocks (RBs), which output color and depth.
* The native unit of compute is now the WGP. 
* Only one pathway into memory&mdash;everything in the GPU communicates with memory through L2. 

The GE supports three pathways or modes: backward compatibility, legacy graphics, and a new hardware implementation of the previous geometry pipeline. 
Next Generation Graphics (NGG) generates geometry in a computer-like way, without a fixed-function front end.

**Figure 4.  Xbox Series X GPU simplified block diagram.**

![Xbox Series X GPU simplified block diagram](xf19-gr01-s16.png)

Figure 4 represents the Xbox Series X GPU. 
It has two shader engines (SEs). 
Each SE has two SAs for a total of four SAs. 
There are seven WGPs per SA. 
Xbox Series S has five WGPs per SA. 

### WGP

The overarching design goal of AMD for the Xbox Series X&#124;S WGP was to improve single-threaded performance and get small workloads through the pipeline more quickly.

**Figure 5.  WGP simplified schematic.**

![Work Group Processor simplified schematic](xf19-gr01-s19.png)

Figure 5 provides a simplified schematic of what's inside the WGP. 
Each WGP is equivalent to two CUs. 

### Single Instruction Multiple Data (SIMD) and wave comparison

**Xbox One:**

* SIMD16: processes a vector arithmetic logic unit (VALU) operation on 16 threads.
* Wave64: a group of 64 threads executing an instruction stream simultaneously.
* Four clocks per VALU.

**Xbox Series X&#124;S:**

* SIMD32: processes a VALU operation on 32 threads.
* Wave32: a group of 32 threads executing an instruction stream simultaneously.
  * Other wave types are on Xbox Series X&#124;S.
* One clock per VALU.

### General-purpose registers (GPRs) and occupancy comparison

**Xbox One wave64 on SIMD16**

* 256 vector general-purpose register (VGPRs) (all usable by a wave; multiples of 4). 
* 512 scalar general-purpose registers (SGPRs) (128 usable by a wave; multiples of 8). 
* Occupancy of 1&ndash;10 waves.

**Xbox Series X&#124;S wave32 on SIMD32**

* 1,024 VGPRs (256 usable by a wave; multiples of 8).
* 2,560 SGPRs (static allocation of 128 for a wave).
* Occupancy of 4&ndash;20 waves.

Occupancy remains equal in number of threads per SIMD lane.
However,  Xbox Series X&#124;S has less of a performance drop.

**Figure 6.  GPRs and occupancy tables.**

![GPRs and occupancy tables](xf19-gr01-s23.png)

Figure 6 compares GPRs and occupancy between Xbox One and Xbox Series X&#124;S.

**Figure 7.  Cache hierarchy for Xbox One and Xbox One X.**

![Cache hierarchy Xbox One and Xbox One X](xf19-gr01-s24.png)

Figure 7 shows the Xbox One and Xbox One X cache hierarchies.

**Figure 8.  Cache hierarchy for Xbox Series consoles.**

![Xbox Series consoles cache hierarchy](xf19-gr01-s25.png)

Figure 8 shows the Xbox Series consoles cache hierarchy.

**Figure 9.  Cache comparison.**

![Cache comparison](xf19-gr01-s26.png)

Figure 9 compares the Xbox One cache to the Xbox Series X&#124;S cache.

**Figure 10.  Example: RTV to SRV transition.**

![Example: RTV to SRV transition](xf19-gr01-s32.png)

Figure 10 compares a render target view (RTV) to Shader Resource View (SRV) transition on Xbox One to one of these transitions on Xbox Series X&#124;S.

<a id="theoretical-performance"></a>

## Theoretical performance

This section of the presentation describes the Xbox Series X, Xbox Series S, and Xbox One theoretical performance by using a series of tables and notes about the following.

**Speed and counts, CPU statistics, and post-cull geometry:**

* Xbox Series S versus Xbox Series X GPU speeds and counts 
* Xbox Series X&#124;S CPU statistics
* Xbox One and Xbox Series S geometry
* Xbox One and Xbox Series X geometry
* Post-cull geometry rate comparison with notes on pre-cull rates 

**Compute statistics:**

* Xbox One and Xbox Series S compute statistics
* Xbox One and Xbox Series X compute statistics 

**Texture numbers:**

* Xbox One and Xbox Series S texture numbers
* Xbox One and Xbox Series X texture numbers
* Compute and texture rate comparison between Xbox One and Xbox Series X&#124;S 

**Pixel numbers, rate comparison, and render backend:**

* Xbox One and Xbox Series S pixel numbers
* Xbox One and Xbox Series X pixel numbers
* Pixel rate comparison between Xbox One and Xbox Series X&#124;S
* Optimized render backend (RB+)

**Bandwidth, DRAM, and GPU comparison ranges:** 

* Xbox One and Xbox Series S bandwidth
* Xbox One and Xbox Series X bandwidth
* Optimal and standard DRAM bandwidth comparison between Xbox One and Xbox Series X&#124;S
* Approximate GPU comparison ranges for Xbox One and Xbox Series X&#124;S

<a id="new-hardware-features"></a>

## New hardware features

### Schedule

Some of the new hardware features have already been implemented in the November 2019 GDK.
Other features are scheduled for upcoming GDK releases or are implemented by request.
Some dates for features might change.

**November 2019 GDK:** 

* DirectX Raytracing (DXR). 
* Variable rate shading (VRS). 
* Mesh shaders. 
* Sampler Feedback. 

**Feature convergence across Xbox Series X&#124;S and Windows PC:**

* Already released:
  * DXR: October 2018.
  * DirectX Variable Rate Shading: May 2019.
* Available in Windows 10 Insider Preview Builds (20H1):
  * DXR tier 1.1.
  * DirectX Mesh Shader.
  * DirectX Sampler Feedback.
  * For more information about DirectX features, see [Dev Preview of New DirectX 12 Features](https://devblogs.microsoft.com/directx/dev-preview-of-new-directx-12-features/).

Let us know your feature priorities by using the GDK forums.

### AMD architecture information

**One architecture for cross-platform development:**

* The new cutting-edge graphics and compute architecture from AMD spans both the Xbox platform and the Windows platform.
* The new AMD RDNA architecture provides full support for raytracing, VRS, mesh shaders, and Sampler Feedback.
* Cross-platform raytracing with next-generation AMD graphics.

### NVIDIA architecture information

**NVIDIA Turing supports all the new DirectX 12 features:**

* DXR 1.1: DXR refined and NVIDIA RTX.
* Mesh shader: geometry processing reinvented.
* Sampler Feedback: fundamental texture building block:
  * Texture space shading and texture streaming.

**NVIDIA Nsight Graphics performance features:**

* Analyzes performance bottlenecks by using low-level performance counters.
* Optimizes shaders by reducing GPU latency caused by instruction stalls.
* GPU exceptions and triggered device recoveries (TDRs) can be easily discovered by using GPU crash dumps.
* Saves your frame to the hard drive and debugs Direct3D 12 and DXR rendering commands.
* Examines DXR acceleration structures to ensure that they're properly configured.
* Reduces acceleration structure build times with specialized range counters.

**PIX for Windows:**

* Performs well with NVIDIA GPUs.
* View API usage warnings that provide data on how to improve performance.
* Understands the GPU state by using hardware performance counters.
* Analyze GPU occupancy and high-performance counters for DXR.

### Intel architecture information

* Intel has a fully DirectX 12&ndash;compliant graphics processor.
* DirectX 12 updates provide richer worlds and more lifelike visuals.
* Intel Xe Architecture&ndash;based GPUs empower developers to take advantage of DirectX 12 features.

**Xbox Series X&#124;S core video capabilities:**

* Currently available:
  * H.264/Advanced Video Coding (AVC) and H.265/High Efficiency Video Coding (HEVC) decode up to 1080p at 30 FPS on Xbox Series S and Xbox Series X.
  * Matches Xbox One X feature parity.
* Upcoming work:
  * H.265/HEVC decodes up to 2160p at 30 FPS pending hardware performance.
  * H.264/AVC encodes up to 1080p at 30 FPS.
  * Display resolution can be traded for frame rate.
  * Total resource allocation for encoding and decoding up to UHD30 (3840p &#215; 2160p display resolution) pending hardware performance. 

<a id="next-steps"></a>

## Next steps

If you'd like to review information from the presentation materials that are related to this overview, download the following files from [Xbox Developer Download Secure Data Storage (SDS)](https://www.microsoft.com/en-us/software-download/gdk).

* Slide deck: XF2019_Graphics_01_Day1_Scarlett_GPU_Overview.pptx in Xfest 2019 Graphics Track PowerPoints ([2019.11]-Xfest2019GraphicsTrackPowerPoints.ZIP)
* Video presentation: XF2019_Graphics_01_Day1_Scarlett_GPU_Overview.mp4 in Xfest 2019 Graphics Track Videos ([2019.11]-Xfest2019GraphicsTrackVideos.ZIP)

<a id="gdk-graphics-presentations"></a>

### Download the Microsoft PowerPoint presentations and videos 

1. Go to [Game Development Kit (GDK) downloads](https://www.microsoft.com/en-us/software-download/gdk).

1. Under <b>Select file type</b>, select **Conference Materials**, and then select **Confirm**.

1. Under <b>Select build/version number</b>, choose one of the following graphics presentations.

   * Xfest 2019 Graphics Track PowerPoints

   * Xfest 2019 Graphics Track Videos

1. Select <b>Download Now</b>, and then wait for the .zip file to finish downloading.

1. Go to your local Downloads folder, and then unzip (extract) the files from the compressed folder.

<a id="see-also"></a>

## See also

[Xbox Series X&#124;S GPU overview](../features\graphics\overviews/gpu-overview.md)

