---
author: sdgmiller
title: "CheckInterfaceSupport (Xbox Series consoles)"
description: "Checks whether the system supports a device interface for a graphics component."
kindex: IDXGIAdapter::CheckInterfaceSupport
ms.author: xgdev
ms.topic: reference
edited: 00/00/0000
ms.date: '08/01/2022'
permissioned-type: secret
---

# IDXGIAdapter::CheckInterfaceSupport (Xbox Series consoles)  

Checks whether the system supports a device interface for a graphics component.

## Syntax  
  
```cpp
HRESULT CheckInterfaceSupport(  
         REFGUID InterfaceName,  
         LARGE_INTEGER* pUMDVersion  
)  
```  
  
### Parameters  
  
*InterfaceName* &nbsp;&nbsp;\_In\_  
Type: REFGUID  
  
The GUID of the interface of the device version for which support is being checked.
  
*pUMDVersion* &nbsp;&nbsp;\_Out\_  
Type: LARGE_INTEGER*  
  
The user mode driver version of *InterfaceName*. This is returned only if the interface is supported, otherwise this parameter will be **NULL**.
  
  
### Return value  
Type: HRESULT
  
Returns S_OK if successful; otherwise, returns an error code. For a list of error codes, see [Direct3D 12 return codes](https://learn.microsoft.com/windows/win32/direct3d12/d3d12-graphics-reference-returnvalues).    
  
## Requirements  
  
**Header:** d3d12_xs.h  
  
**Library:** d3d12_xs.lib  
**Supported Platforms**: Xbox Series consoles  
  
## See also  
[IDXGIAdapter](./idxgiadapter2_getdesc2.md)

  
  

