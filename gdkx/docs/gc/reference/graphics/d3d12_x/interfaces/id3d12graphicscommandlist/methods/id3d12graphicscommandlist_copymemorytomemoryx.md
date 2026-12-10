---
author: sdgmiller
title: "ID3D12GraphicsCommandList::CopyMemoryToMemoryX (Xbox One family)"
description: "Copies data from one GPU virtual address to another."
kindex:
- ID3D12GraphicsCommandList::CopyMemoryToMemoryX
- CopyMemoryToMemoryX
ms.author: mattbron
ms.topic: reference
edited: 07/18/2019
ms.date: '08/01/2022'
permissioned-type: secret
---

# ID3D12GraphicsCommandList::CopyMemoryToMemoryX (Xbox One family)  

Copies data from one GPU virtual address to another.

## Syntax  
  
```cpp
void CopyMemoryToMemoryX(  
         D3D12_GPU_VIRTUAL_ADDRESS Destination,  
         D3D12_GPU_VIRTUAL_ADDRESS Source,  
         UINT64 SizeBytes,  
         D3D12XBOX_COPY_FLAGS Flags  
)  
```  
  
### Parameters  
  
*Destination* &nbsp;&nbsp;  
Type: [D3D12_GPU_VIRTUAL_ADDRESS](https://learn.microsoft.com/windows/win32/direct3d12/d3d12_gpu_virtual_address)
  
The address to copy to.  

*Source* &nbsp;&nbsp;  
Type: [D3D12_GPU_VIRTUAL_ADDRESS](https://learn.microsoft.com/windows/win32/direct3d12/d3d12_gpu_virtual_address)  
  
The address to copy from.  

*SizeBytes* &nbsp;&nbsp;  
Type: UINT64  
  
The size of the memory to copy, in bytes.  

*Flags* &nbsp;&nbsp;  
Type: [D3D12XBOX_COPY_FLAGS](../../../enums/d3d12xbox_copy_flags.md)  
  
A bitwise-OR'd combination of **D3D12XBOX_COPY_FLAGS** enumeration constants that specifies how the memory is copied.
  
### Return value

Type: void
  
## Requirements  
  
**Header:** d3d12_x.h
  
**Library:** d3d12_x.lib
  
**Supported platforms:** Xbox One family  
  
## See also

[ID3D12GraphicsCommandList](./id3d12graphicscommandlist_dispatchx.md)

