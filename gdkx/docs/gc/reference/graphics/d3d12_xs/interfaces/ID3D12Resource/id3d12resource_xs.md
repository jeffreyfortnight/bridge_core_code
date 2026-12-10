---
author: sdgmiller
title: "ID3D12Resource (Xbox Series consoles)"
description: "Encapsulates a generalized ability of the CPU and GPU to read and write to physical memory, or heaps."
kindex: ID3D12Resource
ms.author: xgdev
ms.topic: reference
edited: 00/00/0000
ms.date: '08/01/2022'
permissioned-type: secret
---

# ID3D12Resource (Xbox Series consoles)  

Encapsulates a generalized ability of the CPU and GPU to read and write to physical memory, or heaps. It contains abstractions for organizing and manipulating simple arrays of data as well as multidimensional data optimized for shader sampling.

## Syntax  
  
```cpp  
class ID3D12Resource : public ID3D12Pageable  
```  
  
  
## Methods  
  
| Method | Description |  
| --- | --- |  
| [GetValidationFlagsX](./methods/id3d12resource_getvalidationflagsx.md) | Retrieves the current set of validation flags for this resource. |  
| [SetValidationFlagsX](./methods/id3d12resource_setvalidationflagsx.md) | Sets new validation flags for this resource. |  
  
  
## Requirements  
  
**Header:** d3d12_xs.h  
**Supported Platforms**: Xbox Series consoles  
  
## See also  
[d3d12_xs](../gc\reference\graphics\d3d12_xs/d3d12_xs_members.md)  

  
  
  


