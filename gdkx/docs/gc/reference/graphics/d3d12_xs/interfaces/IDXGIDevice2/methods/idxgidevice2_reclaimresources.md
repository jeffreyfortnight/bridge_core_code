---
author: sdgmiller
title: "ReclaimResources (Xbox Series consoles)"
description: "Restores access to resources that were previously offered by calling IDXGIDevice2::OfferResources."
kindex: IDXGIDevice2::ReclaimResources
ms.author: xgdev
ms.topic: reference
edited: 00/00/0000
ms.date: '08/01/2022'
permissioned-type: secret
---

# IDXGIDevice2::ReclaimResources (Xbox Series consoles)  

Restores access to resources that were previously offered by calling [IDXGIDevice2::OfferResources](./idxgidevice2_offerresources.md).    

## Syntax  
  
```cpp
HRESULT ReclaimResources(  
         UINT NumResources,  
         IDXGIResource* ppResources,  
         BOOL* pDiscarded  
)  
```  
  
### Parameters  
  
*NumResources* &nbsp;&nbsp;\_In\_  
Type: UINT  
  
The number of resources in the *ppResources* argument and *pDiscarded* argument arrays.    
  
*ppResources* &nbsp;&nbsp;\_In\_reads\_(NumResources)  
Type: IDXGIResource*  
  
An array of pointers to [IDXGIResource](https://learn.microsoft.com/windows/win32/api/dxgi/nn-dxgi-idxgiresource) interfaces for the resources to reclaim.    
  
*pDiscarded* &nbsp;&nbsp;\_Out\_writes\_all\_opt\_(NumResources)  
Type: BOOL*  
  
A pointer to an array that receives Boolean values. Each value in the array corresponds to a resource at the same index that the *ppResources* parameter specifies. The runtime sets each Boolean value to TRUE if the corresponding resource's content was discarded and is now undefined, or to FALSE if the corresponding resource's old content is still intact. The caller can pass in **NULL**, if the caller intends to fill the resources with new content regardless of whether the old content was discarded.    
  
  
### Return value  
Type: HRESULT
  
Returns S_OK if successful; otherwise, returns an error code. For a list of error codes, see [Direct3D 12 return codes](https://learn.microsoft.com/windows/win32/direct3d12/d3d12-graphics-reference-returnvalues).    
  
## Requirements  
  
**Header:** d3d12_xs.h  
  
**Library:** d3d12_xs.lib  
**Supported Platforms**: Xbox Series consoles  
  
## See also  
[IDXGIDevice2](./idxgidevice2_reclaimresources.md)

  
  

