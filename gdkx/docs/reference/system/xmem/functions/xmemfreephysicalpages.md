---
author: M-Stahl
title: "XMemFreePhysicalPages"
description: "Releases pages allocated with XMemAllocatePhysicalPages back to the memory manager."
kindex: XMemFreePhysicalPages
ms.author: dannych
ms.topic: reference
edited: 06/04/2020
ms.date: '08/01/2022'
permissioned-type: private
---

# XMemFreePhysicalPages
  
Releases pages allocated with [XMemAllocatePhysicalPages](./xmemalloc.md) back to the memory manager.  
  
<a id="syntaxSection"></a>
  
## Syntax
  
```cpp
BOOL XMemFreePhysicalPages(  
         ULONG_PTR NumberOfPages,  
         PULONG_PTR PageArray  
)  
```  
  
<a id="parametersSection"></a>
  
### Parameters
  
*NumberOfPages* &nbsp;&nbsp;\_In\_  
Type: ULONG_PTR  
  
The number of physical memory pages to free.  
  
*PageArray* &nbsp;&nbsp;\_In\_reads\_(NumberOfPages)  
Type: PULONG_PTR  
  
A pointer to an array of page frame numbers for the allocated memory to be freed.  
  
<a id="retvalSection"></a>
  
### Return value
  
Type: BOOL  
  
If the function frees the number of pages specified in *NumberOfPages*, the return value is `TRUE`; otherwise, the function returns `FALSE`, and *NumberOfPages* is set to the number of pages that were actually released. To get extended error information, call <a href="https://msdn.microsoft.com/library/windows/desktop/ms679360(v=vs.85).aspx">GetLastError</a>.  
  
<a id="remarksSection"></a>
  
## Remarks
  
Use this function to free physical pages previously allocated by calling the [XMemAllocatePhysicalPages](./xmemalloc.md) function. Fewer pages than requested in `NumberOfPages` may be freed. If the function returns `FALSE`, check the value returned in `NumberOfPages` to see how many pages were actually freed. For more information about working with physical pages, see [Working with the Microsoft GDK Game OS memory manager](../features\console\memory/system-memory-working.md).
  
<a id="requirementsSection"></a>
  
## Requirements
  
**Header:** xmem.h  
  
**Library:** xmem.lib  
  
**Supported platforms:** Xbox One family consoles and Xbox Series consoles  
  
<a id="seealsoSection"></a>
  
## See also  
  
[XMemAllocatePhysicalPages](./xmemalloc.md)  
[XMem](../reference\system\xmem/xmem_members.md)  
  


