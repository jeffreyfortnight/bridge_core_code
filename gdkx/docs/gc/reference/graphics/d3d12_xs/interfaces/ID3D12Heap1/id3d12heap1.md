---
author: sdgmiller
title: "ID3D12Heap1 (Xbox Series consoles)"
description: "A heap is an abstraction of contiguous memory allocation, used to manage physical memory. This interface extends ID3D12Heap."
kindex: ID3D12Heap1
ms.author: xgdev
ms.topic: reference
edited: 00/00/0000
ms.date: '08/01/2022'
permissioned-type: secret
---

# ID3D12Heap1 (Xbox Series consoles)  

A heap is an abstraction of contiguous memory allocation, used to manage physical memory. This interface extends [ID3D12Heap](https://learn.microsoft.com/windows/win32/api/d3d12/nn-d3d12-id3d12heap).

## Syntax  
  
```cpp  
class ID3D12Heap1 : public ID3D12Heap  
```  
  
## Public Methods  
  
| Name | Description |  
| --- | --- |  
| [GetGpuAddressX](./methods/id3d12heap1_getgpuaddressx.md) | Returns the base GPU virtual address of the memory allocation associated with the heap object. |  

## Requirements  
  
**Header:** d3d12_xs.h  
**Supported Platforms**: Xbox Series consoles  
  
## See also  

[d3d12_xs](../gc\reference\graphics\d3d12_xs/d3d12_xs_members.md)  


