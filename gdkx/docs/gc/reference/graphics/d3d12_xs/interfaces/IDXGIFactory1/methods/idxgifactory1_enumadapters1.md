---
author: sdgmiller
title: "EnumAdapters1 (Xbox Series consoles)"
description: "Enumerates both adapters with or without outputs."
kindex: IDXGIFactory1::EnumAdapters1
ms.author: xgdev
ms.topic: reference
edited: 00/00/0000
ms.date: '08/01/2022'
permissioned-type: secret
---

# IDXGIFactory1::EnumAdapters1 (Xbox Series consoles)  
  
Enumerates both adapters with or without outputs.  
  
## Syntax  
  
```cpp
HRESULT EnumAdapters1(  
         UINT Adapter,  
         IDXGIAdapter1** ppAdapter  
)  
```  
  
### Parameters  
  
*Adapter* &nbsp;&nbsp;\_In\_  
Type: UINT  
  
The index of the adapter to enumerate.  
  
*ppAdapter* &nbsp;&nbsp;\_Out\_  
Type: [IDXGIAdapter1](../../IDXGIAdapter1/idxgiadapter1.md)\*\*  
  
The address of a pointer to an [IDXGIAdapter](../../IDXGIAdapter1/idxgiadapter1.md) interface at the position specified by the *Adapter* parameter. This parameter must not be **NULL**.   
  
### Return value  
Type: HRESULT
  
Returns S_OK if successful; otherwise, returns an error code. For a list of error codes, see [Direct3D 12 return codes](https://learn.microsoft.com/windows/win32/direct3d12/d3d12-graphics-reference-returnvalues).    
  
## Requirements  
  
**Header:** d3d12_xs.h  
  
**Library:** d3d12_xs.lib  
**Supported Platforms**: Xbox Series consoles  
  
## See also  
[IDXGIFactory1](./idxgifactory1_enumadapters1.md)

  
  

