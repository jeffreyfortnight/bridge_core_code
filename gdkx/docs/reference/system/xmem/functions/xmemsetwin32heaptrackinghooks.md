---
author: M-Stahl
title: "XMemSetWin32HeapTrackingHooks"
description: "Sets tracking callback functions for memory allocation, reallocation, and deallocation of Win32 heaps."
kindex: XMemSetWin32HeapTrackingHooks
ms.author: dannych
ms.topic: reference
edited: 06/04/2020
ms.date: '08/01/2022'
permissioned-type: private
---

# XMemSetWin32HeapTrackingHooks
  
Sets tracking callback functions for memory allocation, reallocation, and deallocation of Win32 heaps.  
  
<a id="syntaxSection"></a>
  
## Syntax
  
```cpp
VOID XMemSetWin32HeapTrackingHooks(  
         PHEAP_TRACK_ALLOC_ROUTINE AllocRoutine,  
         PHEAP_TRACK_REALLOC_ROUTINE ReAllocRoutine,  
         PHEAP_TRACK_FREE_ROUTINE FreeRoutine  
)  
```  
  
<a id="parametersSection"></a>
  
### Parameters
  
*AllocRoutine* &nbsp;&nbsp;\_In\_  
Type: [PHEAP_TRACK_ALLOC_ROUTINE](./pheap_track_alloc_routine.md)  
  
A pointer to a tracking callback function for memory allocation.  
  
*ReAllocRoutine* &nbsp;&nbsp;\_In\_  
Type: [PHEAP_TRACK_REALLOC_ROUTINE](./pheap_track_realloc_routine.md)  
  
A pointer to a tracking callback function for memory reallocation.  
  
*FreeRoutine* &nbsp;&nbsp;\_In\_  
Type: [PHEAP_TRACK_FREE_ROUTINE](./pheap_track_free_routine.md)  
  
A pointer to a tracking callback function for memory deallocation.  
  
<a id="retvalSection"></a>
  
### Return value
  
Type: VOID  
  
None.  
  
<a id="remarksSection"></a>
  
## Remarks
  
This function allows you to track Win32 heap memory allocation, reallocation, and deallocation by specifying callback functions that are invoked by the GDK memory manager when those heap memory operations are called. For more information about tracking memory operations, see [Diagnostics and memory tracking](../features\console\memory/system-memory-diagnostics.md).

> [!NOTE]
> The CRT makes several heap allocations during initialization and entry points of DLLs/EXEs linked with the CRT.  Since this initialization is a pre-requisite for execution of any code within these modules, it is not typically possible to call XMemSetWin32HeapTrackingHooks prior to *all* heap allocations occurring.  Callback code should be aware of this behavior and handle it accordingly.

Before calling this function, you must first implement the following corresponding tracking callback functions:  
  
* To track allocation when `HeapAlloc` is invoked, implement a [PHEAP_TRACK_ALLOC_ROUTINE callback](./pheap_track_alloc_routine.md) function.  
* To track reallocation when `HeapReAlloc` is invoked, implement a [PHEAP_TRACK_REALLOC_ROUTINE callback](./pheap_track_realloc_routine.md) function.  
* To track deallocation when `HeapFree` is invoked, implement a [PHEAP_TRACK_FREE_ROUTINE callback](./pheap_track_free_routine.md) function.  
  
You only need to implement those tracking callback functions required for your tracking requirements. To stop tracking heap memory operations, call this function and specify `NULL` for the appropriate heap memory operations you want to stop tracking.  
  
The following example defines tracking callback functions, then uses the `XMemSetWin32HeapTrackingHooks` function to set and clear hooks to those tracking callback functions.  
  
```cpp  
void OnHeapAlloc(HANDLE hHeap, DWORD flags, SIZE_T size, PVOID addr)
{
    DebugPrint("[Heap 0x%p] Alloc %I64d bytes at addr: %p\n",
               hHeap, size, addr);
}

void OnHeapRealloc(HANDLE hHeap, DWORD flags, SIZE_T size, PVOID oldAddr, PVOID newAddr)
{
    DebugPrint("[Heap 0x%p] ReAlloc addr: 0x%p to %I64d bytes (new addr: 0x%p)\n",
               hHeap, oldAddr, size, newAddr);
}

void OnHeapFree(HANDLE hHeap, DWORD flags, PVOID addr)
{
    DebugPrint("[Heap 0x%p] Free addr: 0x%p\n",
               hHeap, addr);
}

// Set Hooks
XMemSetWin32HeapTrackingHooks(OnHeapAlloc, OnHeapReAlloc, OnHeapFree);

// Clear Hooks
XMemSetWin32HeapTrackingHooks(NULL, NULL, NULL);
```  

<a id="requirementsSection"></a>
  
## Requirements
  
**Header:** xmem.h  
  
**Library:** xmem.lib  
  
**Supported platforms:** Xbox One family consoles and Xbox Series consoles  
  
<a id="seealsoSection"></a>
  
## See also
  
[Memory](../features\console\memory/system-memory-overview.md)  
[XMem](../reference\system\xmem/xmem_members.md)  
  


