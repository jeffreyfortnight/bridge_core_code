---
author: sdgmiller
title: "Frame scheduling and presentation on Xbox One"
description: "Swap chains are not supported in the Microsoft GDK Game OS.  Direct3D resources capable of display output are instead directly presented through a command queue.  The frames associated with presented resources must additionally be explicitly scheduled by Game OS developers to minimize latency from input sampling to display."
kindex:
- Frame scheduling and presentation on Xbox One
- Swap chain
- Swap resource
- Frame scheduling
- Frame interval
- Frame event
ms.author: mattbron
ms.topic: article
edited: 10/10/2019
ms.date: '08/01/2022'
permissioned-type: private
---

# Frame scheduling and presentation on Xbox One

   *  [Replacement of swap chains with direct presentation and frame scheduling](#ID4SwapChainsRIP)  
   *  [Migration from Windows and ERA ](#ID4Migration)  
   *  [High-level workflow](#ID4WorkflowPrimer)  
   *  [Example code](#ID4ExampleCode)  


<a id="ID4SwapChainsRIP"></a>



## Replacement of swap chains with direct presentation and frame scheduling  


Game OS has overhauled the process of graphics presentation. The aim is to do the following.
   * Provide more direct control over the creation and management of displayable resources
   * Reduce end-to-end latency from input device sampling to presented frame resource scan-out
   * Expand flexibility in the dynamic configuration of display planes and parameters
   * Increase freedom in command queue selection for present submission
   * Establish an explicit CPU throttling mechanism for fine-grained control over execution of the simulation and rendering pipeline
   * Enhance frame pipeline statistics maintenance and reporting

Some of the more notable features offered by the new approach are as follows.

   * Direct presentation of displayable ID3D12Resource objects allows for versatility in the arrangement and selection of swap resources, as the chain evolves into a user-managed pool.

   * Ability to present on any graphics or compute command queue can eliminate a stall of the graphics queue waiting on a present fence signaled by a compute queue after processing a swap resource (support in the near future).

   * Introduction of a method for formal frame identification in the form of a pipeline token. The frame pipeline token provides a means of correlating frame throttling, input sampling, CPU command list recording events, GPU rendering events, and display pipeline events for frames whose pipeline durations span multiple v-sync intervals. Coherent statistics for individual frames can then be queried by token and surfaced through PIX. System enlightenment regarding the lifetime of a frame, including all notable events to occur within, is further beneficial to Xbox Game Streaming service monitoring and tuning.

   * Event-based, interrupt-driven, scheduling of the production of new frames for display, allowing the specification of origin times in the frame pipeline at the cadence of the present interval, with automatic phase shifting in response to missed frames. Scheduling allows for the optional specification of user-created events for expanded signaling.

   * System for polling or blocking on frame pipeline origin events as a formal throttling mechanism. The system allows for the optional specification of user-created events as additional conditions for a wait.

   * More abstract expression of render and presentation frequency, with the presentation interval specified as a time duration rather than an interval in integer v-blanks. The change allows for the preservation of consistent frame rendering on fixed console hardware in the face of variable display output rates (for example, 60 Hertz render on either 60 Hz or 120 Hz display) and allows for the straightforward future support of native rendering at frequencies higher than 60 Hz (for example, native 120 Hz).

   * Expansion of tracked frame statistics, with a filterable reporting mechanism that is extendible for future additions.

   * Identification of frame origin times, in conjunction with the future addition of synchronized display and input device clocks (to prevent continual drift), allows for the ability of the platform to direct input samples to be collected by the gamepad (or other) device firmware and just-in-time availability to game queries to help minimize overall latency.


<a id="ID4Migration"></a>



## Migration from Windows and ERA   


Swap chain, presentation, and scheduling-related APIs unsupported on Game OS have comparable counterparts. As an orientation aid, a set of commonly used legacy APIs and parameters are provided in the following table, with their corresponding replacements in the column adjacent.


| Legacy| Game OS|
| --- | --- |
| IDXGIFactory::CreateSwapChain, <br />IDXGIFactory2::CreateSwapChainForCoreWindow, and <br />IDXGIFactory2::CreateSwapChainForComposition<br /><br />    - *DXGIX_SWAP_CHAIN_FLAG_QUANTIZATION_RGB_FULL*<br />    - *DXGIX_SWAP_CHAIN_FLAG_COLORIMETRY_<br />RGB_BT2020_ST2084*<br />    - *DXGIX_SWAP_CHAIN_MATCH_XBOX360_AND_PC*<br /><br />     - *DXGIX_SWAP_CHAIN_MATCH_OTHER_CONSOLES*<br />    - *DXGIX_SWAP_CHAIN_FLAG_*<br />*QUANTIZATION_RGB_LIMITED*<br />    - *DXGIX_SWAP_CHAIN_FLAG_*<br />*COLORIMETRY_sRGB_TO_REC709*<br /><br />    - *DXGIX_SWAP_CHAIN_FLAG_*<br />*AUTOMATIC_GAMEDVR_TONEMAP*| [ID3D12Device::CreateCommittedResource](/windows/desktop/api/d3d12/nf-d3d12-id3d12device-createcommittedresource) with <br />*HeapFlags* including [D3D12\_HEAP\_FLAG\_ALLOW\_DISPLAY](/windows/desktop/api/d3d12/ne-d3d12-d3d12_heap_flags)<br /><br /> <br />    - [ColorSpace](/gaming/xbox-nda-docs/_content/gc/reference/graphics/d3d12_x/structs/d3d12xbox_present_plane_parameters) [DXGI\_COLOR\_SPACE\_RGB\_FULL\_G22\_NONE\_P709](/windows/desktop/api/dxgicommon/ne-dxgicommon-dxgi_color_space_type)<br />   - [ColorSpace](/gaming/xbox-nda-docs/_content/gc/reference/graphics/d3d12_x/structs/d3d12xbox_present_plane_parameters) [DXGI\_COLOR\_SPACE\_RGB\_STUDIO\_G22\_NONE\_P2020](/windows/desktop/api/dxgicommon/ne-dxgicommon-dxgi_color_space_type)<br /> <br />    - Unsupported ([DXGI\_COLOR_SPACE\_RGB\_FULL\_G22\_NONE\_P709](/windows/desktop/api/dxgicommon/ne-dxgicommon-dxgi_color_space_type)<br />  without *sRGB_TO_REC709*)<br />    - [ColorSpace](/gaming/xbox-nda-docs/_content/gc/reference/graphics/d3d12_x/structs/d3d12xbox_present_plane_parameters) [DXGI\_COLOR\_SPACE\_RGB\_FULL\_G22\_NONE\_P709](/windows/desktop/api/dxgicommon/ne-dxgicommon-dxgi_color_space_type)<br />    - Unsupported<br /><br />    - Unsupported<br /><br /> <br />   - [D3D12XBOX\_RESOURCE\_FLAG\_ALLOW\_](/gaming/xbox-nda-docs/_content/gc/reference/graphics/d3d12_x/enums/d3d12_resource_flags)<br />[AUTOMATIC\_GAMEDVR\_TONE\_MAP](/gaming/xbox-nda-docs/_content/gc/reference/graphics/d3d12_x/enums/d3d12_resource_flags)|
| IDXGISwapChain1::SetHDRToneMapper| [ID3D12CommandQueue::SetHDRToneMapperX](/gaming/xbox-nda-docs/_content/gc/reference/graphics/d3d12_x/interfaces/id3d12commandqueue/methods/id3d12commandqueue_sethdrtonemapperx)|
| IDXGISwapChain::Present and DXGIXPresentArray<br /><br />   - *SyncInterval* 1 - 4<br />    - *SyncInterval* 0<br />    - *PresentImmediateThreshold*<br /><br />    - *DXGI_PRESENT_DO_NOT_WAIT*<br />    - *DXGIX_PRESENT_DISABLE_VARIABLE_REFRESH_RATE*<br />    - *DXGIX_PRESENT_PRESERVE_FRAMEBUFFER*<br />    - *DXGIX_PRESENT_UPSCALE_FILTER_* *| [ID3D12CommandQueue::PresentX](/gaming/xbox-nda-docs/_content/gc/reference/graphics/d3d12_x/interfaces/id3d12commandqueue/methods/id3d12commandqueue_presentx)<br /><br />   - [ID3D12Device::SetFrameIntervalX](/gaming/xbox-nda-docs/_content/gc/reference/graphics/d3d12_x/interfaces/id3d12device/methods/id3d12device_setframeintervalx)(..., *LengthInMicroseconds*, ...);<br />   - [D3D12XBOX_PRESENT_FLAG_IMMEDIATE](/gaming/xbox-nda-docs/_content/gc/reference/graphics/d3d12_x/enums/d3d12xbox_present_flags) (PresentX override)<br />    - [ImmediateThresholdPercent](/gaming/xbox-nda-docs/_content/gc/reference/graphics/d3d12_x/structs/d3d12xbox_present_parameters)<br /><br />    - [D3D12XBOX_PRESENT_FLAG_DO_NOT_WAIT](/gaming/xbox-nda-docs/_content/gc/reference/graphics/d3d12_x/enums/d3d12xbox_present_flags)<br />    - [D3D12XBOX_PRESENT_FLAG_DISABLE_VARIABLE_REFRESH_RATE](/gaming/xbox-nda-docs/_content/gc/reference/graphics/d3d12_x/enums/d3d12xbox_present_flags)<br />    - [D3D12XBOX_PRESENT_FLAG_PERSIST](/gaming/xbox-nda-docs/_content/gc/reference/graphics/d3d12_x/enums/d3d12xbox_present_flags)<br />    - [D3D12XBOX_PRESENT_PLANE_SCALE_FILTER](/gaming/xbox-nda-docs/_content/gc/reference/graphics/d3d12_x/enums/d3d12xbox_present_plane_scale_filter)|
| IDXGISwapChain::GetFrameStatistics and DXGIXGetFrameStatistics| [ID3D12Device::GetFrameStatisticsX](/gaming/xbox-nda-docs/_content/gc/reference/graphics/d3d12_x/interfaces/id3d12device/methods/id3d12device_getframestatisticsx)|
| DXGIX_FRAME_STATISTICS<br /><br />    - *GPUCountTitleUsed*<br /><br /><br />| [D3D12XBOX_RENDER_STATISTICS](/gaming/xbox-nda-docs/_content/gc/reference/graphics/d3d12_x/structs/d3d12xbox_render_statistics)<br /><br />    - *GPUBusyDuration* x [GetTimeStampFrequency](/windows/desktop/api/d3d12/nf-d3d12-id3d12commandqueue-gettimestampfrequency)() / <br />QueryPerformanceFrequency().QuadPart <br />(covering frame interval)|
| DXGIX_FRAME_STATISTICS<br /><br />    - *CPUTimePresentCalled*<br />    - *CPUTimeAddedToQueue*<br />    - *CPUTimeFrameComplete*<br />    - *QueueLengthAddedToQueue*<br />| [D3D12XBOX_PRESENT_STATISTICS](/gaming/xbox-nda-docs/_content/gc/reference/graphics/d3d12_x/structs/d3d12xbox_present_statistics)<br /><br />    - *PresentCallTime*<br />    - *PresentQueueTime*<br />    - *GPUProcessTime*<br />    - *QueuedFrameCount*|
| DXGIX_FRAME_STATISTICS<br /><br />    - *CPUTimeVSync*<br />    - *CPUTimeFlip*<br />    - *PercentScanned*<br />    - *VSyncCount*| [D3D12XBOX_DISPLAY_STATISTICS](/gaming/xbox-nda-docs/_content/gc/reference/graphics/d3d12_x/structs/d3d12xbox_display_statistics)<br /><br />    - *VSyncTime*<br />    - *FlipTime*<br />    - *PercentScanned*<br />    - Unsupported|
| DXGIX_FRAME_STATISTICS<br /><br />    - *Cookie*<br /><br /><br /><br />    - *VSyncCount*|<br /><br />    - [D3D12XBOX_FRAME_PIPELINE_TOKEN](/gaming/xbox-nda-docs/_content/gc/reference/graphics/d3d12_x/enums/d3d12xbox_frame_pipeline_token) acts as <br />frame identifier (association with custom <br />Cookie must be performed manually)<br /><br />    - Unsupported|
| DXGIXSetVLineNotification<br /><br />   - VLINECOUNTER0<br />   - VLINECOUNTER1| [ID3D12Device::ScheduleFrameEventX](/gaming/xbox-nda-docs/_content/gc/reference/graphics/d3d12_x/interfaces/id3d12device/methods/id3d12device_scheduleframeeventx)<br /><br />   - [D3D12XBOX_FRAME_EVENT_DISPLAY_VBLANK](/gaming/xbox-nda-docs/_content/gc/reference/graphics/d3d12_x/enums/d3d12xbox_frame_event_type)<br />   - [D3D12XBOX_FRAME_EVENT_ORIGIN](/gaming/xbox-nda-docs/_content/gc/reference/graphics/d3d12_x/enums/d3d12xbox_frame_event_type)|
| DXGIXSetFrameNotification<br /><br />   - FRAME_NOTIFICATION_FLIPPED| ID3D12Device::ScheduleFrameEventX<br /><br />   - [D3D12XBOX_FRAME_EVENT_DISPLAY_FLIP](/gaming/xbox-nda-docs/_content/gc/reference/graphics/d3d12_x/enums/d3d12xbox_frame_event_type)|
| DXGIXSetVLineNotification (or Present) as a throttle mechanism| [ID3D12Device::ScheduleFrameEventX](/gaming/xbox-nda-docs/_content/gc/reference/graphics/d3d12_x/interfaces/id3d12device/methods/id3d12device_scheduleframeeventx) and [ID3D12Device::WaitFrameEventX](/gaming/xbox-nda-docs/_content/gc/reference/graphics/d3d12_x/interfaces/id3d12device/methods/id3d12device_waitframeeventx) with [D3D12XBOX_FRAME_EVENT_ORIGIN](/gaming/xbox-nda-docs/_content/gc/reference/graphics/d3d12_x/enums/d3d12xbox_frame_event_type)|



<a id="ID4WorkflowPrimer"></a>



## High-level workflow


The general approach to creating a pool of displayable resources, scheduling frames as an explicit throttling mechanism, and presenting frame resources to the display consists of a few initialization steps, followed by a sequence of operations in the game loop. For more information about each step (detailed descriptions, implications, and suggested usage), see the reference pages.


**Initialization**

   *  Call [ID3D12Device::CreateCommittedResource](/windows/desktop/api/d3d12/nf-d3d12-id3d12device-createcommittedresource) with *HeapFlags* that include [D3D12_HEAP_FLAG_ALLOW_DISPLAY](/windows/desktop/api/d3d12/ne-d3d12-d3d12_heap_flags) to create a collection of [ID3D12Resource](/windows/desktop/api/d3d12/nn-d3d12-id3d12resource) objects to serve as a pool of swappable resources supporting display presentation (that is, "swap chain").

   *  Call [ID3D12Device::SetFrameIntervalX](/gaming/xbox-nda-docs/_content/gc/reference/graphics/d3d12_x/interfaces/id3d12device/methods/id3d12device_setframeintervalx) to establish a frame refresh rate and period. The *LengthInMicroseconds* defines the interval of time between frame presentations to the display (flips). *PeriodInIntervals* defines how far the CPU is permitted to get ahead of the GPU in integer frame intervals. The CPU is allowed to get *PeriodInIntervals* - 1 frames ahead of the GPU before being throttled (for example, a *PeriodInIntervals* of 2 allows the CPU to record and submit rendering commands for frame *n* + 1 while the GPU is processing the commands submitted for frame *n*).

   *  Call [ID3D12Device::ScheduleFrameEventX](/gaming/xbox-nda-docs/_content/gc/reference/graphics/d3d12_x/interfaces/id3d12device/methods/id3d12device_scheduleframeeventx) to establish the time within a frame interval to throttle the CPU. Specify a Type of [D3D12XBOX_FRAME_EVENT_ORIGIN](/gaming/xbox-nda-docs/_content/gc/reference/graphics/d3d12_x/enums/d3d12xbox_frame_event_type) and an *IntervalOffsetInMicroseconds* time offset to schedule the origin event for frames. The CPU is throttled until the specified *IntervalOffsetInMicroseconds* amount of time within the interval has elapsed.

**Game loop**

   *  Call [ID3D12Device::WaitFrameEventX](/gaming/xbox-nda-docs/_content/gc/reference/graphics/d3d12_x/interfaces/id3d12device/methods/id3d12device_waitframeeventx) with a Type of [D3D12XBOX_FRAME_EVENT_ORIGIN](/gaming/xbox-nda-docs/_content/gc/reference/graphics/d3d12_x/enums/d3d12xbox_frame_event_type) to perform the CPU throttle. Specify a *TimeOutInMs* of **D3D12XBOX_WAIT_FRAME_EVENT_INFINITE** to block until the origin has arrived, or a fixed timeout in milliseconds to poll on the origin event (**S_FALSE** is returned if the origin has not yet arrived). Specify a pointer to a [D3D12XBOX_FRAME_PIPELINE_TOKEN](/gaming/xbox-nda-docs/_content/gc/reference/graphics/d3d12_x/enums/d3d12xbox_frame_pipeline_token) for *pToken* that, upon return with origin arrival, is set to a token value that uniquely identifies the frame. This token must be tracked for the frame and provided at the time of its presentation to the display.

   *  Query controller input and render the frame to the [ID3D12Resource](/windows/desktop/api/d3d12/nn-d3d12-id3d12resource) objects that are created with display support.

   *  Call [ID3D12CommandQueue::PresentX](/gaming/xbox-nda-docs/_content/gc/reference/graphics/d3d12_x/interfaces/id3d12commandqueue/methods/id3d12commandqueue_presentx) to queue the rendered frame resources for presentation to the display. The resources and frame tokens are provided in the array of *pPlaneParameters*.

   *  Call [ID3D12Device::GetFrameStatisticsX](/gaming/xbox-nda-docs/_content/gc/reference/graphics/d3d12_x/interfaces/id3d12device/methods/id3d12device_getframestatisticsx) using the token of the last frame expected to have reached the display (or issue multiple calls on different frames of interest). Analyze the returned frame statistics to inform updates to the established frame throttle point, with the objective of minimizing the latency from controller input to display. Call [ID3D12Device::ScheduleFrameEventX](/gaming/xbox-nda-docs/_content/gc/reference/graphics/d3d12_x/interfaces/id3d12device/methods/id3d12device_scheduleframeeventx) with the [D3D12XBOX_FRAME_EVENT_ORIGIN](/gaming/xbox-nda-docs/_content/gc/reference/graphics/d3d12_x/enums/d3d12xbox_frame_event_type) type to perform the updates, which will be applied when the next frame to be presented after the call is flipped to the display.

   *  Perform any input-independent work on the CPU/GPU before proceeding to wait on the next frame origin (or while polling on it).



<a id="ID4ExampleCode"></a>



## Example code


The following code example demonstrates the high-level workflow for a 1080p, single background plane, swap pool of 2 resources rendering at 60 FPS.

```cpp
    // Game initialization.

    HRESULT hr;

    D3D12_HEAP_PROPERTIES heapProperties = {};
    heapProperties.Type = D3D12_HEAP_TYPE_DEFAULT;
    heapProperties.CPUPageProperty = D3D12_CPU_PAGE_PROPERTY_UNKNOWN;
    heapProperties.MemoryPoolPreference = D3D12_MEMORY_POOL_UNKNOWN;
    heapProperties.CreationNodeMask = D3D12XBOX_NODE_MASK;
    heapProperties.VisibleNodeMask = D3D12XBOX_NODE_MASK;

    D3D12_RESOURCE_DESC swapResourceDesc = {};
    swapResourceDesc.Dimension = D3D12_RESOURCE_DIMENSION_TEXTURE2D;
    swapResourceDesc.Alignment = 0;
    swapResourceDesc.Width = 1920;
    swapResourceDesc.Height = 1080;
    swapResourceDesc.DepthOrArraySize = 1;
    swapResourceDesc.Format = DXGI_FORMAT_R10G10B10A2_UNORM;
    swapResourceDesc.MipLevels = 1;
    swapResourceDesc.SampleDesc.Count = 1;
    swapResourceDesc.SampleDesc.Quality = 0;
    swapResourceDesc.Flags = D3D12_RESOURCE_FLAG_ALLOW_RENDER_TARGET | D3D12_RESOURCE_FLAG_ALLOW_UNORDERED_ACCESS;
    swapResourceDesc.Layout = D3D12_TEXTURE_LAYOUT_UNKNOWN;

    // Create a swap pool of two displayable resources.

    ID3D12Resource* pSwapResources[2];

    for (UINT i = 0; i < 2; ++i)
    {
        hr = pd3dDevice->CreateCommittedResource(
            &heapProperties,
            D3D12_HEAP_FLAG_ALLOW_DISPLAY,
            &swapResourceDesc,
            D3D12_RESOURCE_STATE_PRESENT,
            nullptr,
            __uuidof(ID3D12Resource),
            (void**)&pSwapResources[i]);

        if (FAILED(hr))
        {
            return hr;
        }
    }

    // Establish a 60 Hz frame-rate interval and a frame period spanning two intervals, which permits the
    // CPU to begin recording and submitting commands for one frame while the GPU is still processing
    // commands submitted on the previous frame (if the CPU attempts to begin work on frame n + 2 before
    // the GPU has completed frame n and flipped it to the display, it will be throttled until the interval
    // following the flip).

    hr = pd3dDevice->SetFrameIntervalX(
        nullptr,
        D3D12XBOX_FRAME_INTERVAL_60_HZ,         // 16,667 microseconds between flips (60 flips per second).
        2,                                      // Frame period of 2 intervals (frame started during one
                                                // interval and finished on the next).
        D3D12XBOX_FRAME_INTERVAL_FLAG_NONE);

    if (FAILED(hr))
    {
        return hr;
    }

    // Schedule a frame origin event to establish the CPU throttle point for the game. The frame
    // origin is the time that a new frame is generated, and is generally expected to be the
    // moment when input is queried and directly used in the construction of the frame. The
    // origin should be scheduled as near to the time of frame display as possible to minimize latency,
    // based on expected frame duration (and informed by statistics feedback). In this example,
    // the game anticipates an initial end-to-end frame duration (from input query, to CPU rendering,
    // to GPU processing, to presentation for display) of 27,778 microseconds (1.66 frame intervals).
    // This translates into a frame period of 2 intervals and an interval offset of 5,556 microseconds.

    hr = pd3dDevice->ScheduleFrameEventX(
        D3D12XBOX_FRAME_EVENT_ORIGIN,              // Origin event type.
        5556,                                      // Begin the frame after one-third of the interval has passed.
        nullptr,                                   // Don't signal any additional game events at the origin.
        D3D12XBOX_SCHEDULE_FRAME_EVENT_FLAG_NONE);

    if (FAILED(hr))
    {
        return hr;
    }

    {...}

    // Game loop.

    D3D12XBOX_FRAME_PIPELINE_TOKEN frameToken = D3D12XBOX_FRAME_PIPELINE_TOKEN_NULL;

    do
    {
        // Perform a modest, measured amount of CPU/GPU processing not directly dependent on user input
        // (for example, texture streaming).
        {...}

        // Poll on the origin event for the frame, throttling the CPU as necessary.

        hr = pd3dDevice->WaitFrameEventX(
            D3D12XBOX_FRAME_EVENT_ORIGIN,
            0,                                    // Poll with an immediate timeout.
            nullptr,                              // Don't wait on additional game events in
                                                  // conjunction with origin.
            D3D12XBOX_WAIT_FRAME_EVENT_FLAG_NONE,
            &token);                              // Obtain the frame's identifying token.

        if (hr == D3DERR_DEVICEREMOVED)
        {
            // The GPU may have stopped responding, preventing it from reaching the present submitted for
            // a previous frame and flipping it to the display. This would in turn prevent
            // the new frame origin event from being signaled due to the throttle. Alternatively,
            // another thread responsible for processing suspend events may have called
            // SuspendX during the origin wait, causing it to fail. Test and handle these
            // conditions as appropriate.
            {...}
        }

    } while (hr == S_FALSE);

    ++m_FrameIndex;

    // Store the frame token for later statistics retrieval.

    m_FrameToken[m_FrameIndex % 16] = token;

    // Query user input from the gamepad.

    IGameInputReading* pReading;

    pGameInput->GetCurrentReading(
        GameInputKindGamepad,
        pGamepadDevice,
        &pReading);

    // Render the frame based on the input reading to pSwapResources[m_FrameIndex % 2].

    {...}

    pReading->Release();

    // Queue the rendered frame for presentation to the display. Effective frame scheduling
    // will contrive to minimize the amount of time the swap resource remains in the queue
    // before being flipped and scanned out.

    D3D12XBOX_PRESENT_PLANE_PARAMETERS planeParameters = {};

    planeParameters.Token = token;                          // Identify the frame being presented.
    planeParameters.ResourceCount = 1;
    planeParameters.ppResources = &pSwapResources[m_FrameIndex % 2]; // Present the associated swap resource.
    planeParameters.pSrcViewRects = nullptr;                // Display the entire resource (no dynamic scaling
                                                            // or split-screen multiplayer).
    planeParameters.pDestPlacementBase = nullptr;           // Full coverage of the display.
    planeParameters.ColorSpace = DXGI_COLOR_SPACE_RGB_STUDIO_G22_NONE_P2020 // HDR color space.
    planeParameters.ScaleFilter = D3D12XBOX_PRESENT_PLANE_SCALE_FILTER_DEFAULT;
    planeParameters.Flags = D3D12XBOX_PRESENT_PLANE_FLAG_NONE;

    D3D12XBOX_PRESENT_PARAMETERS presentParameters = {};

    presentParameters.ImmediateThresholdPercent = 5.0f;     // Allow tearing in the top 5 percent of the frame.
    presentParameters.ViewCount = 1;                        // No split-screen multiplayer.
    presentParameters.Flags = D3D12XBOX_PRESENT_FLAG_NONE;

    pd3dCommandQueue->PresentX(
        1,
        &planeParameters,

    // Collect statistics for the most recently flipped frame.

    D3D12XBOX_FRAME_STATISTICS statisticsList[4];
    UINT statisticsCount = _countof(statisticsList);

    hr = pd3dDevice->GetFrameStatisticsX(
        m_FrameToken[(m_FrameIndex + 14) % 16],             // Query the frame originating 2 intervals in the past
                                                            // (display flip guaranteed).
        D3D12XBOX_FRAME_STATISTICS_TYPE_FRAME_EVENT |
            D3D12XBOX_FRAME_STATISTICS_TYPE_RENDER |
            D3D12XBOX_FRAME_STATISTICS_TYPE_PRESENT |
            D3D12XBOX_FRAME_STATISTICS_TYPE_DISPLAY,        // Query statistics relevant to latency analysis.
        &statisticsCount,                                   // Four entries is sufficient given no overlay and
        statisticsList);                                    // a single frame event type scheduled.

    if (SUCCEEDED(hr) &&
        (statisticsCount != 0))
    {
        bool originUpdate = false;
        UINT intervalOffsetInUs;

        // Analyze the returned statistics list to determine such things as frame length from origin to GPU
        // completion and display. Use the information to inform updates to frame scheduling with the goals
        // of minimizing latency while avoiding missed vblanks due to processing spikes.

        // Some possible considerations:
        //   Is D3D12XBOX_PRESENT_STATISTICS::GPUProcessTime too far from D3D12XBOX_DISPLAY_STATISTICS::VSyncTime?
        //     (Wasted latency from early frame completion.)
        //   Is D3D12XBOX_PRESENT_STATISTICS::GPUProcessTime too near to D3D12XBOX_DISPLAY_STATISTICS::VSyncTime?
        //     (Risk of frame drop from late frame completion.)
        //   Is D3D12XBOX_PRESENT_STATISTICS::GPUProcessTime not arriving soon after D3D12XBOX_RENDER_STATISTICS::
        //     GPUWriteCompleteTime? (Frame independent work done between swap resource completion and present
        //     instead of after present.)
        //   Is D3D12XBOX_FRAME_EVENT_STATISTICS::WaitCallTime too far from D3D12XBOX_FRAME_EVENT_STATISTICS::
        //     SignalTime? (Wait thread blocked on origin signal.)

        // When frame latency conditions have changed beyond some threshold margin, update the frame origin to
        // move it nearer to the target vblank (reduce latency) or further fom the vblank (avoid vblank miss).  
        // The frame origin update will be applied when the swap resource of the subsequent frame
        // (m_FrameIndex + 1) has been flipped to the display.

        if (originUpdate)
        {
            pd3dDevice->ScheduleFrameEventX(
                D3D12XBOX_FRAME_EVENT_ORIGIN,
                intervalOffsetInUs,
                nullptr,
                D3D12XBOX_SCHEDULE_FRAME_EVENT_FLAG_NONE);
        }
    }
```



<a id="ID4EABAC"></a>
