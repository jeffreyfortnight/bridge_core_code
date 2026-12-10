---
author: sdgmiller
title: "D3D12XboxGetWritePointer (Xbox One family)"
description: "Gets a write pointer for the specified CPU descriptor handle."
kindex: D3D12XboxGetWritePointer
ms.author: mattbron
ms.topic: reference
edited: 07/18/2019
ms.date: '08/01/2022'
permissioned-type: secret
---

# D3D12XboxGetWritePointer (Xbox One family)  

Gets a write pointer for the specified CPU descriptor handle.  

## Syntax  
  
```cpp
void* D3D12XboxGetWritePointer(  
         const D3D12_CPU_DESCRIPTOR_HANDLE& Handle  
)  
```  
  
### Parameters  
  
*Handle* &nbsp;&nbsp;  
Type: D3D12_CPU_DESCRIPTOR_HANDLE&  

The CPU descriptor handle.  

### Return value

Type: void*
  
Returns a write pointer for the specified CPU descriptor handle.  
  
## Remarks  
  
Reading from the returned pointer is discouraged, because the memory returned is write-combined.  
  
## Requirements  
  
**Header:** d3d12_x.h
  
**Library:** Use d3d12_x.h (inline function)
  
**Supported platforms:** Xbox One family  
  
## See also

[d3d12_x](../gc\reference\graphics\d3d12_x/d3d12_x_members.md)  
[D3D12XboxGetCachedReadPointer](./d3d12xboxgetwritepointer.md)  
[D3D12_CPU_DESCRIPTOR_HANDLE](https://msdn.microsoft.com/library/windows/desktop/dn859369(v=vs.85).aspx)


