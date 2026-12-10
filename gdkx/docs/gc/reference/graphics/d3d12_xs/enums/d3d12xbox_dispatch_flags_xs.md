---
author: sdgmiller
title: "D3D12XBOX_DISPATCH_FLAGS (Xbox Series consoles)"
description: "Flags for controlling ID3D12GraphicsCommandList.DispatchX."
kindex: D3D12XBOX_DISPATCH_FLAGS
ms.author: mattbron
ms.topic: reference
edited: 00/00/0000
ms.date: '08/01/2022'
permissioned-type: secret
---

# D3D12XBOX_DISPATCH_FLAGS (Xbox Series consoles)  

Flags for controlling [ID3D12GraphicsCommandList.DispatchX](../../d3d12_x/interfaces/id3d12graphicscommandlist/methods/id3d12graphicscommandlist_dispatchx.md).  

## Syntax  
  
```cpp
typedef enum D3D12XBOX_DISPATCH_FLAGS  : UINT  
{  
    D3D12XBOX_DISPATCH_FLAG_NONE = 0x00000000,  
    D3D12XBOX_DISPATCH_FLAG_FORCE_START_AT_000 = 0x00000004,  
    D3D12XBOX_DISPATCH_FLAG_ENABLE_ORDERED_APPEND = 0x00000008,  
    D3D12XBOX_DISPATCH_FLAG_ORDERED_APPEND_WAVEID_PER_THREADGROUP = 0x00000010,  
    D3D12XBOX_DISPATCH_FLAG_USE_THREAD_DIMENSIONS = 0x00000020,  
    D3D12XBOX_DISPATCH_FLAG_ENABLE_OUT_OF_ORDER = 0x00000040,  
    D3D12XBOX_DISPATCH_FLAG_DISABLE_VOLATILE_VECTOR_L1 = 0x00000080,  
    D3D12XBOX_DISPATCH_FLAG_DISABLE_VOLATILE_SCALAR_L1 = 0x00000200,  
    D3D12XBOX_DISPATCH_FLAG_INVALIDATE_VOLATILE_SCALAR_L1 = 0x00000400,  
    D3D12XBOX_DISPATCH_FLAG_INVALIDATE_VOLATILE_VECTOR_L1 = 0x00000800,  
    D3D12XBOX_DISPATCH_FLAG_W32 = 0x00008000,  
} D3D12XBOX_DISPATCH_FLAGS  
```  
  
## Constants  
  
| Constant | Description |
| --- | --- |
| D3D12XBOX_DISPATCH_FLAG_NONE | No flags. |  
| D3D12XBOX_DISPATCH_FLAG_FORCE_START_AT_000 | If 0, respect each of COMPUTE_START_X, COMPUTE_START_Y, and COMPUTE_START_Z. If 1, override each of COMPUTE_START_X, COMPUTE_START_Y, and COMPUTE_START_Z, and set them to 0. |  
| D3D12XBOX_DISPATCH_FLAG_ENABLE_ORDERED_APPEND | If 0, don't support Ordered Append. If 1, support Ordered Append. |  
| D3D12XBOX_DISPATCH_FLAG_ORDERED_APPEND_WAVEID_PER_THREADGROUP | If 0, support the unique wave ID per wave. If 1, support the unique wave ID per ThreadGroup. |  
| D3D12XBOX_DISPATCH_FLAG_USE_THREAD_DIMENSIONS | If 1, interpret the *ThreadGroupCount* parameters as the total thread counts to be dispatched in each dimension. |  
| D3D12XBOX_DISPATCH_FLAG_ENABLE_OUT_OF_ORDER | If 0, all CS waves in the SPI must be launched in order. If 1, CS waves in the SPI can be launched out of order. This flag must be used only on Async queues (see [Remarks](#remarks) for details) |
| D3D12XBOX_DISPATCH_FLAG_DISABLE_VOLATILE_VECTOR_L1 | Disable volatile vector L1. |  
| D3D12XBOX_DISPATCH_FLAG_DISABLE_VOLATILE_SCALAR_L1 | Disable volatile scalar L1. |  
| D3D12XBOX_DISPATCH_FLAG_INVALIDATE_VOLATILE_SCALAR_L1 | Invalidate all volatile-tagged cache-line scalar L1. |  
| D3D12XBOX_DISPATCH_FLAG_INVALIDATE_VOLATILE_VECTOR_L1 | Invalidate all volatile-tagged cache-line vector L1. |  
| D3D12XBOX_DISPATCH_FLAG_W32 | If set, enable wave 32 workloads, else default is wave 64. |  
  
## Remarks  
  
`D3D12XBOX_DISPATCH_FLAGS` are used for controlling [ID3D12GraphicsCommandList.DispatchX](../../d3d12_x/interfaces/id3d12graphicscommandlist/methods/id3d12graphicscommandlist_dispatchx.md).  
These enumeration constants are passed in as a bitwise-OR'd combination.  

- `D3D12XBOX_DISPATCH_FLAG_ENABLE_OUT_OF_ORDER` flag can be used to achieve the launch rate of 2 waves on Xbox Series X
  and 1 wave on Xbox Series S per clock cycle for threadgroups containing single wave in wave32 mode and declared with
  only one threadgroup dimension, for example `[numthreads(X, 1, 1)]`. Please refer to [**GpuBench**](https://learn.microsoft.com/gaming/gdk/_content/gc/samples/gdk-console-samples)
  sample's *"LaunchRate(ACS)"* benchmark for more details.

- `D3D12XBOX_DISPATCH_FLAG_W32` flag must be set only when bound compute shader was compiled with `-D__XBOX_ENABLE_WAVE32=1` (see [**Xbox Shader Compiler Defines**](https://learn.microsoft.com/gaming/gdk/_content/gc/tools-console/xbox-tools-and-apis/shadercompiler/dxc-xbox-defines)


For more information about the generic Direct3d 12 version of the `ID3D12GraphicsCommandList::DispatchX` method, see [Dispatch](https://learn.microsoft.com/
windows/win32/api/d3d12/nf-d3d12-id3d12graphicscommandlist-dispatch).  
  
## Requirements  
  
**Header:** d3d12_xs.h
**Supported Platforms**: Xbox Series consoles
  
## See also  
[d3d12_xs](../gc\reference\graphics\d3d12_xs/d3d12_xs_members.md)  

  
  

