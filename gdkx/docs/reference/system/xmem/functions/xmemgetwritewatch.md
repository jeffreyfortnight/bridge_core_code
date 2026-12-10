---
author: M-Stahl
title: "XMemGetWriteWatch"
description: "XMemGetWriteWatch API documentaion"
kindex: XMemGetWriteWatch
ms.author: dannych
ms.topic: reference
edited: 00/00/0000
ms.date: '08/01/2022'
permissioned-type: private
---

# XMemGetWriteWatch  

Retrieves the address of the pages that have been written to in a virtual address range.

## Syntax  
  
```cpp
UINT XMemGetWriteWatch(  
         DWORD dwFlags,  
         PVOID lpBaseAddress,  
         SIZE_T dwRegionSize,  
         PVOID* lpAddresses,  
         ULONG_PTR* lpdwCount,  
         LPDWORD lpdwGranularity  
)  
```  
  
### Parameters  
  
*dwFlags* &nbsp;&nbsp;\_In\_  
Type: DWORD  
  
Indicates whether the write-tracking state is reset after the call to XMemGetWriteWatch.  Specify `WRITE_WATCH_FLAG_RESET` to signal that write-tracking should be reset.  Specify 0 otherwise.
  
*lpBaseAddress* &nbsp;&nbsp;\_In\_  
Type: PVOID  
  
The base address of the range to retrieve write-tracking information for.
  
*dwRegionSize* &nbsp;&nbsp;\_In\_  
Type: SIZE_T  
  
The size of the range to retrieve write-tracking information for.
  
*lpAddresses* &nbsp;&nbsp;\_Out\_writes\_to\_opt\_(*lpdwCount,*lpdwCount)  
Type: PVOID*  
  
A pointer to a buffer that receives an array of the written to page addresses for the address range.
  
*lpdwCount* &nbsp;&nbsp;\_Inout\_opt\_  
Type: ULONG_PTR*  
  
On input supplies the count of array elements in *lpAddresses*.<br/>
On output contains the number of array elements returned.
  
*lpdwGranularity* &nbsp;&nbsp;\_Out\_opt\_  
Type: LPDWORD  
  
A pointer to a variable that receives the page size, in bytes.
  
  
### Return value
Type: UINT
  
On success XMemGetWriteWatch returns 0. If the function fails, the return value is non-zero.

### Remarks

XMemGetWriteWatch is substantially similar to [GetWriteWatch](/windows/win32/api/memoryapi/nf-memoryapi-getwritewatch) for normal operation.  However, because PIX GPU captures also require write-tracking, XMemGetWriteWatch has additional behavior when PIX GPU captures occur.

When a PIX GPU capture occurs, write-tracking is suspended for the title.  This is indicated by XMemGetWriteWatch returning `ERROR_CAN_NOT_COMPLETE`.  This value will continue to be returned from XMemGetWriteWatch until a call is made to [XMemResumeWriteWatch](./xmemresumewritewatch.md) (after the GPU capture has completed) indicating that the caller is ready to resume write-tracking.  The write-tracking state is unknown for all `MEM_WRITE_WATCH` virtual address ranges after a PIX GPU capture has completed.  It is the responsibility of the caller to re-establish a baseline expectation of the write-tracking state of each range that is being monitored.  This can be accomplished by calling XMemResetWriteWatch, XMemGetWriteWatch with `WRITE_WATCH_FLAG_RESET` or by intentionally writing to the MEM_WRITE_WATCH regions.

## Requirements  
  
**Header:** xmem.h
  
**Library:** xmem.lib  
  
**Supported Platforms**: Xbox One family consoles and Xbox Series consoles
  
## See also  
[xmem](../reference\system\xmem/xmem_members.md)  
  
  


