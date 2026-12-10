---
author: sdgmiller
title: "AllocateFromCommandAllocatorX"
description: "TBD"
kindex:
- AllocateFromCommandAllocatorX
- ID3D12GraphicsCommandList8::AllocateFromCommandAllocatorX
ms.author: xgdev
ms.topic: reference
edited: 00/00/0000
permissioned-type: secret
---

# ID3D12GraphicsCommandList8::AllocateFromCommandAllocatorX  

Allocate memory with the same lifetime as the associated command list. This can be used to prepare data on the CPU timeline to be read on the GPU timeline such as for dynamic shader inputs.    

## Syntax  
  
```cpp
void* AllocateFromCommandAllocatorX(  
         UINT sizeBytes,  
         UINT alignmentBytes  
)  
```  
  
### Parameters  
  
*sizeBytes* &nbsp;&nbsp;\_In\_  
Type: UINT  
  
Size of the allocation in bytes.    
  
*alignmentBytes* &nbsp;&nbsp;\_In\_  
Type: UINT  
  
Minimum alignment of the allocation in bytes.    
  
  
### Return value  
Type: void*
  
The address of the allocated memory. This is a valid GPU pointer and may be cast to D3D12_GPU_VIRTUAL_ADDRESS.  
  
If memory is unavailable, nullptr will be returned.  
  
Caution: The memory may be write combined and not CPU cached. CPU reads should be avoided.    
  
## Requirements  
  
**Header:** d3d12_xs.h
  
**Library:** d3d12_xs.lib   

**Supported Platforms**: Xbox Series consoles  
  
## See also  
[ID3D12GraphicsCommandList8](../gc\reference\graphics\d3d12_x\interfaces\id3d12graphicscommandlist/id3d12graphicscommandlist.md)
  
  


