---
author: sdgmiller
title: "SetAllocatorCallbackX (Xbox One family)"
description: "Sets an allocation callback function for the command allocator."
kindex: ID3D12CommandAllocator::SetAllocatorCallbackX
ms.author: mattbron
ms.topic: reference
edited: '08/06/2019'
quality: good
ms.date: '08/01/2022'
permissioned-type: secret
---

# SetAllocatorCallbackX (Xbox One family)  

Sets an allocation callback function for the command allocator.  

## Syntax  
  
```cpp
void SetAllocatorCallbackX(  
         D3D12XBOX_COMMAND_ALLOCATOR_CALLBACK pCallback,  
         UINT64 Context  
)  
```  
  
### Parameters  
  
*pCallback* &nbsp;&nbsp;\_In\_  
Type: D3D12XBOX_COMMAND_ALLOCATOR_CALLBACK  
  
A pointer to a **D3D12XBOX_COMMAND_ALLOCATOR_CALLBACK** definition. Note that D3D12XBOX_COMMAND_ALLOCATOR_CALLBACK is defined as:
  
```cpp
typedef void* (*D3D12XBOX_COMMAND_ALLOCATOR_CALLBACK)(
        ID3D12CommandAllocator* pCommandAllocator,
        ID3D12CommandList* pCommandList,
        UINT XMemAllocType,
        SIZE_T SizeInBytes,
        UINT AlignmentInBytes,
        UINT Flags,
        UINT64 Context); 
```

*Context* &nbsp;&nbsp;\_In\_  
Type: UINT64  
  
A user defined value that is passed to callback.
  
### Return value

Type: void
  
## Remarks  
  
You can create a user-defined callback function for a command allocator that handles all memory allocations that are executed by the allocator. When a callback is set, it is the responsibility of the callback to satisfy memory allocation requests according to the given size, alignment, and [XALLOC_ATTRIBUTES](https://learn.microsoft.com/gaming/gdk/_content/gc/reference/system/xmem/structs/xalloc_attributes) memory type, and return the allocations to the runtime. The callback must track these allocations and explicitly deallocate them when they are no longer in use.

For more information about command lists and command allocators, see [Creating and Recording Command Lists and Bundles](https://learn.microsoft.com/windows/win32/direct3d12/recording-command-lists-and-bundles#creating-command-lists).

> **Note:**    
> You must not deallocate memory before a call to [Reset](https://learn.microsoft.com/windows/desktop/api/d3d12/nf-d3d12-id3d12commandallocator-reset) on the command allocator.

## Requirements  
  
**Header:** d3d12_x.h
  
**Library:** d3d12_x.lib
  
**Supported platforms:** Xbox One family  
  
## See also

[ID3D12CommandAllocator](../gc\reference\graphics\d3d12_x\interfaces\ID3D12CommandAllocator/id3d12commandallocator.md)  
[CreateCommandAllocator](https://learn.microsoft.com/windows/win32/api/d3d12/nf-d3d12-id3d12device-createcommandallocator)
  

