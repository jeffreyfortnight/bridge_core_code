---
author: M-Stahl
title: "ApuHeapGetState"
description: "Queries the current state of the APU physical heap."
kindex: ApuHeapGetState
ms.topic: reference
edited: 06/27/2019
ms.date: '08/01/2022'
permissioned-type: private
---

# ApuHeapGetState  

Queries the current state of the APU physical heap.  

## Syntax  
  
```cpp
HRESULT ApuHeapGetState(  
         ApuHeapState* apuHeapState,  
         UINT32 flags = APU_ALLOC_CACHED  
)  
```  
  
### Parameters  
  
*apuHeapState* &nbsp;&nbsp;\_Out\_  
Type: [ApuHeapState*](../structs/apuheapstate.md)  
  
Current state of the heap.  

*flags* &nbsp;&nbsp;  
Type: UINT32  
  
Heap to query: `APU_ALLOC_CACHED` for the cached heap, or `APU_ALLOC_NONCACHED` for the non-cached heap.

### Return value
Type: HRESULT
  
| Return code | Description |  
| :--- | :--- |
| S_OK | Success |  
| APU_E_HEAP_NOT_ALLOCATED | APU heap has not been allocated |  
| E_INVALIDARG | Invalid argument |  


## Remarks

This function returns an [ApuHeapState](../structs/apuheapstate.md) structure.

To create an APU heap, call [ApuCreateHeap](./apucreateheap.md). An APU heap persists for the lifetime of the process.

## Requirements  
  
**Header:** apu.h
  
**Library:** acphal.lib  
  
**Supported platforms:** Xbox One family consoles and Xbox Series consoles  
  
## See also  
[ApuHeapState](../structs/apuheapstate.md)  
[APU](../reference\audio\xapu/xapu_members.md)  



