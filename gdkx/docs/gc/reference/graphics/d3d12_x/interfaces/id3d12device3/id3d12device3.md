---
author: sdgmiller
title: "ID3D12Device3 (Xbox One family)"
description: "Represents a virtual adapter. This interface extends ID3D12Device2 to create pipeline state objects from pipeline state stream descriptions."
kindex: ID3D12Device3
ms.author: mattbron
ms.topic: reference
edited: 07/13/2019
ms.date: '08/01/2022'
permissioned-type: secret
---

# ID3D12Device3 (Xbox One family)  

Represents a virtual adapter. This interface extends **ID3D12Device2** to create pipeline state objects from pipeline state stream descriptions.   

## Syntax  
  
```cpp  
class ID3D12Device3 : public ID3D12Device2  
```  
  
## Remarks  
  
On Xbox One, the **ID3D12Device3** currently supports **ID3D12Device2** functionality only. That is, the member functions **OpenExistingHeapFromAddress** and **OpenExistingHeapFromFileMapping** are defined but not supported on Xbox One and are reserved for future use; in addition, the PC-specific member function **EnqueueMakeResident** is not currently defined for Xbox One.

On Xbox One, the ID3D12Device3 interface indirectly derives from a version of [ID3D12Device](../id3d12device/id3d12device.md) that supports Xbox-specific functionality.

  
  
## Requirements  
  
**Header:** d3d12_x.h
  
**Supported platforms:** Xbox One family  
  
## See also  
[d3d12_x](../gc\reference\graphics\d3d12_x/d3d12_x_members.md)
  
  
  


