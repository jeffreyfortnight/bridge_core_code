---
author: sdgmiller
title: "ID3D12Resource (Interface contents) (Xbox One family)"
description: "Encapsulates a generalized ability of the CPU and GPU to read and write to physical memory or to heaps. Contains abstractions for organizing and manipulating simple arrays of data as well as multidimensional data optimized for shader sampling."
kindex: ID3D12Resource
ms.author: mattbron
ms.topic: conceptual
edited: 07/11/2019
ms.date: '08/01/2022'
permissioned-type: secret
---

# ID3D12Resource (Xbox One family)  

Encapsulates a generalized ability of the CPU and GPU to read and write to physical memory or to heaps. Contains abstractions for organizing and manipulating simple arrays of data as well as multidimensional data optimized for shader sampling.

## Syntax  
  
```cpp  
class ID3D12Resource : public ID3D12Pageable  
```  
  
  
## Methods  
  
| Method | Description |  
| --- | --- |  
| [GetPlacementDescX](./methods/id3d12resource_getplacementdescx.md) | Gets the placement description for this resource, as a D3D12_RESOURCE_DESC structure. |  
  

## Remarks  
  
On Xbox One, this interface contains the [ID3D12Resource](https://learn.microsoft.com/windows/win32/api/d3d12/nn-d3d12-id3d12resource) methods in the Direct3D 12 Reference and the Xbox One extension methods documented here.  
  
## Requirements  
  
**Header:** d3d12_x.h
  
**Supported platforms:** Xbox One family  
  
## See also

[d3d12_x](../gc\reference\graphics\d3d12_x/d3d12_x_members.md)


