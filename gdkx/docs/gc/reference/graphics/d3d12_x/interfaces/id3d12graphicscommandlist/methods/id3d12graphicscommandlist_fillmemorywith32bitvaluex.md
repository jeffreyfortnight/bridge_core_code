---
author: sdgmiller
title: "ID3D12GraphicsCommandList::FillMemoryWith32BitValueX (Xbox One family)"
description: "Fills the specified range of GPU memory with the specified 32-bit value."
kindex:
- ID3D12GraphicsCommandList::FillMemoryWith32BitValueX
- FillMemoryWith32BitValueX
ms.author: mattbron
ms.topic: reference
edited: 07/18/2019
ms.date: '08/01/2022'
permissioned-type: secret
---

# ID3D12GraphicsCommandList::FillMemoryWith32BitValueX (Xbox One family)  

Fills the specified range of GPU memory with the specified 32-bit value.  

## Syntax  
  
```cpp
void FillMemoryWith32BitValueX(  
         D3D12_GPU_VIRTUAL_ADDRESS Destination,  
         UINT64 SizeBytes,  
         UINT Value,  
         D3D12XBOX_COPY_FLAGS Flags  
)  
```  
  
### Parameters  
  
*Destination* &nbsp;&nbsp;  
Type: [D3D12_GPU_VIRTUAL_ADDRESS](https://learn.microsoft.com/windows/win32/direct3d12/d3d12_gpu_virtual_address)
  
The base address in memory to fill with the 32-bit value.

*SizeBytes* &nbsp;&nbsp;  
Type: UINT64  
  
The size, in bytes, of the memory to fill. The size must be a multiple of 4 bytes.  

*Value* &nbsp;&nbsp;  
Type: UINT  
  
The 32-bit value to write to the specified memory range.  

*Flags* &nbsp;&nbsp;  
Type: [D3D12XBOX_COPY_FLAGS](../../../enums/d3d12xbox_copy_flags.md)  
  
A bitwise-OR'd combination of **D3D12XBOX_COPY_FLAGS** enumeration constants that control the operation. Currently, *Flags* must be set to **D3D12XBOX_COPY_FLAG_NONE**.  
  
### Return value

Type: void
  
## Requirements  
  
**Header:** d3d12_x.h
  
***Library:** d3d12_x.lib
  
**Supported platforms:** Xbox One family  
  
## See also

[ID3D12GraphicsCommandList](./id3d12graphicscommandlist_dispatchx.md)  
[FillMemoryWith64BitValueX](../gc\reference\graphics\d3d12_x\interfaces\id3d12graphicscommandlist/id3d12graphicscommandlist.md)  
[FillMemoryWith128BitValueX](../gc\reference\graphics\d3d12_x\interfaces\id3d12graphicscommandlist/id3d12graphicscommandlist.md)


