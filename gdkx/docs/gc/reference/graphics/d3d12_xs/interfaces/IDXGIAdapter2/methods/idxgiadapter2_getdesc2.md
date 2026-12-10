---
author: sdgmiller
title: "GetDesc2 (Xbox Series consoles)"
description: "Gets a DXGI 1.2 description of an adapter."
kindex: IDXGIAdapter2::GetDesc2
ms.author: xgdev
ms.topic: reference
edited: 00/00/0000
ms.date: '08/01/2022'
permissioned-type: secret
---

# IDXGIAdapter2::GetDesc2 (Xbox Series consoles)  

Gets a Microsoft DirectX Graphics Infrastructure (DXGI) 1.2 description of an adapter.    

## Syntax  
  
```cpp
HRESULT GetDesc2(  
         DXGI_ADAPTER_DESC2* pDesc  
)  
```  
  
### Parameters  
  
*pDesc* &nbsp;&nbsp;\_Out\_  
Type: [DXGI_ADAPTER_DESC2*](../../../structs/dxgi_adapter_desc2.md)  
  
A pointer to a [DXGI_ADAPTER_DESC2](../../../structs/dxgi_adapter_desc2.md) structure that describes the adapter.    
  
  
### Return value  
Type: HRESULT
  
Returns S_OK if successful; otherwise, returns an error code. For a list of error codes, see [Direct3D 12 return codes](https://learn.microsoft.com/windows/win32/direct3d12/d3d12-graphics-reference-returnvalues).    
  
## Requirements  
  
**Header:** d3d12_xs.h  
  
**Library:** d3d12_xs.lib  
**Supported Platforms**: Xbox Series consoles  
  
## See also  
[IDXGIAdapter2](./idxgiadapter2_getdesc2.md)

  
  

