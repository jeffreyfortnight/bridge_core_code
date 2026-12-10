---
author: sdgmiller
title: "CloseBundleX (Xbox One family)"
description: "Closes a bundle command list while writing the recorded commands to the specified allocation."
kindex:
- ID3D12GraphicsCommandList::CloseBundleX
- CloseBundleX
ms.author: mattbron
ms.topic: reference
edited: 07/18/2019
quality: good
ms.date: '08/01/2022'
permissioned-type: secret
---

# ID3D12GraphicsCommandList::CloseBundleX (Xbox One family)  

Closes a bundle command list while writing the recorded commands to the specified allocation.  

## Syntax  
  
```cpp
UINT CloseBundleX(  
         void** ppBundleBufferAddress,  
         UINT BundleBufferMaxSize  
)  
```  
  
### Parameters  
  
*ppBundleBufferAddress* &nbsp;&nbsp;\_Inout\_  
Type: void**  
  
Pointer to the address of a bundle command allocator. When set to an existing bundle command allocator, the commands recorded in the bundle command list are copied specified memory location. When set to null, the required memory is allocated through the command allocator and, upon return, the address is set to the base of the allocation.  

*BundleBufferMaxSize* &nbsp;&nbsp;  
Type: UINT  
  
Maximum size of the allocation provided. The bundle command allocator size must be less than or equal to this maximum, and it may be obtained through [GetExecutionCommandSizeX](../gc\reference\graphics\d3d12_x\interfaces\id3d12graphicscommandlist/id3d12graphicscommandlist.md). If *ppBundleBufferAddress* is set to null, set the specified maximum size to zero.  
  
### Return value

Type: UINT
  
The method returns the size of the bundle command set produced by the close.  
  
## Remarks  
  
The purpose of this method is to provision bundles that can be persisted and executed independently of the command list object used in their construction. Because bundle command list objects might consume a large amount of memory relative to the command sets recorded by them, it is beneficial to maintain only the command set itself, for each bundle. Subsequently, instead of having to reset the command list, you can reset it to record additional bundles.  

Typical usage of this API follows:  

1. Obtain the bundle size by using [GetExecutionCommandSizeX](../gc\reference\graphics\d3d12_x\interfaces\id3d12graphicscommandlist/id3d12graphicscommandlist.md).
2. Allocate memory for the bundle: explicitly or indirectly, through the command allocator.
3. Close the command list by using **CloseBundleX** to commit the commands to the independent bundle allocation.
4. Reset or release the command list.
5. Execute the bundle allocation by using [ExecuteIndirectBundleX](../gc\reference\graphics\d3d12_x\interfaces\id3d12graphicscommandlist/id3d12graphicscommandlist.md).  
  
## Requirements  
  
**Header:** d3d12_x.h
  
**Library:** d3d12_x.lib
  
**Supported platforms:** Xbox One family  
  
## See also 

[ID3D12GraphicsCommandList](./id3d12graphicscommandlist_dispatchx.md)  
[CreateCommandAllocator](https://learn.microsoft.com/windows/win32/api/d3d12/nf-d3d12-id3d12device-createcommandallocator)


