---
author: sdgmiller
title: "IDXGIAdapter::GetDesc (Xbox Series consoles)"
description: "Gets a DXGI description of an adapter."
kindex: IDXGIAdapter::GetDesc
ms.author: xgdev
ms.topic: reference
edited: 00/00/0000
ms.date: '08/01/2022'
permissioned-type: secret
---

# IDXGIAdapter::GetDesc (Xbox Series consoles)  

Gets a Microsoft DirectX Graphics Infrastructure (DXGI) description of an adapter.    

## Syntax  
  
```cpp
HRESULT GetDesc(  
         DXGI_ADAPTER_DESC* pDesc  
)  
```  
  
### Parameters  
  
*pDesc* &nbsp;&nbsp;\_Out\_  
Type: DXGI_ADAPTER_DESC*  
  
A pointer to a [DXGI_ADAPTER_DESC](https://learn.microsoft.com/windows/win32/api/dxgi/ns-dxgi-dxgi_adapter_desc) structure that describes the adapter.    
  
  
### Return value  
Type: HRESULT
  
Returns S_OK if successful; otherwise, returns an error code. For a list of error codes, see [Direct3D 12 return codes](https://learn.microsoft.com/windows/win32/direct3d12/d3d12-graphics-reference-returnvalues).    
  
## Requirements  
  
**Header:** d3d12_xs.h  
  
**Library:** d3d12_xs.lib  
**Supported Platforms**: Xbox Series consoles  
  
## See also  
[IDXGIAdapter](./idxgiadapter2_getdesc2.md)

  
  

