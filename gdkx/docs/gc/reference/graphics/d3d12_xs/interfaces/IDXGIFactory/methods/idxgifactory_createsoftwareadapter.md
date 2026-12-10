---
author: sdgmiller
title: "CreateSoftwareAdapter (Xbox Series consoles)"
description: "Create an adapter interface that represents a software adapter."
kindex: IDXGIFactory::CreateSoftwareAdapter
ms.author: xgdev
ms.topic: reference
edited: 00/00/0000
ms.date: '08/01/2022'
permissioned-type: secret
---

# IDXGIFactory::CreateSoftwareAdapter (Xbox Series consoles)  
  
Create an adapter interface that represents a software adapter.  
  
## Syntax  
  
```cpp
HRESULT CreateSoftwareAdapter(  
         HMODULE Module,  
         IDXGIAdapter** ppAdapter  
)  
```  
  
### Parameters  
  
*Module* &nbsp;&nbsp;\_In\_  
Type: [HMODULE](https://learn.microsoft.com/windows/win32/winprog/windows-data-types)  
  
Handle to the software adapter's dynamic link library (DLL).  
  
*ppAdapter* &nbsp;&nbsp;\_Out\_  
Type: [IDXGIAdapter](../../IDXGIAdapter/idxgiadapter.md)\*\*  
  
Address of a pointer to an [IDXGIAdapter](../../IDXGIAdapter/idxgiadapter.md) interface.  
  
### Return value  
Type: HRESULT
  
Returns S_OK if successful; otherwise, returns an error code. For a list of error codes, see [Direct3D 12 return codes](https://learn.microsoft.com/windows/win32/direct3d12/d3d12-graphics-reference-returnvalues).    
  
## Requirements  
  
**Header:** d3d12_xs.h  
  
**Library:** d3d12_xs.lib  
**Supported Platforms**: Xbox Series consoles  
  
## See also  
[IDXGIFactory](./idxgifactory_createsoftwareadapter.md)

  
  

