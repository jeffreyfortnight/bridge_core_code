---
author: sdgmiller
title: "D3D12XBOX_CREATE_DEVICE_PARAMETERS (Xbox Series consoles)"
description: "Specifies the parameters used during the creation of a device on Xbox hardware."
kindex: D3D12XBOX_CREATE_DEVICE_PARAMETERS
ms.author: xgdev
ms.topic: reference
edited: 00/00/0000
ms.date: '08/01/2022'
permissioned-type: secret
---

# D3D12XBOX_CREATE_DEVICE_PARAMETERS (Xbox Series consoles)  

Defines the parameters used during the creation of a device on Xbox Series consoles hardware.  

## Syntax  
  
```cpp
typedef struct D3D12XBOX_CREATE_DEVICE_PARAMETERS {  
    UINT Version;  
    D3D12XBOX_PROCESS_DEBUG_FLAGS ProcessDebugFlags;  
    UINT GraphicsCommandQueueRingSizeBytes;  
    D3D12_GPU_VIRTUAL_ADDRESS pOffchipTessellationBuffer;  
    UINT GraphicsScratchMemorySizeBytes;  
    UINT ComputeScratchMemorySizeBytes;  
    BOOL DisableGeometryShaderAllocations;  
    BOOL DisableTessellationShaderAllocations;  
    BOOL DisableDXR;  
    BOOL DisableAutomaticDPBBBreakBatchEvents;  
    D3D12_GPU_VIRTUAL_ADDRESS pDXRStackBuffer;  
    UINT DXRStackBufferOverrideSizeBytes;  
    D3D12XBOX_CREATE_DEVICE_FLAGS CreateDeviceFlags;       // Flags
    UINT AutoHDRPaperWhiteLevelNits;                       // Sets the paper white (SDR brightness) when AutoHDR is enabled, or 0 to use the default.    
    BOOL DisableAutomaticCommandSegmentChaining;
    UINT AmplificationShaderIndirectArgsBufferSize;
    UINT AmplificationShaderPayloadBufferSize;
} D3D12XBOX_CREATE_DEVICE_PARAMETERS  
```
  
### Members  
  
*Version*  
Type: UINT  
  
Specifies the SDK version. Set to **D3D12_SDK_VERSION**.  
  
*ProcessDebugFlags*  
Type: [D3D12XBOX_PROCESS_DEBUG_FLAGS](../../d3d12_x/enums/d3d12xbox_process_debug_flags.md)  
  
Specifies the flags to use to debug a process. This parameter overrides any settings set by [D3D12XboxSetProcessDebugFlags](../../d3d12_x/functions/d3d12xboxsetprocessdebugflags.md) or [SetProcessDebugFlags](../../d3d12_x/interfaces/id3d12debug/methods/id3d12debug_setprocessdebugflags.md).  
  
*GraphicsCommandQueueRingSizeBytes*  
Type: UINT  
  
Specifies the amount of memory to reserve for command-queue ring buffers. The minimum value is 128 KB and must be set in increments of 64 KB. To set the default size of 4 MB, set the value to **D3D12XBOX_DEFAULT_SIZE_BYTES**.  
  
*pOffchipTessellationBuffer*  
Type: D3D12_GPU_VIRTUAL_ADDRESS  
  
Specifies the virtual address of a buffer where tessellation factors are stored. This can be a pointer to a graphics memory buffer of size **D3D12XBOX_OFFCHIP_TESSELLATION_BUFFER_SIZE**, or 0, for the driver to allocate one.  
  
*GraphicsScratchMemorySizeBytes*  
Type: UINT  
  
Specifies the amount of scratch memory to reserve for graphics shaders. Set to 0 or, to specify the default size of 16 MB, set to **D3D12XBOX_DEFAULT_SIZE_BYTES**.  
  
*ComputeScratchMemorySizeBytes*  
Type: UINT  
  
Specifies the amount of scratch memory to reserve for compute shaders. Set to 0 or, to specify the default size of 16 MB, set to **D3D12XBOX_DEFAULT_SIZE_BYTES**.   
  
*DisableGeometryShaderAllocations*  
Type: BOOL  
  
Set to  **true** to disable geometry shaders (GS). This prevents off-chip GS from being used on the device and reduces memory usage by not allocating GS ring buffers.  
  
*DisableTessellationShaderAllocations*  
Type: BOOL  
  
Set to **true** to disable tessellation, both on-chip and off-chip. This prevents tessellation from being used on this device and reduces memory usage by not allocating tessellator ring buffers.
  
*DisableDXR*  
Type: BOOL  
  
Set to **true** to disable DirectX raytracing. This reduces memory usage by not allocating driver structures associated with raytracing support.
  
*DisableAutomaticDPBBBreakBatchEvents*  
Type: BOOL  
  
Prevents the driver from automatically issuing break batch events for Deferred Primitive Batch Binning (DPBB).   

*pDXRStackBuffer*  
Type: D3D12_GPU_VIRTUAL_ADDRESS  
  
`D3D12_GPU_VIRTUAL_ADDRESS_NULL (0)` for the driver to allocate, `D3D12_GPU_VIRTUAL_ADDRESS_UNKNOWN (-1)` to skip allocation (useful when only inline-raytracing is used). Otherwise points to a title-allocated scratch buffer for DispatchRays calls, and *DXRStackBufferOverrideSizeBytes* should indicate the buffer size.  

*DXRStackBufferOverrideSizeBytes*  
Type: UINT  
  
Override the default DXR stack size allocation. Use `0` for the driver's default. If setting *pDXRStackBuffer*, this value must indicate the size of that allocation.  

*CreateDeviceFlags*  
Type: [D3D12XBOX_CREATE_DEVICE_FLAGS](../enums/d3d12xbox_create_device_flags_xs.md)

Device creation flags.

*AutoHDRPaperWhiteLevelNits*  
Type: UINT

Specifies the maximum luminance of white in Nits in the source content that is considered to be not bright. Lower values produce deeper blacks and higher contrast, higher values produce lighter blacks and lower contrast. The parameter can be tuned to match content, but the perception of blackness is also affected by TV settings and ambient room lighting. Typical values are from 50 Nits to 200 Nits. Setting it to 0 makes D3D use the default and this is normally recommended. This parameter only has effect when automatic HDR upconversion is enabled (**D3D12XBOX_CREATE_DEVICE_FLAG_ENABLE_AUTO_HDR**) and is illegal to specify when the conversion is not enabled.
  
*DisableAutomaticCommandSegmentChaining*  
Type: BOOL  
  
Disables automatic command segment chaining.

*AmplificationShaderIndirectArgsBufferSize*  
Type: UINT

Sets the size of the indirect arguments buffer used for AS-MS pipelines in the DispatchMesh API. Setting this to **D3D12XBOX_DEFAULT_SIZE_BYTES** will currently allocate a 64 KB buffer. If you don't use AS-MS pipelines, you can set this to 0 to prevent any allocation.

Each AS threadgroup launched in a DispatchMesh call requires a [D3D12XBOX_DISPATCH_MESH_X_ARGUMENTS](./d3d12xbox_dispatch_mesh_x_arguments.md) struct. If you allocate less than what is required by you maximum-sized DispatchMesh call, the draw will be broken into batches to fit the buffer.

*AmplificationShaderPayloadBufferSize*  
Type: UINT

Sets the size of the payload buffer used for AS-MS pipelines in the DispatchMesh API. Setting this to **D3D12XBOX_DEFAULT_SIZE_BYTES** will currently allocate a 64 KB buffer. If you don't use AS-MS pipelines, you can set this to 0 to prevent any allocation.

## Remarks  
  
[D3D12XboxCreateDevice](../../d3d12_x/functions/d3d12xboxcreatedevice.md) uses this structure.
  
## Requirements  
  
**Header:** d3d12_xs.h  
**Supported Platforms**: Xbox Series consoles  
  
## See also  
[d3d12_xs](../gc\reference\graphics\d3d12_xs/d3d12_xs_members.md)  

  
  


