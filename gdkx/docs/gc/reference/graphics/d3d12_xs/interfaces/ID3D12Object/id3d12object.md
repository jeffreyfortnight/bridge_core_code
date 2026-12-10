---
author: sdgmiller
title: "ID3D12Object (Xbox Series consoles)"
description: "An interface from which ID3D12Device and ID3D12DeviceChild inherit from. It provides methods to associate private data and annotate object names."
kindex: ID3D12Object
ms.author: xgdev
ms.topic: reference
edited: 00/00/0000
ms.date: '08/01/2022'
permissioned-type: secret
---

# ID3D12Object (Xbox Series consoles)  

An interface from which ID3D12Device and ID3D12DeviceChild inherit from. It provides methods to associate private data and annotate object names.

## Syntax  
  
```cpp  
class ID3D12Object : public IGraphicsUnknown  
```  
  
  
## Methods  
  
| Method | Description |  
| --- | --- |  
| [GetNameX](./methods/id3d12object_getnamex.md) | Returns the name of this object, if any, that was provided earlier to ID3D12Object::SetName. |  
  
  
  
## Requirements  
  
**Header:** d3d12_xs.h  
**Supported Platforms**: Xbox Series consoles  
  
## See also  
[d3d12_xs](../gc\reference\graphics\d3d12_xs/d3d12_xs_members.md)  

  
  
  


