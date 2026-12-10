---
author: sdgmiller
title: "GetAdapter (Xbox Series consoles)"
description: "Returns the adapter for the specified device."
kindex: IDXGIDevice::GetAdapter
ms.author: xgdev
ms.topic: reference
edited: 00/00/0000
ms.date: '08/01/2022'
permissioned-type: secret
---

# IDXGIDevice::GetAdapter (Xbox Series consoles)  

Returns the adapter for the specified device.    

## Syntax  
  
```cpp
HRESULT GetAdapter(  
         IDXGIAdapter** pAdapter  
)  
```  
  
### Parameters  
  
*pAdapter* &nbsp;&nbsp;\_Out\_  
Type: IDXGIAdapter**  
  
The address of an [IDXGIAdapter](../../IDXGIAdapter/idxgiadapter.md) interface pointer to the adapter. This parameter must not be **NULL**.    
  
  
### Return value  
Type: HRESULT
  
Returns S_OK if successful; otherwise, returns an error code. For a list of error codes, see [Direct3D 12 return codes](https://learn.microsoft.com/windows/win32/direct3d12/d3d12-graphics-reference-returnvalues).    
  
## Requirements  
  
**Header:** d3d12_xs.h  
  
**Library:** d3d12_xs.lib  
**Supported Platforms**: Xbox Series consoles  
  
## See also  
[IDXGIDevice](./idxgidevice_getgputhreadpriority.md)

  
  

