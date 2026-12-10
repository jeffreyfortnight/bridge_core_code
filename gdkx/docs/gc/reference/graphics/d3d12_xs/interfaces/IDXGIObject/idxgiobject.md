---
author: sdgmiller
title: "IDXGIObject (Xbox Series consoles)"
description: "A base interface for all DXGI objects; `IDXGIObject` supports associating caller-defined (private data) with an object and retrieval of an interface to the parent object."
kindex: IDXGIObject
ms.author: xgdev
ms.topic: reference
edited: 00/00/0000
ms.date: '08/01/2022'
permissioned-type: secret
---

# IDXGIObject (Xbox Series consoles)  
  
A base interface for all DXGI objects; `IDXGIObject` supports associating caller-defined (private data) with an object and retrieval of an interface to the parent object.  
  
## Syntax  
  
```cpp  
class IDXGIObject : public IGraphicsUnknown  
```  
  
  
## Methods  
  
| Method | Description |  
| --- | --- |  
| [GetParent](./methods/idxgiobject_getparent.md) | Gets the parent of the object. |  
| [GetPrivateData](./methods/idxgiobject_getprivatedata.md) | Get a pointer to the object's data. |  
| [SetPrivateData](./methods/idxgiobject_setprivatedata.md) | Sets application-defined data to the object and associates that data with a GUID. |  
| [SetPrivateDataInterface](./methods/idxgiobject_setprivatedatainterface.md) | Set an interface in the object's private data. |  
  
  
## Requirements  
  
**Header:** d3d12_xs.h  
**Supported Platforms**: Xbox Series consoles  
  
## See also  
[d3d12_xs](../gc\reference\graphics\d3d12_xs/d3d12_xs_members.md)  

  
  
  


