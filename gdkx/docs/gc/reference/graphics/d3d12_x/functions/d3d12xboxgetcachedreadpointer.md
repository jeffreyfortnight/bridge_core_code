---
author: sdgmiller
title: "D3D12XboxGetCachedReadPointer (Xbox One family)"
description: "Gets a cached read pointer for the specified CPU descriptor handle."
kindex: D3D12XboxGetCachedReadPointer
ms.author: mattbron
ms.topic: reference
edited: 07/18/2019
quality: good
ms.date: '08/01/2022'
permissioned-type: secret
---

# D3D12XboxGetCachedReadPointer (Xbox One family)  

Gets a cached read pointer for the specified CPU descriptor handle.  

## Syntax  
  
```cpp
const void* D3D12XboxGetCachedReadPointer(  
         const D3D12_CPU_DESCRIPTOR_HANDLE& Handle  
)  
```  
  
### Parameters  
  
*Handle* &nbsp;&nbsp;  
Type: D3D12_CPU_DESCRIPTOR_HANDLE&  

A [D3D12_CPU_DESCRIPTOR_HANDLE](https://learn.microsoft.com/windows/desktop/api/d3d12/ns-d3d12-d3d12_cpu_descriptor_handle) structure that contains the CPU descriptor handle.

### Return value

Type: const void*
  
A cached read pointer for the specified CPU descriptor handle.  
  
## Remarks  
  
The pointer returned is cached and points read-only memory. Writing to the returned pointer will result in an access violation.

The cached view of the descriptor is synchronized with write-combined writes to the returned memory segment.
  
## Requirements  
  
**Header:** d3d12_x.h
  
**Library:** Use d3d12_x.h (inline function)
  
**Supported platforms:** Xbox One family  
  
## See also

[d3d12_x](../gc\reference\graphics\d3d12_x/d3d12_x_members.md)  
[D3D12_CPU_DESCRIPTOR_HANDLE](https://learn.microsoft.com/windows/desktop/api/d3d12/ns-d3d12-d3d12_cpu_descriptor_handle)  
[D3D12XboxGetWritePointer](./d3d12xboxgetwritepointer.md)
  


