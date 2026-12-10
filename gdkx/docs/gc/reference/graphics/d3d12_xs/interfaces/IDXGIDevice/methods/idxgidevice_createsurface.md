---
author: sdgmiller
title: "CreateSurface (Xbox Series consoles)"
description: "Returns a surface."
kindex: IDXGIDevice::CreateSurface
ms.author: xgdev
ms.topic: reference
edited: 00/00/0000
ms.date: '08/01/2022'
permissioned-type: secret
---

# IDXGIDevice::CreateSurface (Xbox Series consoles)  

Returns a surface. This method is used internally and you should not call it directly in your application.   

## Syntax  
  
```cpp
HRESULT CreateSurface(  
         const DXGI_SURFACE_DESC *pDesc,  
         UINT NumSurfaces,  
         DXGI_USAGE Usage,  
         const DXGI_SHARED_RESOURCE* pSharedResource,  
         IDXGISurface** ppSurface  
)  
```  
  
### Parameters  
  
**pDesc* &nbsp;&nbsp;\_In\_  
Type: DXGI_SURFACE_DESC  
  
A pointer to a [DXGI_SURFACE_DESC](https://learn.microsoft.com/windows/win32/api/dxgi/ns-dxgi-dxgi_surface_desc) structure that describes the surface.    
  
*NumSurfaces* &nbsp;&nbsp;\_In\_  
Type: UINT  
  
The number of surfaces to create.    
  
*Usage* &nbsp;&nbsp;\_In\_  
Type: DXGI_USAGE  
  
A [DXGI_USAGE](https://learn.microsoft.com/windows/win32/direct3ddxgi/dxgi-usage) flag that specifies how the surface is expected to be used.    
  
*pSharedResource* &nbsp;&nbsp;\_In\_opt\_  
Type: DXGI_SHARED_RESOURCE*  
  
Represents a [DXGI_SHARED_RESOURCE](https://learn.microsoft.com/windows/win32/api/dxgi/ns-dxgi-dxgi_shared_resource) handle to a shared resource.
  
*ppSurface* &nbsp;&nbsp;\_Out\_  
Type: IDXGISurface**  
  
The address of an [IDXGISurface](https://learn.microsoft.com/windows/win32/api/dxgi/nn-dxgi-idxgisurface) interface pointer to the first created surface.    
  
  
### Return value  
Type: HRESULT
  
Returns S_OK if successful; otherwise, returns an error code. For a list of error codes, see [Direct3D 12 return codes](https://learn.microsoft.com/windows/win32/direct3d12/d3d12-graphics-reference-returnvalues).    
  
## Requirements  
  
**Header:** d3d12_xs.h  
  
**Library:** d3d12_xs.lib  
**Supported Platforms**: Xbox Series consoles  
  
## See also  
[IDXGIDevice](./idxgidevice_getgputhreadpriority.md)

  
  

