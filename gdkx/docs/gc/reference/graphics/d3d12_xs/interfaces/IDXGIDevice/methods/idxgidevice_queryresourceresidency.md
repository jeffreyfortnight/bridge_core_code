---
author: sdgmiller
title: "QueryResourceResidency (Xbox Series consoles)"
description: "Gets the residency status of an array of resources."
kindex: IDXGIDevice::QueryResourceResidency
ms.author: xgdev
ms.topic: reference
edited: 00/00/0000
ms.date: '08/01/2022'
permissioned-type: secret
---

# IDXGIDevice::QueryResourceResidency (Xbox Series consoles)  

Gets the residency status of an array of resources.    

## Syntax  
  
```cpp
HRESULT QueryResourceResidency(  
         IGraphicsUnknown* ppResources,  
         DXGI_RESIDENCY* pResidencyStatus,  
         UINT NumResources  
)  
```  
  
### Parameters  
  
*ppResources* &nbsp;&nbsp;\_In\_reads\_(NumResources)  
Type: IGraphicsUnknown*  
  
An array of [IDXGIResource](https://learn.microsoft.com/windows/win32/api/dxgi/nn-dxgi-idxgiresource) interfaces.    
  
*pResidencyStatus* &nbsp;&nbsp;\_Out\_writes\_(NumResources)  
Type: DXGI_RESIDENCY*  
  
An array of [DXGI_RESIDENCY](https://learn.microsoft.com/windows/win32/api/dxgi/ne-dxgi-dxgi_residency) flags. Each element describes the residency status for corresponding element in the *ppResources* argument array.    
  
*NumResources* &nbsp;&nbsp;\_In\_  
Type: UINT  
  
The number of resources in the *ppResources* argument array and *pResidencyStatus* argument array.    
  
  
### Return value  
Type: HRESULT
  
Returns S_OK if successful; otherwise, returns an error code. For a list of error codes, see [Direct3D 12 return codes](https://learn.microsoft.com/windows/win32/direct3d12/d3d12-graphics-reference-returnvalues).    
  
## Requirements  
  
**Header:** d3d12_xs.h  
  
**Library:** d3d12_xs.lib  
**Supported Platforms**: Xbox Series consoles  
  
## See also  
[IDXGIDevice](./idxgidevice_getgputhreadpriority.md)

  
  

