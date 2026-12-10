---
author: M-Stahl
title: "XMEMFREE_ROUTINE callback"
description: "Defines the syntax of the memory de-allocation routines, XMemFree and `XMemFreeDefault`."
kindex: XMEMFREE_ROUTINE callback
ms.author: dannych
ms.topic: reference
edited: 05/15/2020
ms.date: '08/01/2022'
permissioned-type: private
---

# XMEMFREE_ROUTINE callback
  
Defines the syntax of the memory de-allocation routines, [XMemFree](./xmemfreedefault.md) and `XMemFreeDefault`.  
  
<a id="syntaxSection"></a>
  
## Syntax
  
```cpp
VOID XMEMFREE_ROUTINE(  
         PVOID Address,  
         ULONGLONG Attributes  
)  
```  
  
<a id="parametersSection"></a>
  
### Parameters
  
*Address* &nbsp;&nbsp;\_In\_  
Type: PVOID  
  
The address of the memory to be freed.  
  
*Attributes* &nbsp;&nbsp;\_In\_  
Type: ULONGLONG  
  
The attributes of the memory allocation. For more information, see [XALLOC_ATTRIBUTES](../structs/xalloc_attributes.md).  
  
<a id="retvalSection"></a>
  
### Return value
  
Type: VOID  
  
None.  
  
<a id="remarksSection"></a>
  
## Remarks
  
This function definition is used in the [XMEM_ALLOCATION_HOOKS](../structs/xmem_allocation_hooks.md) structure to define the [XMemFree](./xmemfreedefault.md) and `XMemFreeDefault` functions. Similarly, the [XMEMALLOC_ROUTINE](./xmemalloc.md) function definition is used to define the [XMemAlloc](./xmemalloc.md) and `XMemAllocDefault` functions.  
  
> [!NOTE]
> Source code for the default implementation of `XMemFree` is installed as part of the Microsoft Game Development Kit (GDK). For more information, see the `XMemFreeDefault` function in `\GXDK\gameKit\Source\amd64\heap.c`.  
  
<a id="requirementsSection"></a>
  
## Requirements
  
**Header:** xmem.h  
  
**Library:** xmem.lib  
  
**Supported platforms:** Xbox One family consoles and Xbox Series consoles  
  
<a id="seealsoSection"></a>
  
## See also
  
[Diagnostics and memory tracking](../features\console\memory/system-memory-diagnostics.md)  
[XMem](../reference\system\xmem/xmem_members.md)  
[XMemFreeDefault](./xmemfreedefault.md)  

  


