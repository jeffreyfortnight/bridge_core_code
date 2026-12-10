---
author: M-Stahl
title: "ApuIsVirtualAddressValid"
description: "Verifies a virtual address."
kindex: ApuIsVirtualAddressValid
ms.topic: reference
edited: 06/27/2019
ms.date: '08/01/2022'
permissioned-type: private
---

# ApuIsVirtualAddressValid  

Verifies a virtual address.  

## Syntax  
  
```cpp
bool ApuIsVirtualAddressValid(  
         const void* virtualAddress,  
         UINT32 physicalAlignmentInBytes  
)  
```  
  
### Parameters  
  
*virtualAddress* &nbsp;&nbsp;\_In\_  
Type: void*  
  
Virtual address to verify.  

*physicalAlignmentInBytes* &nbsp;&nbsp;  
Type: UINT32  
  
Expected alignment of the physical address.  
  
### Return value
Type: bool
  
Returns true if the virtual address is valid, false otherwise.  

## Remarks

This function verifies that the specified virtual address is valid, that it was allocated with [ApuAlloc](./apualloc.md), and that the associated APU physical address has the specified alignment.

To determine the associated physical address, call [ApuMapVirtualAddress](./apumapvirtualaddress.md). If the physical address is known, call [ApuMapApuAddress](./apumapapuaddress.md) to determine the associated virtual address.

## Requirements  
  
**Header:** apu.h
  
**Library:** acphal.lib  
  
**Supported platforms:** Xbox One family consoles and Xbox Series consoles  
  
## See also  
[ApuMapVirtualAddress](./apumapvirtualaddress.md)  
[ApuMapApuAddress](./apumapapuaddress.md)  
[APU](../reference\audio\xapu/xapu_members.md)  



