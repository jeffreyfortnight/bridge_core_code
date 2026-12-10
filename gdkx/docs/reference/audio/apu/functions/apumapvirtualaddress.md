---
author: M-Stahl
title: "ApuMapVirtualAddress"
description: "Returns the APU physical address associated with a virtual address."
kindex: ApuMapVirtualAddress
ms.topic: reference
edited: 06/27/2019
ms.date: '08/01/2022'
permissioned-type: private
---

# ApuMapVirtualAddress  

Returns the APU physical address that is associated with a virtual address.  

## Syntax  
  
```cpp
APU_ADDRESS ApuMapVirtualAddress(  
         const void* virtualAddress  
)  
```  
  
### Parameters  
  
*virtualAddress* &nbsp;&nbsp;\_In\_  
Type: void*  
  
Virtual address to map.  
  
### Return value
Type: APU_ADDRESS
  
APU physical address associated with the specified virtual address.  
  
## Remarks  
  
This method returns 0 if the virtual address is invalid or if it was not allocated with [ApuAlloc](./apualloc.md).

To verify whether a virtual address is valid, call [ApuIsVirtualAddressValid](./apuisvirtualaddressvalid.md).

If the physical address is known, call [ApuMapApuAddress](./apumapapuaddress.md) to determine the associated virtual address.
  
## Requirements  
  
**Header:** apu.h
  
**Library:** acphal.lib  
  
**Supported platforms:** Xbox One family consoles and Xbox Series consoles  
  
## See also
[ApuIsVirtualAddressValid](./apuisvirtualaddressvalid.md)  
[ApuMapApuAddress](./apumapapuaddress.md)  
[APU](../reference\audio\xapu/xapu_members.md)  



