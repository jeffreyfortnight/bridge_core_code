---
author: M-Stahl
title: "PHEAP_TRACK_ALLOC_ROUTINE callback"
description: "Represents a tracking callback function for heap allocation."
kindex: PHEAP_TRACK_ALLOC_ROUTINE callback
ms.author: dannych
ms.topic: reference
edited: 05/15/2020
ms.date: '08/01/2022'
permissioned-type: private
---

# PHEAP_TRACK_ALLOC_ROUTINE callback
  
Represents a tracking callback function for heap allocation.  
  
<a id="syntaxSection"></a>
  
## Syntax
  
```cpp
void PHEAP_TRACK_ALLOC_ROUTINE(  
         HANDLE Heap,  
         DWORD Flags,  
         SIZE_T Size,  
         PVOID Addr  
)  
```  
  
<a id="parametersSection"></a>
  
### Parameters
  
*Heap* &nbsp;&nbsp;  
Type: HANDLE  
  
The handle to the heap from which the memory block was allocated.  
  
*Flags* &nbsp;&nbsp;  
Type: DWORD  
  
The heap allocation flags passed to [HeapAlloc](/windows/desktop/api/heapapi/nf-heapapi-heapalloc).  
  
*Size* &nbsp;&nbsp;  
Type: SIZE_T  
  
The number of bytes allocated for the memory block.  
  
*Addr* &nbsp;&nbsp;  
Type: PVOID  
  
The address of the allocated memory block.  
  
<a id="retvalSection"></a>
  
### Return value
  
Type: void  
  
None.  
  
<a id="remarksSection"></a>
  
## Remarks
  
This callback function can be implemented to track when a memory block is allocated from a Win32 heap. Once implemented, you must register the implemented callback function by calling [XMemSetWin32HeapTrackingHooks](./xmemsetwin32heaptrackinghooks.md). The callback function is then invoked after `HeapAlloc` is called to allocate a block of memory from a Win32 heap. For more information about implementing this callback function, see the [Remarks](xmemsetwin32heaptrackinghooks.md#remarksSection) section of `XMemSetWin32HeapTrackingHooks`.  
  
<a id="requirementsSection"></a>
  
## Requirements  
  
**Header:** xmem.h  
  
**Library:** xmem.lib  
  
**Supported platforms:** Xbox One family consoles and Xbox Series consoles  
  
<a id="seealsoSection"></a>
  
## See also
  
[Diagnostics and memory tracking](../features\console\memory/system-memory-diagnostics.md)  
[XMemCreateWin32Heap](./xmemcreatewin32heap.md)  
[PHEAP_TRACK_FREE_ROUTINE](./pheap_track_free_routine.md)  
[PHEAP_TRACK_REALLOC_ROUTINE](./pheap_track_realloc_routine.md)  
[XMem](../reference\system\xmem/xmem_members.md)  
  


