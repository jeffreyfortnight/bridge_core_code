---
author: KevinAsgari
title: "Release notes for the April 2025 Microsoft Game Development Kit (GDK)"
description: "Describes breaking changes, notifications, bug fixes, and known issues for the April 2025 Microsoft Game Development Kit (GDK)."
kindex:
- Release notes
ms.topic: article
edited: 04/15/2024
ms.date: 04/15/2024
permissioned-type: private
---

# April 2025 Microsoft Game Development Kit (GDK) release notes (NDA)

For new features in this release, see [What's new in the April 2025 Microsoft Game Development Kit](whats-new-2504.md).

> [!NOTE]
> Release notes have a number after their descriptions, such as [12345678]. This number represents an internal ID that Microsoft uses to track the work and history relating to the item. This number can be useful to your developer account manager if you have questions about a particular release note.

---

## April 2025 GDK Update 6

### Notifications

#### Graphics

> The following flags are now available.  
>
> - `D3D12XBOX_CMDLIST_DRIVER_HINT_FORCE_HIGH_PRECISION_GUARDBAND`  
> - `D3D12XBOX_COMMAND_LIST_RESET_FLAGS_FORCE_HIGH_PRECISION_GUARDBAND`  
>
> When enabled, these flags increase the precision of vertex shader (VS) interpolants. This can help resolve precision issues in texture sampling and other interpolated attributes.  
>
> With either of these flags enabled, titles might consider replacing `SV_Position` inputs in pixel shaders with manually interpolated clip-space values from the VS. This can increase wave launch rate, although it might result in an increased hardware clipping overhead.  
>
> [61376884]  

#### Registration of file type associations

> PC games can now register file type associations in MicrosoftGame.Config. When a user opens a file with a registered extension, the game will either be launched or be brought to the foreground. This behavior is enabled through the `XGameActivation*` APIs (for example, `XGameActivationRegisterForEvent()`). [61455382]  

### Issue fixes

#### Networking

> Fixed an issue where, if the library hasn't been cleaned up, then 24 hours after the first lobby or matchmaking attempt, the library can fail to:  
>
> - Create subsequent lobbies.  
> - Join subsequent lobbies.  
> - Subscribe to lobby invitations.  
> - Create subsequent matchmaking tickets.  
>
> [60826194]  

> Fixed an issue where the library might stop responding if its WebSocket connection was lost while a game was paused in a debugger. [60826338]  

#### Audio

> Fixed an issue where a game might stop responding during restore because a required buffer wasn't initialized. [61766089]  

---

## April 2025 GDK Update 5

### Notifications

#### PIX

> When converting programmatic timing captures, the **GPU Only Events** settings in the UI were ignored. These settings are now applied to the converted capture. [60294979]

#### Microsoft Azure PlayFab Party to v1.10.16 updates

> - The `PartyNetwork::CreateEndpoint` `PartyStatusChangeResult` behavior has been changed to return `PartyServiceError` for transient errors that occur before the token expires, and to return `UserNotAuthorized` only when the token has actually expired.
>
> - Audio device selection support has been added for XUser-less or in-proc Gaming Runtime Services (GRTS) environments.
>
> - A potential crash during multinetwork transition scenarios has been fixed.
>
> [60704580]

#### Networking

> `XCurl` has been updated to allow multiple calls to `xcurl_global_init_mem()` or `curl_global_init_mem()` between calls to `curl_global_cleanup()`. This new behavior matches the `LibCurl` behavior for `curl_global_init_mem()`, bringing the `XCurl` API in sync with `LibCurl` expectations. Additionally, `curl_global_init()`, `curl_global_init_mem()`, `xcurl_global_init_mem()`, and `curl_global_cleanup()` have been made thread safe. [60705444]

#### packageutil compare Intelligent Delivery tag simulation fix

> A logic error in `packageutil compare` caused Intelligent Delivery simulations to exclude required non‑OnDemand tags whenever any tag‑based simulation was run. This produced inaccurate size and update predictions for titles using OnDemand or Feature-based packaging.
>
> This fix ensures that:
>
> - **Non‑OnDemand tags are always included** in simulations for non‑Feature packages.
>
> - **Feature-based packages are fully supported**, including segmented tags and both full‑feature and single‑feature simulations.
>
> This fix restores accurate size reporting and enables partners to correctly evaluate ID configurations.
>
> **Affected binary:** `PackageUtil.exe`
>
> [60748580]

### Issue fixes

#### PIX

> Fixed an issue where Mesh Shader Output displayed an error for the case where `ExecuteIndirect` was used with Simple `DispatchMesh` commands. [60288700]

#### GDK tools

> Fixed an issue that caused the `XblTestAccountGui` tool to fail to sign in with the following error message.
>
> "Live auth error: Login Error: The remote server returned an error: (400) Bad Request."
>
> [60429025]

#### Graphics

> Fixed an issue where shaders longer than 256 KB weren't serialized correctly, leading to GPU hangs. [60523239]

---

## April 2025 GDK Update 4

### Notifications

#### Shader compiler

> Mesh shaders that have 16-bit attributes are now working correctly and can be packed by using `__XBOX_ENABLE_SIGNATURE_PACKING`. [58140822]  

#### Graphics

> Derived pipeline state objects (PSOs) now support conservative rasterization. [57384748]  

> A new driver hint, `D3D12XBOX_DRIVER_HINT_NO_TIMING_CAPTURE_STATE_CHANGE_FROM_ECL`, is now available. It doesn't update the Timing Capture state during `ExecuteCommandLists` calls. [59848651]  

#### System

> Reducing the size of the `StagingBuffer` can now be done when initializing `DirectStorage` on Xbox, freeing up title memory.
>  
> Enum values are now available for a buffer savings of up to 16 MB over the default staging size of 32 MB. However, file performance slightly degrades when using a smaller buffer. For more information, see [DSTORAGE_STAGING_BUFFER_SIZE](https://learn.microsoft.com/gaming/gdk/docs/reference/system/dstorage/enums/dstorage_staging_buffer_size).  
>
> [60006836]  

> A new interface, `IDStorageFactoryX2`, is now available. It exposes a new API, `CreateQueue1`, for creating `DirectStorage` queues. This API takes a new queue definition structure, allowing control over whether auto-submits occur within the newly created `DirectStorage` queue. For more information, see [DirectStorage](https://learn.microsoft.com/gaming/gdk/docs/reference/system/dstorage/dstorage_members). [60039147]  

### Issue fixes

#### GDK tools

> Fixed an issue that caused the Visual Studio IDE to stop responding when enumerating the console processes that populated the Attach to Process dialog. This issue occurred only on Visual Studio 2022 version 17.14. [59270571]  

> Fixed an issue that caused the Alternate Binary Subdirectory property to be ignored for a Microsoft Game Development Kit with Xbox Extensions (GDKX) game when using Run from PC (register network share) deployment from Visual Studio. [59344031]  

#### Xbox services

> Fixed an issue where a crash was caused by a rare race condition during Real-Time Activity (RTA) disconnect and/or unsubscribe. [59735404]  

#### Graphics

> Fixed an issue where a race condition and a graphics driver crash might occur when Timing Captures were started. [59805130]  

> Fixed an issue where delta color compression (DCC) metadata wasn't copied by `CopyResource` when it was running on Compute Queue. [59897232]  

#### System

> Fixed an issue where the Break On Suspend Timeout configuration in Visual Studio didn't take effect after a title called `XLaunchNewGame`. [60063694]  

---

## April 2025 GDK Update 3

### Notifications

#### PIX

> A new default option, GPU only events, is now available for PIX Timing Captures. When this default option is selected, GPU events are linked with CPU markers. When the option is cleared, PIX adds matching CPU events for GPU events. This behavior is similar to how timing captures worked in GDKs before the April 2025 GDK. [58337131]  

#### Graphics

> A new device creation flag, `D3D12XBOX_CREATE_DEVICE_FLAG_NO_RUNTIME_COMPILATION`, is now available for titles that don't perform runtime shader recompilation. This flag allows the graphics driver to avoid deep copying of root signatures. This can lead to significant memory savings if such signatures contain large numbers of descriptor ranges. [58482077]  

#### Networking

> The `XCurl` default receive buffer size has been increased from 8 KB to 16 KB and improves the download speed of large requests. This new buffer size now matches that of `LibCurl`. [58613849]  

#### Audio

> The `XDSP` API might cause games to crash if it's used to activate and deactivate streams for convolution. [58649774]  

#### System

> `XMemSetOption` `eXMEMOPT_XMEM_WARN_WHEN_TAG_TREE_FULL` (`Bool`) was added to raise errors when the storage space for `XMem` tags has been exhausted. (The default is False.)  
>  
> `XMemSetOption` `eXMEMOPT_SET_XMEM_TAG_TREE_SIZE` (`Int`) was added to set the `XMem` tag storage size in megabytes for storing additional tags. (The default is 2.) [58788669]  

#### GDK tools

> The build ID and content ID are both now available in the output data when running `wdapp.exe /list /d` and `wdapp.exe /listdlc /d` on a PC. [59003908]  

### Issue fixes

#### PIX

> Fixed an issue where directly querying the Timing Capture Sqlite file format gave incorrect execution and stall times for a PIX event. [58134098]  

> Fixed an issue where viewing several empty Mesh Shader Outputs caused PIX to return an out-of-memory error, requiring a restart of the analysis. [58570679]  

---

## April 2025 GDK Update 2

### Notifications

#### GDK tools

> The `/updatesubval` flag has been added to MakePkg for checking for a newer version of SubmissionValidator.dll. If this flag is used and a newer version of SubmissionValidator.dll is available, MakePkg downloads and places the .dll file in the path for MakePkg. [58051068]

### Issue fixes

#### System

> Fixed an issue that affected Unity where `XStoreQueryGameLicenseAsync` failed and returned the `E_INVALIDARG` error when the Xbox console language was set to one that used a comma (,) for decimals. [58145548]

#### Graphics

> Fixed an issue where the driver ignored the `D3D12XBOX_RESOURCE_VALIDATION_FLAG_DISABLE_BARRIER_VALIDATION` flag when used with enhanced barriers. The driver now properly disables barrier validation when this flag is used. [58053014]

#### PIX

> Fixed an issue where the playback of a PIX capture that contained only simple `ExecuteIndirect` calls might have caused the GPU to stop responding. [57939530]

> Fixed an issue in the PIX text editor where tooltips for links blocked the original link. [58232604]

---

## April 2025 GDK Update 1

### Notifications

#### GDK tools

> The console-side Visual Studio debugging components now support the C++ Dynamic Debugging feature. For more information, see [C++ Dynamic Debugging: Full Debuggability for Optimized Builds - C++ Team Blog](https://devblogs.microsoft.com/cppblog/cpp-dynamic-debugging-full-debuggability-for-optimized-builds/). [57449509]

> Display IDs are now available by running the `list-displays` command in `wdCapture` to specify which display to capture. [57583188]

#### Media

> The `XAppCaptureCancelUserRecord` API has been added. It allows recordings that were started by `XAppCaptureStartUserRecord` to be stopped without the recording being saved. [57736384]

#### Graphics

> A new enhanced barrier layout is now available for read-only resources on the graphics queue while also being accessible from the `Compute` queue. To enable this functionality, use the `D3D12_BARRIER_LAYOUT_DIRECT_QUEUE_GENERIC_READ_COMPUTE_QUEUE_ACCESSIBLE` enum value. [57640135]

### Issue fixes

#### PIX

> Fixed an issue where markers were dropped that denoted the beginning and end of the CPU work for a PIX event with a Direct3D context. These markers didn't appear in the timeline and are now visible. [57338805]

> Fixed an issue that occasionally caused PIX to crash when migrating a Timing Capture forward from a previous GDK release. This issue would only occur if GPU timings were captured. [57509247]

> Fixed an issue that occasionally caused PIX to crash when processing the title's symbols while a Timing Capture was being opened. [57512581]

> Fixed an issue in PIX that caused a title's source code to not appear in the Element Details view in Timing Captures. [57576968]

> Fixed an issue in PIX that could have caused the following error message to appear when opening a Timing Capture after capturing memory events.  
>
> "Input data cannot be processed in non-chronological order."  
>
> [57610216]

> Fixed an issue that caused a crash in PIX Timing Captures that occurred when navigating to the Timeline from the Metrics view for a point in the graph that represented a consolidated PIX GPU event. [57822571]

#### Graphics

> Fixed an issue where a race condition occurred in the `BuildRaytracingAccelerationStructure` family of APIs. [57722858]

> Fixed an issue where Pixel Cost visualization might have caused PIX to crash if the capture contained direct memory access (DMA) operations. [57804047]

#### GDK tools

> Fixed an issue that caused heap dumps to be only partially written when using Visual Studio or when calling `MiniDumpWriteDump` from within the title. The following error was previously displayed.
>
> "Failed with error (0x8007012B): Only part of a `ReadProcessMemory` or `WriteProcessMemory` request was completed."
>
> [56970481]

> Fixed an issue in makepkg.exe that will, in the future, allow developers to upload packages with localized display names. [57838558]

#### Xbox services

> Fixed an issue that could cause high service loads because of Real-Time Activity resyncs. [57450173]

---

## April 2025 GDK  

### Breaking changes

#### System

> Xbox Series X|S console games that are built by using the April 2025 GDK or later now have access to only about 45% of the GPU when they're in the constrained process lifetime management (PLM) state. The GDK GPU documentation stated that games would get this amount of the GPU when they were in the constrained state. However, this was never fully implemented. In this state, games had access to most of the GPU. We've corrected this behavior, and it now matches the GDK GPU documentation. CPU and memory behavior remain the same in the constrained state. Xbox One consoles aren't affected by this change.
>
> We've made this change per our Xbox Series X|S console Sustainability goals. Our telemetry has detected that a significant proportion of gameplay can be spent in the constrained state. When games are in this state, using more than 45% of the GPU wastes power without enhancing the player experience.
>
> Game developers are responsible for handling the reduced resources and need to make GPU usage adjustments to maintain the gaming experience while in the constrained state. For more information, see [Xbox Game Life Cycle](../gdk-dev\console-dev\overviews/xbox-game-life-cycle.md).
>
> [56343884]

### Notifications

#### Networking

> The version of Microsoft PlayFab Party that's included in the GDK has been updated to v1.10.5. You can view the release notes at [PlayFab Party Release Notes - PlayFab | Microsoft Learn](/gaming/playfab/features/multiplayer/networking/release-notes). [55119210]  

### Issue fixes

#### Shader compiler
  
> Fixed an issue that caused incorrect code generation related to packed 16-bit math. [55462744]  

#### Graphics

> Fixed an issue that caused GPUs to stop responding when conservative rasterization with a custom sample mask was used with pixel shader discard. [56840405]

#### Performance Investigator for Xbox (PIX)

> Fixed an issue that caused a crash in PIX Timing Captures that happened immediately after adding a new budget when an attempt was made to compare points above and below a budget line. [56971008]

## Known issues

### Heap dumps aren't written completely

> **Resolved:** This issue is resolved in the April 2025 GDK Update 1.
>
> Heap dumps are only partially written when using Visual Studio or when calling `MiniDumpWriteDump` from within the title. The following error is displayed.
>
> Failed with error (0x8007012B): Only part of a `ReadProcessMemory` or `WriteProcessMemory` request was completed.
>
> **Applies to the following:**
>
> - April 2025 GDK
> - October 2024 GDK Update 1 and October 2024 GDK Update 2
>
> **Workaround**
>
> You can use one of the following workarounds:
>
> - When calling `MiniDumpWriteDump` directly, add the `MiniDumpIgnoreInaccessibleMemory` flag to the `DumpType` parameter.
> - Heap dumps can also be successfully taken by using the version of xbWatson in either Update 1 of the October 2024 GDK or the April 2025 GDK.
> 
> [56970481]

---


