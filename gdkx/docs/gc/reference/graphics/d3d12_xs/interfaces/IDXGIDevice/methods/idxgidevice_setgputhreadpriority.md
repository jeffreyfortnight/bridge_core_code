---
author: sdgmiller
title: "SetGPUThreadPriority (Xbox Series consoles)"
description: "Sets the GPU thread priority."
kindex: IDXGIDevice::SetGPUThreadPriority
ms.author: xgdev
ms.topic: reference
edited: 00/00/0000
ms.date: '08/01/2022'
permissioned-type: secret
---

# IDXGIDevice::SetGPUThreadPriority (Xbox Series consoles)  

Sets the GPU thread priority.    

## Syntax  
  
```cpp
HRESULT SetGPUThreadPriority(  
         INT Priority  
)  
```  
  
### Parameters  
  
*Priority* &nbsp;&nbsp;\_In\_  
Type: INT  
  
A value that specifies the required GPU thread priority. This value must be between -7 and 7, inclusive, where 0 represents normal priority.    
  
  
### Return value  
Type: HRESULT
  
Returns S_OK if successful; otherwise, returns an error code. For a list of error codes, see [Direct3D 12 return codes](https://learn.microsoft.com/windows/win32/direct3d12/d3d12-graphics-reference-returnvalues).    
  
## Requirements  
  
**Header:** d3d12_xs.h  
  
**Library:** d3d12_xs.lib  
**Supported Platforms**: Xbox Series consoles  
  
## See also  
[IDXGIDevice](./idxgidevice_getgputhreadpriority.md)

  
  

