---
author: sdgmiller
title: "SetMaximumFrameLatency (Xbox Series consoles)"
description: "Sets the number of frames that the system is allowed to queue for rendering."
kindex: IDXGIDevice1::SetMaximumFrameLatency
ms.author: xgdev
ms.topic: reference
edited: 00/00/0000
ms.date: '08/01/2022'
permissioned-type: secret
---

# IDXGIDevice1::SetMaximumFrameLatency (Xbox Series consoles)  

Sets the number of frames that the system is allowed to queue for rendering.    

## Syntax  
  
```cpp
HRESULT SetMaximumFrameLatency(  
         UINT MaxLatency  
)  
```  
  
### Parameters  
  
*MaxLatency* &nbsp;&nbsp;\_In\_  
Type: UINT  
  
The maximum number of back buffer frames that a driver can queue. The value defaults to 3, but can range from 1 to 16. A value of 0 will reset latency to the default. For multi-head devices, this value is specified per-head.    
   
### Return value  
Type: HRESULT
  
Returns S_OK if successful; otherwise, returns an error code. For a list of error codes, see [Direct3D 12 return codes](https://learn.microsoft.com/windows/win32/direct3d12/d3d12-graphics-reference-returnvalues).    
  
## Requirements  
  
**Header:** d3d12_xs.h  
  
**Library:** d3d12_xs.lib  
**Supported Platforms**: Xbox Series consoles  
  
## See also  
[IDXGIDevice1](../gc\reference\graphics\d3d12_xs\interfaces\IDXGIDevice1/idxgidevice1.md)

  
  

