---
author: sdgmiller
title: "GetGPUThreadPriority (Xbox Series consoles)"
description: "Gets the GPU thread priority."
kindex: IDXGIDevice::GetGPUThreadPriority
ms.author: xgdev
ms.topic: reference
edited: 00/00/0000
ms.date: '08/01/2022'
permissioned-type: secret
---

# IDXGIDevice::GetGPUThreadPriority (Xbox Series consoles)  

Gets the GPU thread priority.    

## Syntax  
  
```cpp
HRESULT GetGPUThreadPriority(  
         INT* pPriority  
)  
```  
  
### Parameters  
  
*pPriority* &nbsp;&nbsp;\_Out\_  
Type: INT*  
  
A pointer to a variable that receives a value that indicates the current GPU thread priority. The value will be between -7 and 7, inclusive, where 0 represents normal priority.    
  
  
### Return value  
Type: HRESULT
  
Returns S_OK if successful; otherwise, returns an error code. For a list of error codes, see [Direct3D 12 return codes](https://learn.microsoft.com/windows/win32/direct3d12/d3d12-graphics-reference-returnvalues).    
  
## Requirements  
  
**Header:** d3d12_xs.h  
  
**Library:** d3d12_xs.lib  
**Supported Platforms**: Xbox Series consoles  
  
## See also  
[IDXGIDevice](./idxgidevice_getgputhreadpriority.md)

  
  

