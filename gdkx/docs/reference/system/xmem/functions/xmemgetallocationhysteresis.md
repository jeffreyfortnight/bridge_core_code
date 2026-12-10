---
author: M-Stahl
title: "XMemGetAllocationHysteresis"
description: "Gets the hysteresis amount for a given heap, rounded up to an internal allocation boundary."
kindex: XMemGetAllocationHysteresis
ms.author: dannych
ms.topic: reference
edited: 06/04/2020
ms.date: '08/01/2022'
permissioned-type: private
---

# XMemGetAllocationHysteresis
  
Gets the hysteresis amount for a given heap, rounded up to an internal allocation boundary.  
  
<a id="syntaxSection"></a>
  
## Syntax
  
```cpp
SIZE_T XMemGetAllocationHysteresis(  
         DWORD MemType,  
         BOOL LargeHeap  
)  
```  
  
<a id="parametersSection"></a>
  
### Parameters
  
*MemType* &nbsp;&nbsp;\_In\_  
Type: DWORD  
  
The **XALLOC_MEMTYPE_GRAPHICS** constant that describes the heap. For more information, see [XALLOC_ATTRIBUTES](../structs/xalloc_attributes.md).  
  
*LargeHeap* &nbsp;&nbsp;\_In\_  
Type: BOOL  
  
Indicates whether the heap is "large". If set to true, the heap is considered "large"; otherwise, the heap is considered "small". "Large" heaps are used to satisfy allocations that are 4 KB to 128 KB, or whose alignment is specified as 4 KB or higher; and "small" heaps are used to satisfy allocations that are smaller than 4 KB and whose alignment is specified as less than 4 KB.  
  
<a id="retvalSection"></a>
  
### Return value
  
Type: SIZE_T  
  
The amount of hysteresis, in bytes. The heap implementation may round up the specified hysteresis amount to an internal allocation boundary.  
  
<a id="remarksSection"></a>
  
## Remarks
  
This function gets the *hysteresis amount*, the minimum amount of free memory that will be retained by the heap before additional free memory is returned to the operating system, for a given heap. The hystersis amount returned by this function is rounded up to an internal allocation boundary. Currently, the internal allocation boundary is set to 2 MB.  
  
To set the hysteresis amount for a given heap, use [XMemSetAllocationHysteresis](./xmemsetallocationhysteresis.md).  
  
<a id="requirementsSection"></a>
  
## Requirements
  
**Header:** xmem.h  
  
**Library:** xmem.lib  
  
**Supported platforms:** Xbox One family consoles and Xbox Series consoles  
  
<a id="seealsoSection"></a>
  
## See also
  
[XALLOC_ATTRIBUTES](../structs/xalloc_attributes.md)  
[XMem](../reference\system\xmem/xmem_members.md)  
  


