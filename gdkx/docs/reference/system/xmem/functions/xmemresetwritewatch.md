---
author: dannych
title: "XMemResetWriteWatch"
description: "XMemResetWriteWatch API documentation"
kindex: XMemResetWriteWatch
ms.author: mikester
ms.topic: reference
edited: 00/00/0000
ms.date: '08/01/2022'
permissioned-type: private
---

# XMemResetWriteWatch  

Resets the write tracking state for a region of virtual memory

## Syntax  

```cpp
UINT WINAPI XMemResetWriteWatch(
  PVOID lpBaseAddress,
  SIZE_T dwRegionSize
)
```

### Parameters  

*lpBaseAddress* &nbsp;&nbsp;\_In\_  
Type: PVOID  

Base address of the region of memory to reset the write tracking state of

*dwRegionSize* &nbsp;&nbsp;\_In\_  
Type: SIZE_T  

Size of the region of memory to reset the write tracking state of.

### Return value
Type: UINT
  
On success XMemResetWriteWatch returns 0. If the function fails, the return value is non-zero.

### Remarks

XMemResetWriteWatch is substantially similar to [ResetWriteWatch](/windows/win32/api/memoryapi/nf-memoryapi-resetwritewatch) for normal operation.  However, because PIX GPU captures also require write-tracking, XMemResetWriteWatch has additional behavior when PIX GPU captures occur.

When a PIX GPU capture occurs, write-tracking is suspended for the title.  This is indicated by XMemGetWriteWatch returning `ERROR_CAN_NOT_COMPLETE`.  This value will continue to be returned from XMemGetWriteWatch until a call is made to [XMemResumeWriteWatch](./xmemresumewritewatch.md) (after the GPU capture has completed) indicating that the caller is ready to resume write-tracking.  The write-tracking state is unknown for all `MEM_WRITE_WATCH` virtual address ranges after a PIX GPU capture has completed.  It is the responsibility of the caller to re-establish a baseline expectation of the write-tracking state of each range that is being monitored.  This can be accomplished by calling XMemResetWriteWatch, XMemGetWriteWatch with `WRITE_WATCH_FLAG_RESET` or by intentionally writing to the MEM_WRITE_WATCH regions.

## Requirements  
  
**Header:** xmem.h
  
**Library:** xmem.lib
  
**Supported Platforms**: Xbox One family consoles and Xbox Series consoles

## See also  

[xmem members](../reference\system\xmem/xmem_members.md)  


