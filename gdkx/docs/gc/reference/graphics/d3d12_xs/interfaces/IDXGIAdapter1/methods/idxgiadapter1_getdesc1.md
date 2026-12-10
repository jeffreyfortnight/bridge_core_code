---
author: sdgmiller
title: "GetDesc1 (Xbox Series consoles)"
description: "Gets a DXGI 1.1 description of an adapter."
kindex: IDXGIAdapter1::GetDesc1
ms.author: xgdev
ms.topic: reference
edited: 00/00/0000
ms.date: '08/01/2022'
permissioned-type: secret
---

# IDXGIAdapter1::GetDesc1 (Xbox Series consoles)  

Gets a Microsoft DirectX Graphics Infrastructure (DXGI) 1.1 description of an adapter.    

## Syntax  
  
```cpp
HRESULT GetDesc1(  
         DXGI_ADAPTER_DESC1* pDesc  
)  
```  
  
### Parameters  
  
*pDesc* &nbsp;&nbsp;\_Out\_  
Type: DXGI_ADAPTER_DESC1*  
  
A pointer to a [DXGI_ADAPTER_DESC1](https://learn.microsoft.com/windows/win32/api/dxgi/ns-dxgi-dxgi_adapter_desc1) structure that describes the adapter.    
  
  
### Return value  
Type: HRESULT
  
Returns S_OK if successful; otherwise, returns an error code. For a list of error codes, see [Direct3D 12 return codes](https://learn.microsoft.com/windows/win32/direct3d12/d3d12-graphics-reference-returnvalues).    
  
## Requirements  
  
**Header:** d3d12_xs.h  
  
**Library:** d3d12_xs.lib  
**Supported Platforms**: Xbox Series consoles  
  
## See also  
[IDXGIAdapter1](../gc\reference\graphics\d3d12_xs\interfaces\IDXGIAdapter1/idxgiadapter1.md)

  
  

