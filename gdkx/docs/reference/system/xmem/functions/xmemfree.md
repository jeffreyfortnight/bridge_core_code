---
author: M-Stahl
title: "XMemFree"
description: "Defines the memory deallocation routine."
kindex: XMemFree
ms.author: dannych
ms.topic: reference
edited: 00/00/0000
quality: good
ms.date: '08/01/2022'
permissioned-type: private
---

# XMemFree  

Application-defined memory deallocation callback function that replaces the default memory deallocator.  

## Syntax  
  
```cpp
VOID XMemFree(  
         PVOID Address,  
         ULONGLONG Attributes  
)  
```  
  
### Parameters  
  
*Address* &nbsp;&nbsp;\_In\_  
Type: PVOID  

  
Address of the memory to be freed.  


*Attributes* &nbsp;&nbsp;\_In\_  
Type: ULONGLONG  

  
Attributes of the allocation. Refer to [XALLOC_ATTRIBUTES](../structs/xalloc_attributes.md) for details.  


  
### Return value
Type: VOID
  
  
## Remarks
  
For information on the syntax of the memory allocation routines, see [XMEMALLOC_ROUTINE](./xmemalloc.md).  

> [!NOTE]
> Source code for the default implementation of **XMemAlloc** and **XMemFree** is installed as part of the Microsoft Game Development Kit (GDK). See `\GXDK\gameKit\Source\amd64\heap.c`.  
  
> [!NOTE]
> If you implement your own **XMemFree** function, it is critically important that you don't make call into the Direct3D 12 driver from it. This is because normal operation of the driver can lead to invocation of **XMemFree** with no protection against recursion. The requirement extends to not performing final Release operations on Direct3D 12 objects as that can lead to implicit driver calls. 

It's important that the *Attributes* parameter's value matches that which was passed in with the original call to [XMemAlloc](./xmemalloc.md). Whether this value is cached by your code, or synthesized as necessary is up to your implementation.  
  
Consider a scenario where your underlying allocator allocates contiguous 16-byte blocks aligned on a 16-byte boundary, but you ask for a 64-byte aligned block of 128 bytes—similar, in fact, to the CRT heap if the small-object allocator is turned off.  
  
To service this request, the allocator may in fact allocate more than 128-bytes, so that it can align the address for you. When doing so, it might store the length of the block and the actual start address of the unaligned block in the 16-byte block before the address it gives you back. The only way to determine correctly whether this was the case is to have the full information from the *Attributes* parameter to identify which allocator was used, and to correctly follow the chain back to the actual start of the allocated block.  
  
Not matching *Attributes* could lead to corruption, memory leaks, or otherwise bad behavior.  

  
## Requirements  
  
**Header:** xmem.h
  
**Library:** xmem.lib
  
**Supported platforms:** Xbox One family consoles and Xbox Series consoles  
  
## See also  
[XMem reference](../reference\system\xmem/xmem_members.md)  
[XMEMALLOC_ROUTINE](./xmemalloc.md)  
[XALLOC_ATTRIBUTES](../structs/xalloc_attributes.md)  
[XMemAlloc](./xmemalloc.md)  
[XMemFreeDefault](./xmemfreedefault.md)  


