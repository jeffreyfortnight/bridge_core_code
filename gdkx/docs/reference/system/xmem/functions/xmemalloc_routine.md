---
author: M-Stahl
title: "XMEMALLOC_ROUTINE callback"
description: "Defines the syntax of the memory allocation routines, XMemAlloc and `XMemAllocDefault`."
kindex: XMEMALLOC_ROUTINE callback
ms.author: dannych
ms.topic: reference
edited: 05/15/2020
ms.date: '08/01/2022'
permissioned-type: private
---

# XMEMALLOC_ROUTINE callback
  
Defines the syntax of the memory allocation routines, [XMemAlloc](./xmemalloc.md) and `XMemAllocDefault`.  
  
<a id="syntaxSection"></a>
  
## Syntax
  
```cpp
PVOID XMEMALLOC_ROUTINE(  
         SIZE_T Size,  
         ULONGLONG Attributes  
)  
```  
  
<a id="parametersSection"></a>
  
### Parameters
  
*Size* &nbsp;&nbsp;\_In\_  
Type: SIZE_T  
  
The size of the memory block that is being requested, in bytes.  
  
*Attributes* &nbsp;&nbsp;\_In\_  
Type: ULONGLONG  
  
The attributes of the memory allocation. For more information, see [XALLOC_ATTRIBUTES](../structs/xalloc_attributes.md).  
  
<a id="retvalSection"></a>
  
### Return value
  
Type: PVOID
  
A pointer to the allocated memory, if successful; otherwise, `NULL`.  
  
<a id="remarksSection"></a>
  
## Remarks
  
This function definition is used in the [XMEM_ALLOCATION_HOOKS](../structs/xmem_allocation_hooks.md) structure to define the [XMemAlloc](./xmemalloc.md) and `XMemAllocDefault` functions. Similarly, the [XMEMFREE_ROUTINE](./xmemfree.md) function definition is used to define the [XMemFree](./xmemfreedefault.md) and `XMemFreeDefault` functions.  
  
> [!NOTE]
> Source code for the default implementation of `XMemAlloc` is installed as part of the Microsoft Game Development Kit (GDK). For more information, see the `XMemAllocDefault` function in `\GXDK\gameKit\Source\amd64\heap.c`.  
  
<a id="requirementsSection"></a>
  
## Requirements
  
**Header:** xmem.h  
  
**Library:** xmem.lib  
  
**Supported platforms:** Xbox One family consoles and Xbox Series consoles  
  
<a id="seealsoSection"></a>
  
## See also
  
[Diagnostics and memory tracking](../features\console\memory/system-memory-diagnostics.md)  
[XMem](../reference\system\xmem/xmem_members.md)  
[XMemAllocDefault](./xmemalloc.md)  


