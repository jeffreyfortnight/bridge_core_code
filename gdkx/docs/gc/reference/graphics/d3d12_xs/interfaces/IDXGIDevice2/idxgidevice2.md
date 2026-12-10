---
author: sdgmiller
title: "IDXGIDevice2 (Xbox Series consoles)"
description: "An IDXGIDevice interface implements a derived class for DXGI objects that produce image data."
kindex: IDXGIDevice2
ms.author: xgdev
ms.topic: reference
edited: 00/00/0000
ms.date: '08/01/2022'
permissioned-type: secret
---

# IDXGIDevice2 (Xbox Series consoles)  

An IDXGIDevice interface implements a derived class for DXGI objects that produce image data.  

## Syntax  
  
```cpp  
class IDXGIDevice2 : public IDXGIDevice1  
```  
  
  
## Methods  
  
| Method | Description |  
| --- | --- |  
| [EnqueueSetEvent](./methods/idxgidevice2_enqueuesetevent.md) | Flushes any outstanding rendering commands and sets the specified event object to the signaled state after all previously submitted rendering commands complete. |  
| [OfferResources](./methods/idxgidevice2_offerresources.md) | Allows the operating system to free the video memory of resources by discarding their content. |  
| [ReclaimResources](./methods/idxgidevice2_reclaimresources.md) | Restores access to resources that were previously offered by calling IDXGIDevice2::OfferResources. |  
  
  
  
## Requirements  
  
**Header:** d3d12_xs.h  
**Supported Platforms**: Xbox Series consoles  
  
## See also  
[d3d12_xs](../gc\reference\graphics\d3d12_xs/d3d12_xs_members.md)  

  
  
  


