---
author: sdgmiller
title: "D3D12XBOX_CREATE_DEVICE_PARAMETERS (Xbox One family)"
description: "Specifies the parameters used during the creation of a device on Xbox hardware."
kindex: D3D12XBOX_CREATE_DEVICE_PARAMETERS
ms.author: mattbron
ms.topic: reference
edited: 07/11/2019
ms.date: '08/01/2022'
permissioned-type: secret
---

# D3D12XBOX_CREATE_DEVICE_PARAMETERS (Xbox One family)  

Defines the parameters used during the creation of a device on Xbox One family hardware.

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
} D3D12XBOX_CREATE_DEVICE_PARAMETERS
```

### Members

*Version*
Type: UINT

Specifies the SDK version. Set to **D3D12_SDK_VERSION**.

*ProcessDebugFlags*
Type: [D3D12XBOX_PROCESS_DEBUG_FLAGS](../enums/d3d12xbox_process_debug_flags.md)

Specifies the flags to use to debug a process. This parameter overrides any settings set by [D3D12XboxSetProcessDebugFlags](../functions/d3d12xboxsetprocessdebugflags.md) or [SetProcessDebugFlags](../interfaces/id3d12debug/methods/id3d12debug_setprocessdebugflags.md).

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
  
## Remarks

[D3D12XboxCreateDevice](../functions/d3d12xboxcreatedevice.md) uses this structure.

## Requirements

**Header:** d3d12_x.h

**Supported platforms:** Xbox One family

## See also

[d3d12_x](../gc\reference\graphics\d3d12_x/d3d12_x_members.md)

