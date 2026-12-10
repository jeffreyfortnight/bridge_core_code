---
author: sdgmiller
title: "RawInstructionStats"
description: "A struct representing a tally on all types of instructions in the shader."
kindex: RawInstructionStats
ms.author: hanbyang
ms.topic: reference
edited: 05/15/2023
ms.date: '08/01/2022'
permissioned-type: secret
---

# RawInstructionStats  

A struct representing a tally on all types of instructions in the shader.

## Syntax  
  
```cpp
typedef struct RawInstructionStats {  
    RawInstuctionStat ScalarALU;  
    RawInstuctionStat VectorALU;  
    RawInstuctionStat VALUFullRate;  
    RawInstuctionStat VALUHalfRate;  
    RawInstuctionStat VALUQuarterRate;  
    RawInstuctionStat VALU1_8Rate;  
    RawInstuctionStat VALU1_16Rate;  
    RawInstuctionStat ScalarMem;  
    RawInstuctionStat VectorMem;  
    MemoryAccessStat VBuf;  
    MemoryAccessStat Image;  
    MemoryAccessStat LDS;  
    MemoryAccessStat GDS;  
    RawInstuctionStat Export;  
    RawInstuctionStat UncondBranch;  
    RawInstuctionStat CondBranch;  
    RawInstuctionStat PCControl;  
    RawInstuctionStat Barrier;  
    RawInstuctionStat WaitCnt;  
    RawInstuctionStat WaitCntVMem;  
    RawInstuctionStat WaitCntLGKM;  
    RawInstuctionStat WaitCntExp;  
    RawInstuctionStat Message;  
    RawInstuctionStat Other;  
} RawInstructionStats  
```
  
### Members  
  
*ScalarALU*  
Type: [RawInstuctionStat](./rawinstuctionstat.md)  
  
Scalar ALU instructions.
  
*VectorALU*  
Type: [RawInstuctionStat](./rawinstuctionstat.md)  
  
Vector ALU instructions.
  
*VALUFullRate*  
Type: [RawInstuctionStat](./rawinstuctionstat.md)  
  
Vector instructions that take 1 cycle.
  
*VALUHalfRate*  
Type: [RawInstuctionStat](./rawinstuctionstat.md)  
  
Vector instructions that take 2 cycles.
  
*VALUQuarterRate*  
Type: [RawInstuctionStat](./rawinstuctionstat.md)  
  
Vector instructions that take 4 cycles.
  
*VALU1_8Rate*  
Type: [RawInstuctionStat](./rawinstuctionstat.md)  
  
Vector instructions that take 8 cycles.
  
*VALU1_16Rate*  
Type: [RawInstuctionStat](./rawinstuctionstat.md)  
  
Vector instructions that take 16 cycles.
  
*ScalarMem*  
Type: [RawInstuctionStat](./rawinstuctionstat.md)  
  
Scalar memory instructions.
  
*VectorMem*  
Type: [RawInstuctionStat](./rawinstuctionstat.md)  
  
Vector memory instructions.
  
*VBuf*  
Type: [MemoryAccessStat](./memoryaccessstat.md)  
  
Vector buffer* instructions.
  
*Image*  
Type: [MemoryAccessStat](./memoryaccessstat.md)  
  
Vector image* instructions.
  
*LDS*  
Type: [MemoryAccessStat](./memoryaccessstat.md)  
  
LDS instructions.
  
*GDS*  
Type: [MemoryAccessStat](./memoryaccessstat.md)  
  
GDS instructions.
  
*Export*  
Type: [RawInstuctionStat](./rawinstuctionstat.md)  
  
EXP instructions. 
  
*UncondBranch*  
Type: [RawInstuctionStat](./rawinstuctionstat.md)  
  
Unconditional branches.
  
*CondBranch*  
Type: [RawInstuctionStat](./rawinstuctionstat.md)  
  
Conditional branches.
  
*PCControl*  
Type: [RawInstuctionStat](./rawinstuctionstat.md)  
  
Instructions reading or writing PC.
  
*Barrier*  
Type: [RawInstuctionStat](./rawinstuctionstat.md)  
  
Barrier instructions.
  
*WaitCnt*  
Type: [RawInstuctionStat](./rawinstuctionstat.md)  
  
s_waitcnt instructions.
  
*WaitCntVMem*  
Type: [RawInstuctionStat](./rawinstuctionstat.md)  
  
s_waitcnt on vmcnt.
  
*WaitCntLGKM*  
Type: [RawInstuctionStat](./rawinstuctionstat.md)  
  
s_waitcnt on lgkmcnt.
  
*WaitCntExp*  
Type: [RawInstuctionStat](./rawinstuctionstat.md)  
  
s_waitcnt on expcnt.
  
*Message*  
Type: [RawInstuctionStat](./rawinstuctionstat.md)  
  
Message instructions.
  
*Other*  
Type: [RawInstuctionStat](./rawinstuctionstat.md)  
  
All other instructions.
  
## Requirements  
  
**Header:** dxcapi_x.h (Xbox One), dxcapi_xs.h (Xbox Series)   
**Supported platforms:** Xbox One family consoles and Xbox Series consoles  

  
## See also  
[dxcapi_x](../gc\reference\graphics\dxcapi_x/dxcapi_x_members.md)  
  
  


