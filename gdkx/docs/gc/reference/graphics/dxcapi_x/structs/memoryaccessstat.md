---
author: sdgmiller
title: "MemoryAccessStat"
description: "Struct representing information about memory instructions."
kindex: MemoryAccessStat
ms.author: hanbyang
ms.topic: reference
edited: 05/05/2023
ms.date: '08/01/2022'
permissioned-type: secret
---

# MemoryAccessStat  

Struct representing information about memory instructions.

## Syntax  
  
```cpp
typedef struct MemoryAccessStat {  
    RawInstuctionStat Total;  
    RawInstuctionStat Read;  
    RawInstuctionStat Write;  
    RawInstuctionStat Atomic;  
    RawInstuctionStat Other;  
} MemoryAccessStat  
```
  
### Members  
  
*Total*  
Type: [RawInstuctionStat](./rawinstuctionstat.md)  
  
All memory instructions.
  
*Read*  
Type: [RawInstuctionStat](./rawinstuctionstat.md)  
  
Instructions that reads from memory.
  
*Write*  
Type: [RawInstuctionStat](./rawinstuctionstat.md)  
  
Instruction that writes to memory.
  
*Atomic*  
Type: [RawInstuctionStat](./rawinstuctionstat.md)  
  
Atomic operations.
  
*Other*  
Type: [RawInstuctionStat](./rawinstuctionstat.md)  
  
All other instructions that may have side effects.
  
## Requirements  
  
**Header:** dxcapi_x.h (Xbox One), dxcapi_xs.h (Xbox Series)   
**Supported platforms:** Xbox One family consoles and Xbox Series consoles  

  
## See also  
[dxcapi_x](../gc\reference\graphics\dxcapi_x/dxcapi_x_members.md)  
  
  


