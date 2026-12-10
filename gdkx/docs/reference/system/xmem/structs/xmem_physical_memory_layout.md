---
author: M-Stahl
title: "XMEM_PHYSICAL_MEMORY_LAYOUT"
description: "Contains details of the physical memory layout for the current console."
kindex: XMEM_PHYSICAL_MEMORY_LAYOUT
ms.author: dannych
ms.topic: reference
edited: '08/28/2020'
ms.date: '08/01/2022'
permissioned-type: private
---

# XMEM_PHYSICAL_MEMORY_LAYOUT
  
Contains details of the physical memory layout for the current console.  
  
<a id="syntaxSection"></a>
  
## Syntax
  
```cpp
typedef struct _XMEM_PHYSICAL_MEMORY_LAYOUT {
    ULONG_PTR LowestPageNumber;
    ULONG_PTR LowestPageNumberGpuOptimalBandwidth;
} XMEM_PHYSICAL_MEMORY_LAYOUT, *PXMEM_PHYSICAL_MEMORY_LAYOUT;  
```
  
<a id="membersSection"></a>
  
### Members  
  
*LowestPageNumber*  
Type: ULONG_PTR  
  
The lowest Page Frame Number (PFN) that is accessible to the title.  
  
*LowestPageNumberGpuOptimalBandwidth*  
Type: ULONG_PTR  
  
The lowest Page Frame Number (PFN) for GPU optimal bandwidth memory.  
  
<a id="remarksSection"></a>
  
## Remarks
  
This structure is used by [XMemGetPhysicalMemoryLayout](../functions/xmemgetphysicalmemorylayout.md) to retrieve the physical memory layout of the title-accessible memory. The value of `LowestPageNumberGpuOptimalBandwidth` is always greater than or equal to the value of `LowestPageNumber`. For more information on standard bandwidth memory and GPU optimal bandwidth memory, see [Configuring memory for your title and dev kit](../features\console\memory/system-memory-tooling.md).  
  
<a id="requirementsSection"></a>
  
## Requirements
  
**Header:** xmem.h  
  
**Supported platforms:** Xbox One family consoles and Xbox Series consoles  
  
<a id="seealsoSection"></a>
  
## See also
  
[Memory](../features\console\memory/system-memory-overview.md)  
[XMemGetPhysicalMemoryLayout](../functions/xmemgetphysicalmemorylayout.md)  
[XMem](../reference\system\xmem/xmem_members.md)  
  


