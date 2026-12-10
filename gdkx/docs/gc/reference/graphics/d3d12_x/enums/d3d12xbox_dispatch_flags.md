---
author: sdgmiller
title: "D3D12XBOX_DISPATCH_FLAGS (Xbox One family)"
description: "Flags for controlling ID3D12GraphicsCommandList.DispatchX."
kindex: D3D12XBOX_DISPATCH_FLAGS
ms.author: mattbron
ms.topic: reference
edited: 07/25/2019
ms.date: '08/01/2022'
permissioned-type: secret
---

# D3D12XBOX_DISPATCH_FLAGS (Xbox One family)  

Flags for controlling [ID3D12GraphicsCommandList.DispatchX](../interfaces/id3d12graphicscommandlist/methods/id3d12graphicscommandlist_dispatchx.md).  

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
| D3D12XBOX_DISPATCH_FLAG_ENABLE_OUT_OF_ORDER | If 0, all CS waves in the SPI must be launched in order. If 1, CS waves in the SPI can be launched out of order. |  
| D3D12XBOX_DISPATCH_FLAG_DISABLE_VOLATILE_VECTOR_L1 | Disable volatile vector L1. |  
| D3D12XBOX_DISPATCH_FLAG_DISABLE_VOLATILE_SCALAR_L1 | Disable volatile scalar L1. |  
| D3D12XBOX_DISPATCH_FLAG_INVALIDATE_VOLATILE_SCALAR_L1 | Invalidate all volatile-tagged cache-line scalar L1. |  
| D3D12XBOX_DISPATCH_FLAG_INVALIDATE_VOLATILE_VECTOR_L1 | Invalidate all volatile-tagged cache-line vector L1. |  
  
## Remarks  
  
`D3D12XBOX_DISPATCH_FLAGS` are used for controlling [ID3D12GraphicsCommandList.DispatchX](../interfaces/id3d12graphicscommandlist/methods/id3d12graphicscommandlist_dispatchx.md).  
These enumeration constants are passed in as a bitwise-OR'd combination.  
For more information about the generic Direct3d 12 version of the `ID3D12GraphicsCommandList::DispatchX` method, see [Dispatch](https://learn.microsoft.com/
windows/win32/api/d3d12/nf-d3d12-id3d12graphicscommandlist-dispatch).  
  
## Requirements  
  
**Header:** d3d12_x.h  
  
**Supported platforms:** Xbox One family  
  
## See also  
  
[d3d12_x](../gc\reference\graphics\d3d12_x/d3d12_x_members.md)

