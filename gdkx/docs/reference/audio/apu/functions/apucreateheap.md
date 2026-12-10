---
author: M-Stahl
title: "ApuCreateHeap"
description: "Creates the APU heap."
kindex: ApuCreateHeap
ms.topic: reference
edited: 06/27/2019
ms.date: '08/01/2022'
permissioned-type: private
---

# ApuCreateHeap  

Creates the APU heap.  

## Syntax  
  
```cpp
HRESULT ApuCreateHeap(  
         UINT32 cachedSizeInBytes,  
         UINT32 nonCachedSizeInBytes = 0  
)  
```  
  
### Parameters  
  
*cachedSizeInBytes* &nbsp;&nbsp;\_In\_  
Type: UINT32  
  
Size of a cached memory allocation, in bytes.  

*nonCachedSizeInBytes* &nbsp;&nbsp;\_In\_opt\_  
Type: UINT32  
  
Size of a non-cached allocation, in bytes. If 0, use the default allocation of ~1 MB.  
  
### Return value
Type: HRESULT
  
In addition to other error codes, this method can return the following values:  

| Return code | Description |  
| :--- | :--- |
| S_OK | Success |  
| E_INVALIDARG | Invalid argument (size == 0) |  
| E_OUTOFMEMORY | Memory allocation failure |  
| APU_E_HEAP_ALREADY_ALLOCATED | Heap has already been allocated |  
  
## Remarks  
  
Only a single APU heap can be created; it persists for the lifetime of the process. The heap is released only when the process terminates.  

To ensure that a heap is allocated to your specific requirements, call this method before any other ACP HAL and APU method.  

If any [ACP HAL](../../acphal/acphal_members.md) (AcpHal.h) or [APU](../reference\audio\xapu/xapu_members.md) methods are called before this method, a cached heap of 64 MB and a non-cached heap of ~1 MB are allocated; subsequent calls to this method will fail with `APU_E_HEAP_ALREADY_ALLOCATED`.  

Cached memory is used for all Waves assets and command and message queues. Non-cached memory is used for SHAPE contexts and notifications.     

## Requirements  
  
**Header:** apu.h
  
**Library:** acphal.lib  
  
**Supported platforms:** Xbox One family consoles and Xbox Series consoles  
  

## Conceptual documentation

- [ACP overview](../features\console\audio\overviews/acp-overview.md)

## See also  
[APU](../reference\audio\xapu/xapu_members.md)



