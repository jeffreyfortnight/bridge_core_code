---
author: M-Stahl
title: "ApuHeapState"
description: "The heap state of the APU."
kindex: ApuHeapState
ms.topic: reference
edited: 06/27/2019
ms.date: '08/01/2022'
permissioned-type: private
---

# ApuHeapState  

The heap state of the APU.  

## Syntax  
  
```cpp
typedef struct ApuHeapState {  
    UINT32 bytesFree;  
    UINT32 bytesAllocated;  
    UINT32 bytesLost;  
    UINT32 maximumBlockSizeAvailable;  
    UINT32 allocationCount;  
} ApuHeapState  
```
  
### Members  
  
*bytesFree*  
Type: UINT32  
  
Size of all unallocated regions.  
  
*bytesAllocated*  
Type: UINT32  
  
Size of all allocated regions as visible to the title.  
  
*bytesLost*  
Type: UINT32  
  
Size of all memory lost to alignment requests and fragmented blocks too small to allocate.  
  
*maximumBlockSizeAvailable*  
Type: UINT32  
  
Largest block available. Actual space available can be less due to alignment requirements.  
  
*allocationCount*  
Type: UINT32  
  
Count of all allocated blocks.  

## Remarks

This structure is output by [ApuHeapGetState](../functions/apuheapgetstate.md).

An APU heap is created by [ApuCreateHeap](../functions/apucreateheap.md). The heap persists for the lifetime of the process.

## Requirements  
  
**Header:** apu.h
  
**Supported platforms:** Xbox One family consoles and Xbox Series consoles  
  
## See also  
[ApuHeapGetState](../functions/apuheapgetstate.md)  
[APU](../reference\audio\xapu/xapu_members.md)  



