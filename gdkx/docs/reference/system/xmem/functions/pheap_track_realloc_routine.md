---
author: M-Stahl
title: "PHEAP_TRACK_REALLOC_ROUTINE callback"
description: "Represents a tracking callback function for heap reallocation."
kindex: PHEAP_TRACK_REALLOC_ROUTINE callback
ms.author: dannych
ms.topic: reference
edited: 05/15/2020
ms.date: '08/01/2022'
permissioned-type: private
---

# PHEAP_TRACK_REALLOC_ROUTINE callback
  
Represents a tracking callback function for heap reallocation.  
  
<a id="syntaxSection"></a>
  
## Syntax
  
```cpp
void PHEAP_TRACK_REALLOC_ROUTINE(  
         HANDLE Heap,  
         DWORD Flags,  
         SIZE_T Size,  
         PVOID OldAddr,  
         PVOID NewAddr  
)  
```  
  
<a id="parametersSection"></a>
  
### Parameters
  
*Heap* &nbsp;&nbsp;  
Type: HANDLE  
  
The handle to the heap from which the memory block was reallocated.  
  
*Flags* &nbsp;&nbsp;  
Type: DWORD  
  
The heap reallocation options passed to [HeapReAlloc](/windows/desktop/api/heapapi/nf-heapapi-heaprealloc).  
  
*Size* &nbsp;&nbsp;  
Type: SIZE_T  
  
The new size of the memory block, in bytes.  
  
*OldAddr* &nbsp;&nbsp;  
Type: PVOID  
  
The original address of the memory block that `HeapReAlloc` reallocated.  
  
*NewAddr* &nbsp;&nbsp;  
Type: PVOID  
  
The new address of the reallocated memory block.  
  
<a id="retvalSection"></a>
  
### Return value
  
Type: void  
  
None.
  
<a id="remarksSection"></a>
  
## Remarks
  
This callback function can be implemented to track when a memory block is reallocated from a Win32 heap. Once implemented, you must register the implemented callback function by calling [XMemSetWin32HeapTrackingHooks](./xmemsetwin32heaptrackinghooks.md). The callback function is then invoked after `HeapReAlloc` is called to reallocate a previously-allocated memory block from a Win32 heap. For more information about implementing this callback function, see the [Remarks](xmemsetwin32heaptrackinghooks.md#remarksSection) section of `XMemSetWin32HeapTrackingHooks`.  
  
<a id="requirementsSection"></a>
  
## Requirements
  
**Header:** xmem.h  
  
**Library:** xmem.lib  
  
**Supported platforms:** Xbox One family consoles and Xbox Series consoles  
  
<a id="seealsoSection"></a>
  
## See also
  
[Diagnostics and memory tracking](../features\console\memory/system-memory-diagnostics.md)  
[XMemCreateWin32Heap](./xmemcreatewin32heap.md)  
[PHEAP_TRACK_ALLOC_ROUTINE](./pheap_track_alloc_routine.md)  
[PHEAP_TRACK_FREE_ROUTINE](./pheap_track_free_routine.md)  
[XMem](../reference\system\xmem/xmem_members.md)  
  


