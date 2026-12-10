---
author: sdgmiller
title: "GetGpuAddressX (Xbox Series consoles)"
description: "Returns the base GPU virtual address of the memory allocation associated with the heap object."
kindex: ID3D12Heap1::GetGpuAddressX
ms.author: xgdev
ms.topic: reference
edited: 00/00/0000
ms.date: '08/01/2022'
permissioned-type: secret
---

# ID3D12Heap1::GetGpuAddressX (Xbox Series consoles)  
  
Returns the base GPU virtual address of the memory allocation associated with the heap object.  
  
## Syntax  
  
```cpp
D3D12_GPU_VIRTUAL_ADDRESS GetGpuAddressX(  
)  
```  
  
### Parameters  
  
None.  
  
### Return value  
Type: [D3D12_GPU_VIRTUAL_ADDRESS](https://learn.microsoft.com/windows/win32/direct3d12/d3d12_gpu_virtual_address)
  
The base GPU virtual address of the heap.  
  
## Requirements  
  
**Header:** d3d12_xs.h  
  
**Library:** d3d12_xs.lib  
**Supported Platforms**: Xbox Series consoles  
  
## See also  
[ID3D12Heap1](../gc\reference\graphics\d3d12_xs\interfaces\ID3D12Heap1/id3d12heap1.md)  
  

