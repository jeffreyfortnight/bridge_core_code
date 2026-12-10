---
author: sdgmiller
title: "IDXGIAdapter (Xbox Series consoles)"
description: "The IDXGIAdapter interface represents a display subsystem (including one or more GPUs, DACs and video memory)."
kindex: IDXGIAdapter
ms.author: xgdev
ms.topic: reference
edited: 00/00/0000
ms.date: '08/01/2022'
permissioned-type: secret
---

# IDXGIAdapter (Xbox Series consoles)  

The IDXGIAdapter interface represents a display subsystem (including one or more GPUs, DACs and video memory).  

## Syntax  
  
```cpp  
class IDXGIAdapter : public IDXGIObject  
```  
  
  
## Methods  
  
| Method | Description |  
| --- | --- |  
| [CheckInterfaceSupport](./methods/idxgiadapter_checkinterfacesupport.md) | Checks whether the system supports a device interface for a graphics component. |  
| [EnumOutputs](./methods/idxgiadapter_enumoutputs.md) | Enumerate adapter (video card) outputs. |  
| [IDXGIAdapter::GetDesc](./methods/idxgiadapter_getdesc.md) | Gets a DXGI description of an adapter. |  
  
  

## Requirements  
  
**Header:** d3d12_xs.h  
**Supported Platforms**: Xbox Series consoles  
  
## See also  
[d3d12_xs](../gc\reference\graphics\d3d12_xs/d3d12_xs_members.md)  


