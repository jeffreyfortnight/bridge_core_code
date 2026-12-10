---
author: sdgmiller
title: "ID3D12StateObject (Xbox Series consoles)"
description: "Represents a variable amount of configuration state, including shaders, that an application manages as a single unit and which is given to a driver atomically to process, such as compile or optimize."
kindex: ID3D12StateObject
ms.author: xgdev
ms.topic: reference
edited: 00/00/0000
ms.date: '08/01/2022'
permissioned-type: secret
---

# ID3D12StateObject (Xbox Series consoles)  

Represents a variable amount of configuration state, including shaders, that an application manages as a single unit and which is given to a driver atomically to process, such as compile or optimize. Create a state object by calling ID3D12Device5::CreateStateObject.

## Syntax  
  
```cpp  
class ID3D12StateObject : public ID3D12Pageable  
```  
  
  
## Methods  
  
| Method | Description |  
| --- | --- |  
| [GetPipelineStateX](./methods/id3d12stateobject_getpipelinestatex.md) | Retrieves the parent state object. |  
  
  

## Requirements  
  
**Header:** d3d12_xs.h  
**Supported Platforms**: Xbox Series consoles  
  
## See also  
[d3d12_xs](../gc\reference\graphics\d3d12_xs/d3d12_xs_members.md)  

  
  
  


