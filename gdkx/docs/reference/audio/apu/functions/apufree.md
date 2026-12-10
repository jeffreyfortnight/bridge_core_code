---
author: M-Stahl
title: "ApuFree"
description: "Frees APU physical memory."
kindex: ApuFree
ms.topic: reference
edited: 06/27/2019
ms.date: '08/01/2022'
permissioned-type: private
---

# ApuFree  

Frees APU physical memory.

## Syntax  
  
```cpp
void ApuFree(  
         void* virtualAddress  
)  
```  
  
### Parameters  
  
*virtualAddress* &nbsp;&nbsp;\_In\_  
Type: void*
  
Virtual address to free.  

### Return value
Type: void
  
## Remarks  
  
Freeing the virtual address invalidates the physical address. To create an allocation, use [ApuAlloc](./apualloc.md).

The virtual and physical addresses that are returned by `ApuAlloc` represent different views of the same address space.

## Requirements  
  
**Header:** apu.h
  
**Library:** acphal.lib  
  
**Supported platforms:** Xbox One family consoles and Xbox Series consoles  
  

## Conceptual documentation

- [XMA2 overview](../features\console\audio\overviews/xma2-overview.md)

## See also  
[ApuAlloc](./apualloc.md)  
[APU](../reference\audio\xapu/xapu_members.md)  



