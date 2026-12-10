---
author: M-Stahl
title: "ApuMapApuAddress"
description: "Returns a virtual address associated with an APU physical address."
kindex: ApuMapApuAddress
ms.topic: reference
edited: 06/27/2019
ms.date: '08/01/2022'
permissioned-type: private
---

# ApuMapApuAddress  

Returns a virtual address that is associated with an APU physical address.  

## Syntax  
  
```cpp
void* ApuMapApuAddress(  
         APU_ADDRESS apuPhysicalAddress  
)  
```  
  
### Parameters  
  
*apuPhysicalAddress* &nbsp;&nbsp;  
Type: APU_ADDRESS  
  
APU physical address to map.  
  
### Return value
Type: void*
  
Virtual address associated with the specified APU physical address.
  
## Remarks  
  
This method returns nullptr if the physical address is invalid or if it was not allocated with [ApuAlloc](./apualloc.md).

The virtual and physical addresses that are returned by `ApuAlloc` represent different views of the same address space.

If the virtual address is known, call [ApuMapVirtualAddress](./apumapvirtualaddress.md) to determine the associated physical address.
  
## Requirements  
  
**Header:** apu.h
  
**Library:** acphal.lib  
  
**Supported platforms:** Xbox One family consoles and Xbox Series consoles  
  
## See also  
[ApuMapVirtualAddress](./apumapvirtualaddress.md)  
[APU](../reference\audio\xapu/xapu_members.md)  



