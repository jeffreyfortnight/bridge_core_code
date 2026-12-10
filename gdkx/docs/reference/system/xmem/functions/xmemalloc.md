---
author: M-Stahl
title: "XMemAlloc"
description: "Represents an application-defined memory allocation callback function that replaces the default memory allocator."
kindex: XMemAlloc
ms.author: dannych
ms.topic: reference
edited: 05/15/2020
ms.date: '08/01/2022'
permissioned-type: private
---

# XMemAlloc
  
Represents an application-defined memory allocation callback function that replaces the default memory allocator.  
  
<a id="syntaxSection"></a>
  
## Syntax  
  
```cpp
PVOID XMemAlloc(  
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
  
You can implement this function to provide application-specific memory allocation. The definition of this function must match the definition of the [XMEMALLOC_ROUTINE](./xmemalloc.md) function. Similarly, you can also implement the [XMemFree](./xmemfreedefault.md) function, matching the definition of the [XMEMFREE_ROUTINE](./xmemfree.md) function, to provide application-specific memory de-allocation.  
  
Once implemented, you can then use the [XMemSetAllocationHooks](./xmemsetallocationhooks.md) function to replace the default memory allocation and de-allocation functions with your own application-specific `XMemAlloc` and `XMemFree` functions. For more information about `XMemAlloc`, see [Graphics memory overview for the GDK](../features\graphics/graphics-memory-overview.md).  

> [!NOTE]
> Source code for the default implementation of **XMemAlloc** is installed as part of the Microsoft Game Development Kit (GDK). For more information, see the `XMemAllocDefault` function in `\GXDK\gameKit\Source\amd64\heap.c`.  
  
> [!NOTE]
> If you implement your own **XMemAlloc** function, it is critically important that you don't make call into the Direct3D 12 driver from it. This is because normal operation of the driver can lead to invocation of **XMemAlloc** with no protection against recursion. The requirement extends to not performing final Release operations on Direct3D 12 objects as that can lead to implicit driver calls. 

<a id="requirementsSection"></a>
  
## Requirements
  
**Header:** xmem.h  
  
**Library:** xmem.lib  
  
**Supported platforms:** Xbox One family consoles and Xbox Series consoles  
  
<a id="seealsoSection"></a>
  

## Conceptual documentation

- [What is the Microsoft Game Development Kit?](../gdk-dev\intro/introduction.md)

## See also
  
[Diagnostics and memory tracking](../features\console\memory/system-memory-diagnostics.md)  
[XMem](../reference\system\xmem/xmem_members.md)  
[XMemAllocDefault](./xmemalloc.md)  


