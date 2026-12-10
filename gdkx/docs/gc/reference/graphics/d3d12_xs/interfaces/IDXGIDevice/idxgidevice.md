---
author: sdgmiller
title: "IDXGIDevice (Xbox Series consoles)"
description: "An IDXGIDevice interface implements a derived class for DXGI objects that produce image data."
kindex: IDXGIDevice
ms.author: xgdev
ms.topic: reference
edited: 00/00/0000
ms.date: '08/01/2022'
permissioned-type: secret
---

# IDXGIDevice (Xbox Series consoles)  

An IDXGIDevice interface implements a derived class for DXGI objects that produce image data.  

## Syntax  
  
```cpp  
class IDXGIDevice : public IDXGIObject  
```  
  
  
## Methods  
  
| Method | Description |  
| --- | --- |  
| [CreateSurface](./methods/idxgidevice_createsurface.md) | Returns a surface. |  
| [GetAdapter](./methods/idxgidevice_getadapter.md) | Returns the adapter for the specified device. |  
| [GetGPUThreadPriority](./methods/idxgidevice_getgputhreadpriority.md) | Gets the GPU thread priority. |  
| [QueryResourceResidency](./methods/idxgidevice_queryresourceresidency.md) | Gets the residency status of an array of resources. |  
| [SetGPUThreadPriority](./methods/idxgidevice_setgputhreadpriority.md) | Sets the GPU thread priority. |  
  
  
  
## Requirements  
  
**Header:** d3d12_xs.h  
**Supported Platforms**: Xbox Series consoles  
  
## See also  
[d3d12_xs](../gc\reference\graphics\d3d12_xs/d3d12_xs_members.md)  

  
  
  


