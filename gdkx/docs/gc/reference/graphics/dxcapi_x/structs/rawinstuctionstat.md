---
author: sdgmiller
title: "RawInstuctionStat"
description: "A struct representing a tally for a type of instruction."
kindex: RawInstuctionStat
ms.author: hanbyang
ms.topic: reference
edited: 05/13/2023
ms.date: '08/01/2022'
permissioned-type: secret
---

# RawInstuctionStat  

A struct representing a tally for a type of instruction.

## Syntax  
  
```cpp
typedef struct RawInstuctionStat {  
    uint32_t WholePgm;  
    uint32_t PgmUncond;  
    uint32_t PgmCond;  
    uint32_t PgmInLoop;  
    uint32_t ShortestPath;  
    uint32_t LongestPath;  
} RawInstuctionStat  
```
  
### Members  
  
*WholePgm*  
Type: uint32_t  
  
Number of occurrences throughout the whole shader program.
  
*PgmUncond*  
Type: uint32_t  
  
Number of occurrences executed unconditionally.
  
*PgmCond*  
Type: uint32_t  
  
Number of occurrences executed conditionally.
  
*PgmInLoop*  
Type: uint32_t  
  
Number of occurrences executed in loops.
  
*ShortestPath*  
Type: uint32_t  
  
Number of occurrences in the shortest path through the shader.
  
*LongestPath*  
Type: uint32_t  
  
Number of occurrences in the longest path through the shader.
  
## Requirements  
  
**Header:** dxcapi_x.h (Xbox One), dxcapi_xs.h (Xbox Series)   
**Supported platforms:** Xbox One family consoles and Xbox Series consoles  

  
## See also  
[dxcapi_x](../gc\reference\graphics\dxcapi_x/dxcapi_x_members.md)  
  
  

