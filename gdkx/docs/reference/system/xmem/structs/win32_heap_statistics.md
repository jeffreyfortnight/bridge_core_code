---
author: M-Stahl
title: "WIN32_HEAP_STATISTICS"
description: "Contains statistics for a given heap."
kindex: WIN32_HEAP_STATISTICS
ms.author: dannych
ms.topic: reference
edited: 00/00/0000
ms.date: '08/01/2022'
permissioned-type: private
---

# WIN32_HEAP_STATISTICS
  
Contains statistics for a given heap.  
  
<a id="syntaxSection"></a>
  
## Syntax
  
```cpp
typedef struct _XMEM_WIN32_HEAP_STATISTICS {
    SIZE_T SegmentCommitSize;
    SIZE_T LargeAllocCommitSize;
    SIZE_T reserved[6];
} WIN32_HEAP_STATISTICS, *PWIN32_HEAP_STATISTICS;
```
  
<a id="membersSection"></a>
  
### Members
  
*SegmentCommitSize*  
Type: SIZE_T
  
The total commit size of the segment backed portion of the Win32 heap.  
  
*LargeAllocCommitSize*  
Type: SIZE_T  
  
The total commit size for large allocations that are not cached by the segment heap.
  
*reserved*  
Type: SIZE_T  
  
Reserved for future use.
  
  
<a id="remarksSection"></a>
  
## Remarks
  
This structure is used by [XMemGetWin32HeapStatistics](../functions/xmemgetwin32heapstatistics.md) to provide statistics about a given Win32 heap.

The Win32 heap services allocations either through cached memory in the "segment backed" portion of the heap or by direct calls to VirtualAlloc on behalf of the calling code.  SegmentCommitSize tracks the total commit that is owned by the segment backed portion of the heap.  LargeAllocCommitSize tracks the total commit that is used by allocations that are serviced directly by VirtualAlloc.  The sum of both of these fields provides an estimation of the memory in use by a Win32 heap.
  
<a id="requirementsSection"></a>
  
## Requirements
  
**Header:** xmem.h  
  
**Supported platforms:** Xbox One family consoles and Xbox Series consoles  
  
<a id="seealsoSection"></a>
  
## See also
  
[Diagnostics and memory tracking](../features\console\memory/system-memory-diagnostics.md)  
[XMemGetWin32HeapStatistics](../functions/xmemgetwin32heapstatistics.md)  
[XMem](../reference\system\xmem/xmem_members.md)  
  

