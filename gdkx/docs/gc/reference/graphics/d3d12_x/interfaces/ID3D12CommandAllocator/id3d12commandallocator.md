---
author: sdgmiller
title: "ID3D12CommandAllocator (Interface contents) (Xbox One family)"
description: "Represents the allocations of storage for GPU commands."
kindex: ID3D12CommandAllocator
ms.author: mattbron
ms.topic: conceptual
edited: '08/06/2019'
ms.date: '08/01/2022'
permissioned-type: secret
---

# ID3D12CommandAllocator (Xbox One family)  

Represents the allocations of storage for GPU commands.

## Syntax  
  
```cpp  
class ID3D12CommandAllocator : public ID3D12Pageable  
```  
  
## Public methods  
  
  
## Methods  
  
| Method | Description |  
| --- | --- |  
| [SetAllocatorCallbackX](./methods/id3d12commandallocator_setallocatorcallbackx.md) | Sets an allocation callback function for the command allocator. |  


## Remarks  
  
This interface is an Xbox One extension of the [ID3D12CommandAllocator](https://learn.microsoft.com/windows/win32/api/d3d12/nn-d3d12-id3d12commandallocator) interface. In addition to the functions listed in the Direct3D 12 Reference, the interface also contains the Xbox One extension method documented here. For more info about the **ID3D12CommandAllocator** interface, see the Direct3D 12 Reference.
  
## Requirements  
  
**Header:** d3d12_x.h
  
**Supported platforms:** Xbox One family  
  
## See also

[d3d12_x](../gc\reference\graphics\d3d12_x/d3d12_x_members.md)  
[CreateCommandAllocator](https://learn.microsoft.com/windows/win32/api/d3d12/nf-d3d12-id3d12device-createcommandallocator)


