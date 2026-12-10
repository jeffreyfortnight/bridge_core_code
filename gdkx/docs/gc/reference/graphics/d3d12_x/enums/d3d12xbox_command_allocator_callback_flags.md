---
author: sdgmiller
title: "D3D12XBOX_COMMAND_ALLOCATOR_CALLBACK_FLAGS (Xbox One family)"
description: "Flags used in conjunction with the Xbox extension to override default Command Allocator functionality."
kindex: D3D12XBOX_COMMAND_ALLOCATOR_CALLBACK_FLAGS
ms.author: Jackell
ms.topic: reference
edited: 00/00/0000
ms.date: '08/01/2022'
permissioned-type: secret
---

# D3D12XBOX_COMMAND_ALLOCATOR_CALLBACK_FLAGS (Xbox One family)  

Flags used in conjunction with the Xbox extension to override default Command Allocator functionality. See [SetAllocatorCallbackX](../interfaces/ID3D12CommandAllocator/methods/id3d12commandallocator_setallocatorcallbackx.md)

## Syntax  
  
```cpp
enum D3D12XBOX_COMMAND_ALLOCATOR_CALLBACK_FLAGS    
{  
    D3D12XBOX_COMMAND_ALLOCATOR_CALLBACK_FLAG_32BIT_ALLOCATION_REQUIRED = 1,  
}  
```  
  
## Constants  
  
| Constant | Description |
| --- | --- |
| D3D12XBOX_COMMAND_ALLOCATOR_CALLBACK_FLAG_32BIT_ALLOCATION_REQUIRED | When the allocate callback is called with this flag the user must provide an allocation that is in the low 4GB address range i.e. a 32-bit address  |  
  
## Requirements  
  
**Header:** d3d12_x.h or d3d12_xs.h  
**Supported Platforms**: Xbox One family and Xbox Series X&#124;S  
  
## See also  
[d3d12_x](../gc\reference\graphics\d3d12_x/d3d12_x_members.md)  

  
  

