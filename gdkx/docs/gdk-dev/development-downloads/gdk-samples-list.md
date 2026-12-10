---
author: M-Stahl
title: "GDK samples list"
description: "Describes the Microsoft Game Development Kit (GDK) samples."
kindex:
- Console samples
- Samples, Console
- Desktop samples
- Samples, Desktop
- Combo samples
- Samples, Combo
- Samples list
- HDR (High Dynamic Range)
- VRS, Samples
- SFS, Samples
- Sampler Feedback, Samples
- DXR, Samples
- Raytracing, Samples
- Mesh Shaders, Samples
- DRS
- Dynamic Resolution Scaling
- Bank Rotation
- Serialized Pipeline State Object
- Serialized PSO
- Offline PSO
- RTPSO
- CMask, Samples
- BVH, Samples
- Latency
- 120Hz
- ESRAM, Samples
- AMD FidelityFX
- FidelityFX, Samples
- CAS, Samples
- FSR, Samples
- Placeholders
ms.topic: article
edited: 05/08/2025
ms.date: 05/08/2025
permissioned-type: private
---

# Microsoft Game Development Kit samples list

This topic describes all the samples that you'd need when developing Xbox titles. They're available in the latest .zip file that's uploaded on the [Microsoft Game Development Kit (GDK) Developer Download site](https://aka.ms/gdkdl).

Alternatively, all public samples are also available on the [GDK Samples GitHub page](https://github.com/microsoft/Xbox-GDK-Samples).

For detailed download information, see [Download instructions](gdk-samples-home.md#download-instructions).

## Categories

Following is a list of categories for the samples.

- [Microsoft Game Development Kit samples](#microsoft-game-development-kit-samples-list) 
  - [Categories](#categories)
    - [Audio](#audio)
    - [Graphics](#graphics)
    - [IntroGraphics](#intrographics)
    - [Live](#live)
    - [System](#system)
    - [Tools](#tools)
    - [Unity](#unity)
    - [xCloud](#xcloud)

<a id="audio"></a> 
 
### Audio 
 
| Sample | Description | Console | PC | 
| ------ | ----------- | ------- | -- | 
| __AdvancedSpatialSounds__ | This sample demonstrates how use ISpatialAudioClient to playback both static and dynamic positional audio using Windows Sonic technologies in an Xbox title. | ✓ |  | 
| __InGameChat__ | The InGameChat sample provides a working example of integrating the GameChat2 library into an Xbox title. It brings together the pieces needed to demonstrate in-title VOIP communications: GameChat, Multiplayer Sessions, and Peer Networking. | ✓ | ✓ | 
| __SimpleCustomAPO__ | This sample demonstrates how to play a wav file using XAudio2 on the Xbox using a custom xAPO effect. | ✓ |  | 
| __SimplePlay3DSound__ | This sample demonstrates how use XAudio2 and X3DAudio to playback positional audio on Xbox. | ✓ |  | 
| __SimplePlaySound__ | This sample demonstrates how to play a wav file using XAudio2 on the Xbox. | ✓ |  | 
| __SimplePlaySoundStream__ | This sample demonstrates how to stream a wav file using XAudio2 on the Xbox. | ✓ |  | 
| __SimpleSpatialPlaySound__ | This sample demonstrates how use ISpatialAudioClient to playback static audio with height channels using Windows Sonic technologies in an Xbox title. | ✓ |  | 
| __SimpleWASAPICapture__ | This sample demonstrates how to capture audio using WASAPI on Xbox. | ✓ |  | 
| __SimpleWASAPIPlaySound__ | This sample demonstrates how to play setup and play a simple sound (sine tone) to a WASAPI render endpoint on Xbox. | ✓ |  | 
| __SimpleXDSPConv__ | This sample demonstrates how to perform hardware offloaded convolution reverb using the XDsp API on the Xbox Series X\|S. | ✓ |  | 
| __SimpleXDSPFFT__ | This sample demonstrates how to perform hardware offloaded fast Fourier transforms (FFTs) using the XDsp API on the Xbox Series X\|S. | ✓ |  | 
 
<a id="graphics"></a> 
 
### Graphics 
 
| Sample | Description | Console | PC | 
| ------ | ----------- | ------- | -- | 
| __AdvancedESRAM__ | This sample demonstrates the use of advanced DirectX 12.x memory features on Xbox One to effectively alias memory for Direct3D resources. | ✓ |  | 
| __AdvancedLighting__ | This sample demonstrates different techniques to improve performance of deferred rendering with many lights. | ✓ | ✓ | 
| __AdvancedPSO__ | This sample demonstrates Xbox specific Pipeline State Object (PSO) generation methods which improve the memory usage and runtime performance relative to the stock DirectX 12 method (CreateGraphicsPipelineState). | ✓ | ✓ | 
| __AmbientOcclusion__ | This sample demonstrates two ambient occlusion techniques: MiniEngine's SSAO and Intel's GTAO. | ✓ |  | 
| __AMDFidelityFX_CACAO__ | This sample demonstrates AMD's FidelityFX Combined Adaptive Compute Ambient Occlusion (CACAO) algorithm. | ✓ | ✓ | 
| __AMDFidelityFX_CAS__ | This sample demonstrates AMD's FidelityFX Contrast Adaptive Sharpening (CAS) algorithm. | ✓ | ✓ | 
| __AMDFidelityFX_FSR3FrameInterpolation__ | This sample demonstrates AMD's FidelityFX FSR3 algorithm. | ✓ | ✓ | 
| __AMDFidelityFX_RTShadowDenoiser__ | This sample shows an implementation of the AMD's FidelityFX RT Shadow Denoiser applied against a basic implementation of DXR 1.0 Raytraced Shadows. | ✓ | ✓ | 
| __AMDFidelityFX_SuperResolution__ | This sample demonstrates AMD's FidelityFX Super Resolution (FSR) algorithm. | ✓ | ✓ | 
| __AMDFidelityFX_VariableShading__ | This sample demonstrates AMD's FidelityFX Variable Shading algorithm. | ✓ | ✓ | 
| __Antialiasing__ | This sample shows different antialiasing methods (SMAA, SMAA2x, and FXAA) on Xbox. | ✓ |  | 
| __AutoHDR__ | This sample demonstrates the Auto HDR feature of the Xbox Series X\|S console. | ✓ |  | 
| __AutoRGB__ | This sample demonstrates how to extract a single, representative ambient color from a given scene and use it to light up lamps from connected devices (HID). Uses the LampArray api. | ✓ |  | 
| __BankRotation__ | This sample demonstrates a technique which helps in speeding up writes to multiple DRAM render targets in the same draw call. | ✓ |  | 
| __BuildYourOwnBundles__ | This sample demonstrates building draw bundles using the ExecuteIndirectBundleX API on Xbox. | ✓ |  | 
| __BVHIntrinsic__ | This sample demonstrates how to access and use the Xbox Series X\|S 'image_bvh_intersect_ray' instruction in order to accelerate DirectX Raytracing. | ✓ |  | 
| __CMaskDecode__ | This sample demonstrates how to extract fast clear values from the cmask surface on the Xbox. | ✓ |  | 
| __ComputeParticles__ | This sample demonstrates how to use compute shaders and append buffers to perform a basic particle simulation and performantly render a silly number of particles. | ✓ |  | 
| __DeferredParticles__ | This DirectX 12 sample demonstrates a method for rendering lit smoke particles in either a forward or deferred fashion. | ✓ |  | 
| __DirectStorageTextureShuffling__ | This sample demonstrates how to use DirectStorage swizzle modes together with shuffling (deinterleaving) the data of BC1, BC3, BC4 and BC5 textures in specific ways to improve ZLib compression.The sample consists of an offline tool to prepare the texture data, and runtime code with compute shaders to unshuffle the texture data. | ✓ | ✓ | 
| __DrawIndexedX__ | This sample demonstrates using the DrawIndexedX API on Xbox. | ✓ |  | 
| __DXRContent__ | This sample demonstrates the various XDXR flags for BLAS and TLAS building and compares different methods of setting up content for raytracing performance. | ✓ |  | 
| __DXRProceduralGeo__ | This sample demonstrates how to render different types of geometry using DirectX Raytracing API on Xbox Series X\|S and PC. | ✓ | ✓ | 
| __DXRSimpleLighting__ | This sample demonstrates how diffuse lighting and animated cubes can be rendered with the DirectX Raytracing API on a Xbox Series X\|S device. | ✓ |  | 
| __DXRTriangle__ | This sample demonstrates the basic use of the DirectX Raytracing API on Xbox Series X\|S and PC. | ✓ | ✓ | 
| __DynamicCubeMap__ | This sample demonstrates how to render the scene to a cubemap at runtime and then sample from the cubemap. | ✓ |  | 
| __DynamicLOD__ | This sample demonstrates how to leverage amplification shaders to do per-instance frustum culling and mesh level-of-detail (LOD) selection entirely on the GPU for an arbitrary number of instances on Xbox Series X\|S and PC. | ✓ | ✓ | 
| __DynamicResolution__ | This sample demonstrates how to maintain frame rate by modulating resolution in response to changing performance conditions. | ✓ |  | 
| __ExecuteIndirect__ | This sample demonstrates usage of DirectX 12's ExecuteIndirect API for asynchronously building rendering commands. | ✓ |  | 
| __FastBlockCompress__ | This sample demonstrates how you can use DirectCompute to perform fast texture compression at run time to the BC1, BC3, and BC5 formats based on the classic Fast Block Compression algorithm on Xbox. | ✓ |  | 
| __GeometricExpansion__ | This sample demonstrates the geometric expansion capabilities of mesh shaders for Xbox Series X\|S and PC. | ✓ | ✓ | 
| __GpuBench__ | This sample is ATG's internally developed GPU benchmarking tool. | ✓ |  | 
| __GpuHang__ | This sample is a testbed which reproduces a variety of commonly encountered GpuHangs, producing Hix file dumps for postmortem investigation. | ✓ |  | 
| __HDR10__ | Switch a UHD TV into HDR mode and render a HDR10 scene with values higher than 1.0f, which will be displayed as brighter than white on a UHD TV using DirectX 12 on Xbox. | ✓ |  | 
| __HDRAutoToneMapping__ | This sample shows how an HDR game can use auto tone mapping by the D3D driver to produce an SDR image for GameDVR, as opposed to the title rendering the SDR image itself. | ✓ |  | 
| __HDRCalibration__ | This sample switches an HDR TV to HDR mode and then presents the user with several calibration options to adjust the visible detail in brights and darks, the overall brightness and color saturation of the image. | ✓ |  | 
| __HDRDisplayMapping__ | This sample shows that even when rendering a HDR scene on a HDR capable TV, some tone mapping is still needed, referred to as 'HDR display mapping'. | ✓ |  | 
| __HDRPrecision__ | This sample demonstrates how precision and GPU performance are affected when using different formats and color spaces while rendering HDR on Xbox Series X\|S. | ✓ |  | 
| __HDRReconstruction__ | This sample shows how HDR can be reconstructed from an already tonemapped SDR image as a simple postprocessing technique. | ✓ |  | 
| __HiStencil__ | The sample also shows how to use a compute shader to read hi-stencil results from the HTile buffer. | ✓ |  | 
| __HistogramCS__ | This sample demonstrates some performance considerations for Compute Shaders on Xbox. | ✓ |  | 
| __HiZDecode__ | This sample demonstrates how to extract hi z values from the htile surface. | ✓ |  | 
| __HlslCompile__ | The sample compiles the same pixel shader in a number of different ways, to illustrate different options for PC-side asset build. | ✓ |  | 
| __HWDisplayPlaneCompositing__ | This sample demonstrates how to setup hardware display planes to composite UI onto a scene at no performance or latency costs. | ✓ |  | 
| __MeshletCull__ | This sample demonstrates how to leverage amplification shaders to cull meshlets against the camera using per-meshlet culling metadata on Xbox Series X\|S and PC. | ✓ | ✓ | 
| __MeshletInstancing__ | Demonstrates GPU instancing for DirectX 12 Mesh Shaders. | ✓ | ✓ | 
| __MipMapCS__ | This sample demonstrates how to create mips for a texture using a compute shader avoiding thread local storage on Xbox. | ✓ |  | 
| __MP4Encoder__ | This sample shows how the Media Foundation APIs can be used to encode the back buffer of a game into a MP4 video file using the H264 codec on Xbox. | ✓ |  | 
| __MP4Reader__ | This sample shows how the Media Foundation Source Reader can be used to read a MP4 file which contains an H264 or HEVC video stream, and decode it using hardware acceleration on Xbox. | ✓ |  | 
| __Multisampling__ | The sample renders geometry which is subject to aliasing, and it allows the user to observe the effect of all supported MSAA modes on that geometry on Xbox. | ✓ |  | 
| __OfflineRT__ | This sample demonstrates how to use the offline acceleration-structure (BVH) builder and raytracing pipeline state object (RTPSO) serialization features available for the Xbox Series X\|S. | ✓ | ✓ | 
| __PipelinedPostprocess__ | This sample demonstrates how to overlap the postprocess phase of one frame with the beginning of the next frame, potentially achieving some performance benefit from parallelization. | ✓ |  | 
| __PixelBinning__ | This sample demonstrates how to sort pixels by an id associated with each pixel to later dispatch compute workloads with waves processing pixels either with the same id or with a minimal set of non-identical ids on Xbox. | ✓ |  | 
| __PointSprites__ | Demonstrates ten methods of rendering point sprites in DirectX 12. | ✓ |  | 
| __PrimeHTile__ | This sample demonstrates priming the HiZ part of the HTile with depth values, enabling subsequent rendering to fail the depth test pre-pixel shading on Xbox One. | ✓ |  | 
| __ResponsivenessSample__ | The sample provides a variety of examples to show how Dyanmic Latency Input (DLI) and display technologies can improve responsiveness on Xbox. | ✓ |  | 
| __ShaderReflect__ | This sample demonstrates how you can access shader reflection information and how it relates to the root signature. | ✓ |  | 
| __ShadowMapSample__ | This sample demonstrates different techniques to achieve soft shadows, both with PCF and filtering techniques. | ✓ | ✓ | 
| __Simple120Hz__ | This sample demonstrates the basics of rendering at several refresh rates on Xbox: 30Hz, 40Hz, 60Hz, and 120Hz. | ✓ |  | 
| __SimpleESRAM__ | This sample demonstrates the basics of utilizing ESRAM with DirectX 12 on Xbox One. | ✓ |  | 
| __SimpleHDR__ | This is a simple sample showing how to implement HDR on Xbox. | ✓ |  | 
| __SimpleMeshlet__ | This sample introduces the meshlet data structure and provides an example of rendering using meshlets on Xbox Series X\|S and PC. | ✓ | ✓ | 
| __SimplePBR__ | This sample demonstrates physically based rendering (PBR) on Xbox using DirectX 12. | ✓ | ✓ | 
| __SimpleROV__ | This sample shows usage of Raster Order Views on Scarlett, specifically showing how to use them to implement order independent transparency. | ✓ | ✓ | 
| __SimpleSFS__ | This sample shows a simple implementation of Sampler Feedback for Streaming (SFS), showing how to use a SamplerFeedback map with a MinMip map on Xbox Series X\|S. | ✓ |  | 
| __SimpleVRS__ | This sample demonstrates Tier 2 screen-space Variable Rate Shading (VRS) on Xbox Series X\|S. | ✓ |  | 
| __SmokeSimulation__ | This sample demonstrates how to use Compute Shader 6.0 and 3D textures to implement basic 3D Navier-Stokes flow simulation. | ✓ |  | 
| __TemporalAntialiasing__ | This sample demonstrates how to implement Temporal Antialiasing (TAA), plus a series of other techniques which help improve the algoritm stability and fix some of its inherent issues. | ✓ | ✓ | 
| __TextureCompression__ | This sample demonstrates how to use the new hardware decompression unit available on Xbox Series X\|S for texture data. | ✓ |  | 
| __VisibilityBuffer__ | Demonstrates a visibility buffer (deferred) rendering technique, making use of Mesh Shaders and HLSL 6.6 Dynamic Resources. | ✓ | ✓ | 
| __VisibilityBufferIndexReorder__ | This sample augments the VisibilityBuffer sample with a simple index buffer reordering to improve vertex shader performance on Xbox. | ✓ | ✓ | 
| __VRSandSparseLighting__ | This sample implements sparse deferred lighting on Xbox Series X\|S. | ✓ |  | 
 
<a id="intrographics"></a> 
 
### IntroGraphics 
 
| Sample | Description | Console | PC | 
| ------ | ----------- | ------- | -- | 
| __SimpleBezier__ | This sample demonstrates how to create hull and domain shaders to draw a tessellated Bezier surface representing a Mobius strip for DirectX 12 on Xbox. | ✓ |  | 
| __SimpleCompute__ | SimpleCompute shows how to use DirectCompute (i.e. Direct3D Compute Shader) for DirectX 12 on Xbox. | ✓ |  | 
| __SimpleDeviceAndSwapChain__ | This sample demonstrates how to create a Direct3D 12 device and swap chain for an GameCore on Xbox title. | ✓ |  | 
| __SimpleDynamicResources__ | Demonstrates how to use HLSL Dynamic Resources in HLSL Shader Model 6.6. This sample is functionally identical to SimpleTexture, except resources are accessed directly through the heap using ResourceDescriptorHeap[] and SamplerDescriptorHeap[] in HLSL. | ✓ | ✓ | 
| __SimpleInstancing__ | This sample demonstrates how to use instancing with the Direct3D 12 API on Xbox. | ✓ |  | 
| __SimpleLighting__ | This sample demonstrates how to create a static Direct3D 12 vertex, index, and constant buffer to draw indexed geometry lit by using static and dynamic Lambertian lighting on Xbox. | ✓ |  | 
| __SimpleMeshShader__ | This sample is a companion to the SimpleTriangle sample with the exception being that it uses Directx 12 Mesh Shaders. | ✓ | ✓ | 
| __SimpleMSAA__ | This sample implements an MSAA render target and depth/stencil buffer for a 3D scene using DirectX 12 on Xbox. | ✓ |  | 
| __SimpleSamplerFeedback__ | Simple example of using DirectX 12 Sampler Feedback. | ✓ |  | 
| __SimpleTexture__ | This sample implements an MSAA render target and depth/stencil buffer for a 3D scene using DirectX 12 on Xbox. | ✓ |  | 
| __SimpleTriangle__ | This sample demonstrates how to create a static Direct3D 12 vertex buffer to render a triangle on screen on Xbox. | ✓ |  | 
| __SimpleTriangleDesktop__ | This sample demonstrates how to create a static Direct3D 12 vertex buffer to render a triangle on screen. |  | ✓ | 
 
<a id="live"></a> 
 
### Live 
 
| Sample | Description | Console | PC | 
| ------ | ----------- | ------- | -- | 
| __Achievements__ | This sample demonstrates using the Title-Managed Achievements C-API provided by the Microsoft Game Development Kit. | ✓ | ✓ | 
| __DownloadableContent__ | This sample demonstrates how to implement enumeration and loading of downloadable content for Xbox LIVE services. | ✓ | ✓ | 
| __Fundamentals_Desktop__ | This sample demonstrates signing into Xbox Live and making a license check to ensure that the game is owned by the currently signed in user on PC. |  | ✓ | 
| __GameHub__ | This sample demonstrates how to implement Franchise Game Hub. | ✓ | ✓ | 
| __GameService__ | This sample is a functioning web service for an Xbox Live title that has example source code for decrypting and verifying X-tokens as well as communication with the required services to make authenticated calls on-behalf-of a user (backend to backend or b2b) to other Xbox Live services. | ✓ | ✓ | 
| __InGameStore__ | This sample demonstrates the client-based operations used in presenting and operating an in-game storefront. | ✓ | ✓ | 
| __LeaderboardsEventBased__ | This sample demonstrates the usage of Xbox Live Leaderboards with Events-Based stats. | ✓ | ✓ | 
| __LeaderboardsTitleManaged__ | The leaderboards sample demonstrates the usage of Xbox Live Leaderboards with Title-Managed stats. | ✓ | ✓ | 
| __mDNS__ | This sample demonstrates using mDNS to register a game service and broadcasting it across your local network, as well as demonstrating network discovery and resolving on Xbox. | ✓ | ✓ | 
| __MicrosoftStoreServicesClient__ | This sample works with the Microsoft.StoreServices Sample and demonstrates the client side call pattern to do service-to-service auth with the Store Services | ✓ | ✓ | 
| __NetRumble__ | This sample demonstrates multiplayer functionality using the 2015 Multiplayer APIs to build a complete end-to-end game experience. | ✓ | ✓ | 
| __NetworkSecurityBCrypt__ | This sample demonstrates the best practices for helping secure UDP traffic using a DTLS implementation using the CNG (Crypto: Next Generation) API. | ✓ | ✓ | 
| __NetworkSecurityOpenSSL__ | This sample demonstrates the best practices for helping secure UDP traffic using OpenSSL's DTLS implementation. | ✓ | ✓ | 
| __NetworkSecurityOpenSSL_Linux__ | This sample demonstrates best practices for helping secure UDP traffic using OpenSSL's DTLS implementation and is designed to work in conjunction with the Networking Security OpenSSL sample. | ✓ | ✓ | 
| __PlayFabLeaderboards__ | This sample displays the data of the leaderboard registered in PlayFab Leaderboards (v2). As an option, a tool is provided to create PlayFab Leaderboards and write any number of player entities and scores to them. | ✓ | ✓ | 
| __PlayFabMultiplayerRumble__ |  | ✓ | ✓ | 
| __PlayFabStore__ | This sample demonstrates the client-based operations used in presenting and operating an in-game economy with PlayFab Economy v2. | ✓ | ✓ | 
| __SimpleCrossGenMPSD__ | This sample demonstrates how to use MPSD to implement sessions and matchmaking for both cross generation and single generation games. | ✓ | ✓ | 
| __SimpleHttp__ | This sample demonstrates using XCurl to make HTTP requests including adding the user token and signature to the headers for authenticated Xbox LIVE calls. | ✓ | ✓ | 
| __SimpleMPA__ | This sample demonstrates how to use the Multiplayer Activity Service for activities and invites. | ✓ | ✓ | 
| __SimpleWebSockets__ | This sample demonstrates using LibHttpClient to connect, send, and receive messages to/from a host via Web Sockets. | ✓ | ✓ | 
| __SimpleWinHttp__ | This sample demonstrates using WinHTTP to make HTTP requests including adding the user token and signature to the headers for authenticated Xbox Live calls, and connecting, sending and receiving messages to/from a host via Web Sockets. | ✓ | ✓ | 
| __SocialManager__ | This sample demonstrates the Social Manager C-API provided by the Microsoft Gaming SDK (GDK). | ✓ | ✓ | 
| __TitleStorage__ | This sample demonstrates Title Storage API provided by the Microsoft Game Development Kit (GDK). | ✓ | ✓ | 
 
<a id="system"></a> 
 
### System 
 
| Sample | Description | Console | PC | 
| ------ | ----------- | ------- | -- | 
| __AccessibilitySample__ | This sample demonstrates how to implement cross-platform accessibility features for a title. | ✓ | ✓ | 
| __AdvancedExceptionHandling__ | Demonstrates various ways that C++ and SEH exceptions can occur in Microsoft GDK titles including advanced scenarios. | ✓ | ✓ | 
| __AsynchronousProgramming__ | This sample shows how to use XAsync, XTaskQueue, and XAsyncProvider to implement asynchronous programming and task handling in various ways. | ✓ | ✓ | 
| __Collision__ | This sample demonstrates DirectXMath's collision types for simple bounding volume tests. | ✓ | ✓ | 
| __CustomEventProvider__ | This sample demonstrates how to use custom ETW event providers on Xbox. | ✓ |  | 
| __DataBreakPoints__ | This sample shows how to create hardware data breakpoints that are useful for detecting different types of memory access on Xbox. | ✓ | ✓ | 
| __FrontPanelDemo__ | FrontPanelDemo combines several samples into one executable and then ties together the functionality with a menu system all hosted entirely on the Xbox DevKit front panel. | ✓ |  | 
| __FrontPanelDolphin__ | FrontPanelDolphin demonstrates how to use the GPU to render to the Xbox DevKit FrontPanel. | ✓ |  | 
| __FrontPanelGame__ | FrontPanelGame is the classic 'snake game' implemented completely on the Xbox DevKit Front Panel. | ✓ |  | 
| __FrontPanelLogo__ | This sample provides some starting code to help you render an image the Xbox Devkit front panel display using a standard image format. | ✓ |  | 
| __FrontPanelText__ | The FrontPanelText sample demonstrates how to use the CPU to draw text on the Xbox Devkit Front Panel Display. | ✓ |  | 
| __GameInputInterfacing__ | This sample demonstrates how to effectively interface and read inputs from a gamepad, arcade sticks, racing wheels, and more in the Microsoft GDK. | ✓ | ✓ | 
| __GameInputSequential__ | This sample demonstrates how to read inputs sequentially from a gamepad using GameInput. | ✓ | ✓ | 
| __Gamepad__ | This sample demonstrates how to read inputs from a gamepad on Xbox. | ✓ | ✓ | 
| __GamepadKeyboardMouse__ | This sample demonstrates how to read and process inputs from gamepad, mouse, and keyboard using GameInput. | ✓ | ✓ | 
| __GamepadVibration__ | This sample demonstrates how to use vibration with a gamepad on an Xbox. | ✓ | ✓ | 
| __GameSaveCombo__ | This sample demonstrates the use of the XGameSave APIs to save and load game save data on Xbox. | ✓ | ✓ | 
| __GameSaveFilesCombo__ | This sample demonstrates the use of the XGameSaveFiles APIs to access folders on Xbox. | ✓ | ✓ | 
| __IntelligentDelivery__ | This sample demonstrates Intelligent Delivery APIs. | ✓ | ✓ | 
| __Lighting__ | This sample shows how to use the LampArray API. | ✓ | ✓ | 
| __LocalStorage__ | This sample shows how to use different local storage locations in a title for both Xbox and PC platforms. | ✓ | ✓ | 
| __MemoryBanks__ | This sample demonstrates several different methods available for managing memory banks. | ✓ |  | 
| __MemoryPlaceholders__ | This sample demonstrates how to use memory place holders, which are a way to reserve virtual address space ahead of time. | ✓ |  | 
| __MemoryStatistics__ | This sample demonstrates querying memory usage at runtime in your Xbox game. | ✓ |  | 
| __ModernGamertag__ | This sample demonstrates the use of a Glyph cache that can be used to store and render strings to a screen on Xbox. | ✓ | ✓ | 
| __MouseInput__ | This sample demonstrates how to implement mouse controls with GameInput. | ✓ |  | 
| __MultiExecutablePackage__ | This sample demonstrates how to manage multiple projects, dlls, and utility processes within a single solution. | ✓ | ✓ | 
| __MultiPackage__ | This sample demonstrates how to manage multiple packages that are capable of launching between each other. | ✓ | ✓ | 
| __NLSAndLocalization__ | This sample demonstrates how to localize package manifest as well as in-title resources. It also demonstrate usage of the NLS APIs on Xbox. | ✓ | ✓ | 
| __PIXCircularCaptureCombo__ | This sample shows how to use the PIX[Begin/End]Capture APIs to implement a circular buffer of captures. | ✓ | ✓ | 
| __RawDevice__ | This sample demonstrates how to read and write raw device messages using GameInput. | ✓ |  | 
| __SimpleDirectStorageCombo__ | Demonstrates several ways to use DirectStorage on Xbox Series X\|S, Desktop, and Xbox One. DirectStorage on Xbox One is handled through an emulation layer | ✓ | ✓ | 
| __SimpleExceptionHandling__ | Demonstrates various ways that C++ and SEH exceptions can occur in Microsoft GDK titles. | ✓ | ✓ | 
| __SimpleFFBWheel__ | This sample demonstrates how to use a force feedback steering wheel in the Microsoft GDK. | ✓ | ✓ | 
| __SimpleFrontPanel__ | The SimpleFrontPanel sample demonstrates the API covering the basic functionality that you will need to get started programming for the Xbox DevKit Front Panel. | ✓ |  | 
| __SimpleMDU__ | This sample demonstrates the basic properties of the Memory Decompression Unit (MDU). | ✓ |  | 
| __SimpleMultiExePackage__ | This sample demonstrates how to manage multiple projects with executables within a single solution. | ✓ | ✓ | 
| __SimplePLM__ | This sample shows the behavior of the Process Lifetime Management (PLM) events on Xbox. | ✓ |  | 
| __SimpleUserModel__ | This sample shows how to use the new Simple User Model introduced with the Microsoft Game Development Kit (April 2021). | ✓ | ✓ | 
| __SystemInfo__ | This sample demonstrates a number of APIs for querying system information and hardware capabilities. | ✓ | ✓ | 
| __UserManagement__ | This sample demonstrates user management with gamepad association for both single-user and multi-user scenarios on Xbox. | ✓ |  | 
 
<a id="tools"></a> 
 
### Tools 
 
| Sample | Description | Console | PC | 
| ------ | ----------- | ------- | -- | 
| __BWOIExample__ | This example demonstrates a method for building MSBuild-based projects using the Gaming.*.x64 platforms without having the Microsoft GDK installed. | ✓ | ✓ | 
| __CacheTestCombo__ | This sample works with the Cross-Core Memory Cost entry in the Microsoft GDK documentation. | ✓ | ✓ | 
| __CMakeExample__ | This is an example of using the CMake cross-platform build system to build an executable with the Microsoft Game Development Kit via the Ninja generator. | ✓ | ✓ | 
| __CMakeGDKExample__ | This is an example of using the CMake cross-platform build system to build an executable with the Microsoft Game Development Kit via the Visual Studio generator. | ✓ | ✓ | 
| __CMakeXboxConsoleApp__ | This is an example of using the CMake cross-platform build system to produce a 'Win32 console' application that can be executed on the Xbox hardware using the Microsoft GDK. | ✓ |  | 
| __DevkitTooling__ | This sample shows how to launch CPU and GPU subprocesses such that they can be run on Xbox Devkits as tools. | ✓ | ✓ | 
| __DevkitToolLauncher__ | This sample provides an Xbox application that facilitates running processes in the devkit’s title partition for tooling purposes. | ✓ | ✓ | 
| __DiaStreamPdbParse__ | This sample shows how to use the DIA (Debug Interface Access) SDK to resolve symbols within your title as well as how to override the file I/O used through the IOStream interface. | ✓ | ✓ | 
| __DumpTool__ | DumpTool runs in the Xbox Game OS and generates a crash dump for another process that you specify by name as an argument to the tool. | ✓ |  | 
| __FilePerfTestCombo__ | Supporting sample for the 'Maximizing File Performance on Xbox One' and 'Maximizing Performance on Project Scarlett' pages in the documentation. | ✓ | ✓ | 
| __MeshletConverter__ | The meshlet converter is a command line tool for use on PC. |  | ✓ | 
| __OSPrimitiveTestCombo__ | This sample works with the Costs for Synchronization Primitives entry in the Microsoft GDK documentation. | ✓ | ✓ | 
| __PlayInputMacro__ | This tool allows play back of recorded XBOM macros to a console from the command line. |  | ✓ | 
| __QueryingTimingCapture__ | This sample shows how to query the PIX timing capture using SQL. |  | ✓ | 
| __RemoteConsoleView__ | This sample shows how to consume the VideoStreamingControl from a WPF app, to show console content remotely on a PC, in a similar way to the Xbox One Manager. |  | ✓ | 
| __SolutionUpdater__ | This sample tool is provided as means to move a large number of Visual Studio Projects to the new GDKX programming model. |  | ✓ | 
| __WPAProfiles__ | These are WPA profiles for the Windows Performance Analyzer tool. | ✓ | ✓ | 
| __xbcompress__ | This samples demonstrates the Compression API introduced with Windows 8 which is supported for all Gaming.*.x64 platforms. | ✓ | ✓ | 
| __xbdepends__ | This is a command-line for Windows 10 machines intended to help diagnose build and launch issues for GDKX titles. | ✓ | ✓ | 
| __xbgamepad__ | This testing tool forwards XINPUT gamepad input on PC to a Xbox console. |  | ✓ | 
| __XboxAgentServerSample__ | This sample is a functioning web service to show how to manage a set of devkits within your studio using the Xbox Devkit Agent | ✓ |  | 
| __xtexconv__ | This sample is a PC side command-line tool which extends the standard TexConv command-line tool for texture conversion and preparation to support Xbox offline texture tiling for use with the CreatePlacedResourceX APIs in DirectX 12.X. | ✓ | ✓ | 
 
<a id="unity"></a> 
 
### Unity 
 
| Sample | Description | Console | PC | 
| ------ | ----------- | ------- | -- | 
| __UnityAchievements_Desktop__ | This sample demonstrates using the Title-Managed Achievements C# API provided by the Unity GDK Wrapper. |  | ✓ | 
| __UnityAchievements_Xbox__ | This sample demonstrates using the Title-Managed Achievements C# API provided by the Unity GDK Wrapper. | ✓ |  | 
| __UnityAssetWorkflow_Xbox__ | This sample demonstrates usage of Xbox console resources and tooling APIs available to the developer which can be utilized to facilitate quick iteration of game assets in Unity. | ✓ |  | 
| __UnityInGameStore_Desktop__ | This sample demonstrates the client-based operations used in presenting and operating an in-game storefront in Unity. |  | ✓ | 
| __UnityInGameStore_Xbox__ | This sample demonstrates the client-based operations used in presenting and operating an in-game storefront in Unity. | ✓ |  | 
| __UnityLeaderboardsTitleManaged_Desktop__ | The leaderboards sample demonstrates the usage of Xbox Live Leaderboards with Title-Managed stats in Unity. |  | ✓ | 
| __UnityLeaderboardsTitleManaged_Xbox__ | The leaderboards sample demonstrates the usage of Xbox Live Leaderboards with Title-Managed stats in Unity. | ✓ |  | 
| __UnityRumble_Desktop__ | This sample demonstrates multiplayer functionality using MPSD and PlayFab to build a complete end-to-end game experience in Unity. |  | ✓ | 
| __UnityRumble_Xbox__ | This sample demonstrates multiplayer functionality using MPSD and PlayFab to build a complete end-to-end game experience in Unity. | ✓ |  | 
| __UnityRumblePlayFabMultiplayer_Desktop__ | This sample demonstrates multiplayer functionality using PlayFab to build a complete end-to-end game experience in Unity. |  | ✓ | 
| __UnityRumblePlayFabMultiplayer_Xbox__ | This sample demonstrates multiplayer functionality using PlayFab to build a complete end-to-end game experience in Unity. | ✓ |  | 
| __UnitySimpleMPSD_Desktop__ | This sample demonstrates how to use MPSD to implement sessions and matchmaking for games in Unity. |  | ✓ | 
| __UnitySimpleMPSD_Xbox__ | This sample demonstrates how to use MPSD to implement sessions and matchmaking for games in Unity. | ✓ |  | 
| __UnitySimplePLM_Xbox__ | This sample shows the behavior of the Process Lifetime Management (PLM) events on Xbox in Unity. | ✓ |  | 
| __UnitySocialManager_Desktop__ | This sample demonstrates the Social Manager C# API provided by the Unity GDK Wrapper. |  | ✓ | 
| __UnitySocialManager_Xbox__ | This sample demonstrates the Social Manager C# API provided by the Unity GDK Wrapper. | ✓ |  | 
 
<a id="xcloud"></a> 
 
### xCloud 
 
| Sample | Description | Console | PC | 
| ------ | ----------- | ------- | -- | 
| __CloudReactiveUI__ | This sample demonstrates how to detect game streaming clients and change onscreen control layouts to handle differing input and orientation setups. | ✓ |  | 
| __CloudVariableReplacement__ | This sample demonstrates how to alter the state of the touch adaptation kit from within a game. | ✓ |  | 
| __CustomResolution__ | This sample demonstrates how to change rendering resolution and set streaming resolution to match streaming client characteristics. | ✓ |  | 
| __SimpleCloudAwareSample__ | This sample demonstrates how to detect game streaming clients, change onscreen control layouts, and read touch points. | ✓ |  | 
 
