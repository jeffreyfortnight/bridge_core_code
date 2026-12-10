---
author: sdgmiller
title: "D3D12XBOX_ZERO_MEMORY_BUFFERS (Xbox Series consoles)"
description: "Control stucture provided by the title to the D3D12ZeroMemoryX API."
kindex: D3D12XBOX_ZERO_MEMORY_BUFFERS
ms.author: jackell
ms.topic: reference
edited: 00/00/0000
ms.date: '08/01/2022'
permissioned-type: secret
---

# D3D12XBOX_ZERO_MEMORY_BUFFERS (Xbox Series consoles)  

Control stucture provided by the title to the [D3D12ZeroMemoryX](../functions/d3d12zeromemoryx.md) API.

## Syntax  
  
```cpp
typedef struct D3D12XBOX_ZERO_MEMORY_BUFFERS {  
    D3D12_GPU_VIRTUAL_ADDRESS ExecutableMemoryBuffer;  
    UINT ExecutableMemoryBufferSizeBytes;  
    D3D12_GPU_VIRTUAL_ADDRESS UncachedMemoryBuffer;  
    UINT UncachedMemoryBufferSizeBytes;  
} D3D12XBOX_ZERO_MEMORY_BUFFERS  
```
  
### Members  
  
*ExecutableMemoryBuffer*  
Type: D3D12_GPU_VIRTUAL_ADDRESS  
  
Pointer to GPU executable memory allocated by the title. Must point to at least 64 KB of [XALLOC_MEMTYPE_GRAPHICS_COMMAND_BUFFER_WRITECOMBINE](https://learn.microsoft.com/gaming/gdk/_content/gc/reference/system/xmem/functions/xmemalloc) memory.  
  
*ExecutableMemoryBufferSizeBytes*  
Type: UINT  
  
The size of the GPU executable memory. Must be at least 64 KB.
  
*UncachedMemoryBuffer*  
Type: D3D12_GPU_VIRTUAL_ADDRESS  
  
Pointer to GPU uncached memory allocated by the title. Must point to at least 256 bytes of [XALLOC_MEMTYPE_GRAPHICS_GPU_UNCACHED](https://learn.microsoft.com/gaming/gdk/_content/gc/reference/system/xmem/functions/xmemalloc) memory.
  
*UncachedMemoryBufferSizeBytes*  
Type: UINT  
  
The size of the GPU uncached memory. Must be at least 256 bytes.
  
## Requirements  
  
**Header:** d3d12_xs.h
  
**Supported Platforms**: Xbox Series consoles
  
## See also  
[d3d12_xs](../gc\reference\graphics\d3d12_xs/d3d12_xs_members.md)  
  
  

