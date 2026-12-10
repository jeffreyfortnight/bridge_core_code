---
author: sdgmiller
title: "OfferResources (Xbox Series consoles)"
description: "Allows the operating system to free the video memory of resources by discarding their content."
kindex: IDXGIDevice2::OfferResources
ms.author: xgdev
ms.topic: reference
edited: 00/00/0000
ms.date: '08/01/2022'
permissioned-type: secret
---

# IDXGIDevice2::OfferResources (Xbox Series consoles)  

Allows the operating system to free the video memory of resources by discarding their content.    

## Syntax  
  
```cpp
HRESULT OfferResources(  
         UINT NumResources,  
         IDXGIResource* ppResources,  
         DXGI_OFFER_RESOURCE_PRIORITY Priority  
)  
```  
  
### Parameters  
  
*NumResources* &nbsp;&nbsp;\_In\_  
Type: UINT  
  
The number of resources in the *ppResources* argument array.    
  
*ppResources* &nbsp;&nbsp;\_In\_reads\_(NumResources)  
Type: IDXGIResource*  
  
An array of pointers to *IDXGIResource* interfaces for the resources to offer.    
  
*Priority* &nbsp;&nbsp;\_In\_  
Type: DXGI_OFFER_RESOURCE_PRIORITY  
  
A [DXGI_OFFER_RESOURCE_PRIORITY](https://learn.microsoft.com/windows/win32/api/dxgi1_2/ne-dxgi1_2-dxgi_offer_resource_priority)-typed value that indicates how valuable data is.    
  
  
### Return value  
Type: HRESULT
  
Returns S_OK if successful; otherwise, returns an error code. For a list of error codes, see [Direct3D 12 return codes](https://learn.microsoft.com/windows/win32/direct3d12/d3d12-graphics-reference-returnvalues).    
  
## Requirements  
  
**Header:** d3d12_xs.h  
  
**Library:** d3d12_xs.lib  
**Supported Platforms**: Xbox Series consoles  
  
## See also  
[IDXGIDevice2](./idxgidevice2_reclaimresources.md)

  
  

