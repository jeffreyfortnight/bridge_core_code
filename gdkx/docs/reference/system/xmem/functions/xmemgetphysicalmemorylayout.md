---
author: M-Stahl
title: "XMemGetPhysicalMemoryLayout"
description: "Gets the physical memory layout."
kindex: XMemGetPhysicalMemoryLayout
ms.author: dannych
ms.topic: reference
edited: 00/00/0000
quality: good
ms.date: '08/01/2022'
permissioned-type: private
---

# XMemGetPhysicalMemoryLayout

Returns information about the physical memory layout of the title accessible memory on the current console.

## Syntax  
  
```cpp
BOOL XMemGetPhysicalMemoryLayout(  
     PXMEM_PHYSICAL_MEMORY_LAYOUT layout
)  
```  
  
### Parameters  
  
*layout* &nbsp;&nbsp;\_Out\_  
Type: PXMEM_PHYSICAL_MEMORY_LAYOUT  

  
Pointer to a [XMEM_PHYSICAL_MEMORY_LAYOUT](../structs/xmem_physical_memory_layout.md) structure in which information about the current console memory layout is returned.

  
### Return value
Type: BOOL
  
If the function succeeds, the return value is **TRUE**.  
  
If the function fails, the return value is **FALSE**. To get extended error information, call <a href="https://msdn.microsoft.com/library/windows/desktop/ms679360(v=vs.85).aspx">GetLastError</a>.  
  
  
## Remarks
  
XMemGetPhysicalMemoryLayout returns the lowest page number that can be returned to title code through [XMemAllocatePhysicalPages](./xmemalloc.md).  On Anaconda devices and Dante devices emulating Anaconda, while using the Advanced title memory mode, the lowest page number for GPU optimal bandwidth memory will be different (higher) than the lowest page number of title accessible memory.  Physical pages that the title has allocated can be compared to these boundaries to determine the bandwidth category of the page.

Title accessible memory is guarenteed to be physically contiguous enabling application code to determine the upper bound page number as well.

> [!NOTE]
> The values returned from XMemGetPhysicalMemoryLayout will never change for the life of the process and may be queried once and subsequently cached within application code.  However the values are not guarenteed to be remain consistent across devices or recoveries.  Application code should not hardcode any assumptions based on observing the values returned by XMemGetPhysicalMemoryLayout that have not been otherwise explicitly guarenteed. 

  
## Requirements  
  
**Header:** xmem.h
  
**Library:** xmem.lib
  
**Supported platforms:** Xbox One family consoles and Xbox Series consoles  
  
## See also  
[XMem reference](../reference\system\xmem/xmem_members.md)  
[XMemAllocatePhysicalPages](./xmemalloc.md)  
 
  


