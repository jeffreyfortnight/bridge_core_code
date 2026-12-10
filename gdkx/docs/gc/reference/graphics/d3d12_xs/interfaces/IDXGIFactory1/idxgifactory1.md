---
author: sdgmiller
title: "IDXGIFactory1 (Xbox Series consoles)"
description: "An IDXGIFactory interface implements methods for generating DXGI objects (which handle full screen transitions)."
kindex: IDXGIFactory1
ms.author: xgdev
ms.topic: reference
edited: 00/00/0000
ms.date: '08/01/2022'
permissioned-type: secret
---

# IDXGIFactory1 (Xbox Series consoles)  

An IDXGIFactory interface implements methods for generating DXGI objects (which handle full screen transitions).  

## Syntax  
  
```cpp  
class IDXGIFactory1 : public IDXGIFactory  
```  
  
  
## Methods  
  
| Method | Description |  
| --- | --- |  
| [EnumAdapters1](./methods/idxgifactory1_enumadapters1.md) | Enumerates both adapters with or without outputs. |  
| [IsCurrent](./methods/idxgifactory1_iscurrent.md) | Informs an application of the possible need to re-enumerate adapters. |  
  
  
## Requirements  
  
**Header:** d3d12_xs.h  
**Supported Platforms**: Xbox Series consoles  
  
## See also  
[d3d12_xs](../gc\reference\graphics\d3d12_xs/d3d12_xs_members.md)  

  
  
  


