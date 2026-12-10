---
author: sdgmiller
title: "IDXGIFactory (Xbox Series consoles)"
description: "An IDXGIFactory interface implements methods for generating DXGI objects (which handle full screen transitions)."
kindex: IDXGIFactory
ms.author: xgdev
ms.topic: reference
edited: 00/00/0000
ms.date: '08/01/2022'
permissioned-type: secret
---

# IDXGIFactory (Xbox Series consoles)  

An IDXGIFactory interface implements methods for generating DXGI objects (which handle full screen transitions).  

## Syntax  
  
```cpp  
class IDXGIFactory : public IDXGIObject  
```  
  
  
## Methods  
  
| Method | Description |  
| --- | --- |  
| [CreateSoftwareAdapter](./methods/idxgifactory_createsoftwareadapter.md) | Create an adapter interface that represents a software adapter. |  
| [EnumAdapters](./methods/idxgifactory_enumadapters.md) | Enumerates the adapters. |  
| [GetWindowAssociation](./methods/idxgifactory_getwindowassociation.md) | Get the window through which the user controls the transition to and from full screen. |  
| [MakeWindowAssociation](./methods/idxgifactory_makewindowassociation.md) | Allows DXGI to monitor an application's message queue for the **Alt+Enter** key sequence (which causes the application to switch from windowed to full screen or vice versa). |  
  
  
## Requirements  
  
**Header:** d3d12_xs.h  
**Supported Platforms**: Xbox Series consoles  
  
## See also  
[d3d12_xs](../gc\reference\graphics\d3d12_xs/d3d12_xs_members.md)  

  
  
  


