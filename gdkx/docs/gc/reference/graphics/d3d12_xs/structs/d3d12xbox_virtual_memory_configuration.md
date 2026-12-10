---
author: sdgmiller
title: "D3D12XBOX_VIRTUAL_MEMORY_CONFIGURATION (Xbox Series consoles)"
description: "Parameters used to initialize the Direct3D graphics virtual memory system.  "
kindex: D3D12XBOX_VIRTUAL_MEMORY_CONFIGURATION
ms.author: xgdev
ms.topic: reference
edited: 00/00/0000
ms.date: '08/01/2022'
permissioned-type: secret
---

# D3D12XBOX_VIRTUAL_MEMORY_CONFIGURATION (Xbox Series consoles)  

Parameters used to initialize the Direct3D graphics virtual memory system.

## Syntax  
  
```cpp
typedef struct D3D12XBOX_VIRTUAL_MEMORY_CONFIGURATION {  
    D3D12XBOX_VIRTUAL_MEMORY_CONFIGURATION_FLAGS Flags;  
    UINT PageTableMemory4MBPageCount;  
    UINT FrameBufferPreserveMemorySizeBytes;  
    D3D12_GPU_VIRTUAL_ADDRESS MinimumValidGraphicsAddress;  
    D3D12_GPU_VIRTUAL_ADDRESS MaximumValidGraphicsAddress;  
} D3D12XBOX_VIRTUAL_MEMORY_CONFIGURATION  
```
  
### Members  
  
*Flags*  
Type: [D3D12XBOX_VIRTUAL_MEMORY_CONFIGURATION_FLAGS](../enums/d3d12xbox_virtual_memory_configuration_flags.md)  
  
No flags other than D3D12XBOX_VIRTUAL_MEMORY_CONFIGURATION_FLAG_NONE are currently supported.
  
*PageTableMemory4MBPageCount*  
Type: UINT  
  
Size of the GPU page table memory allocation, in units of 4MB.
Value must be at least 1 and will be clamped to no larger than 33.
Specify D3D12XBOX_PAGE_TABLE_MEMORY_4MB_PAGE_COUNT_DEFAULT for the default value (5 4MB pages).
  
*FrameBufferPreserveMemorySizeBytes*  
Type: UINT  
  
Size of the cross-process frame buffer preserve allocation, in bytes.
This memory is allocated out of the title's memory partition at the time of the first title process launch.
Subsequent title processes cannot change the size of the allocation or deallocate the allocation.

Specify 0 for no memory (default) or -1 for the legacy default value (approx. 10 MB). Value will be clamped to no larger than 64 MB.
  
*MinimumValidGraphicsAddress*  
Type: D3D12_GPU_VIRTUAL_ADDRESS  
  
Out parameter that is the minimum valid graphics virtual address. This value is always 2 GB.
  
*MaximumValidGraphicsAddress*  
Type: D3D12_GPU_VIRTUAL_ADDRESS  
  
Out parameter that is one byte past the maximum valid graphics virtual address.  This value is based upon the size of the GPU page tables defined by PageTableMemory4MBPageCount. Using the default parameters, this value is approximately 159.375 GB.
    
## Requirements  
  
**Header:** d3d12_xs.h  
**Supported Platforms**: Xbox Series consoles  
  
## See also  
[d3d12_xs](../gc\reference\graphics\d3d12_xs/d3d12_xs_members.md)  

  
  

