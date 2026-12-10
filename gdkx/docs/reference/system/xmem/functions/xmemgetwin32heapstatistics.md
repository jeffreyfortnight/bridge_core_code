---
author: M-Stahl
title: "XMemGetWin32HeapStatistics"
description: "Gets the statistics for a given Win32 heap."
kindex: XMemGetWin32HeapStatistics
ms.author: dannych
ms.topic: reference
edited: 00/00/0000
ms.date: '08/01/2022'
permissioned-type: private
---

# XMemGetWin32HeapStatistics
  
Gets the statistics for a given heap.  
  
<a id="syntaxSection"></a>
  
## Syntax
  
```cpp
BOOL XMemGetWin32HeapStatistics(
    _In_ HANDLE Heap,
    _Out_ PWIN32_HEAP_STATISTICS Statistics
    );
```  
  
<a id="parametersSection"></a>
  
### Parameters
  
*Heap* &nbsp;&nbsp;\_In\_  
Type: HANDLE  
  
The heap handle to retrieve statistics for
  
*Statistics* &nbsp;&nbsp;\_Out\_  
Type: PWIN32_HEAP_STATISTICS  
  
  
A pointer to the [WIN32_HEAP_STATISTICS](../structs/win32_heap_statistics.md) structure to contain the statistics.  
  
<a id="retvalSection"></a>
  
### Return value
  
Type: BOOL  
  
Returns `TRUE` if the [WIN32_HEAP_STATISTICS](../structs/win32_heap_statistics.md) structure could be populated; otherwise, `FALSE`.  
  
<a id="remarksSection"></a>
  
## Remarks  
  
This function returns statistics, such as the commit size in a win32 heap.  The returned commit size is an estimation of the total memory consumed by a win32 heap.
  
<a id="requirementsSection"></a>
  
## Requirements
  
**Header:** xmem.h  
  
**Library:** xmem.lib  
  
**Supported platforms:** Xbox One family consoles and Xbox Series consoles  
  
<a id="seealsoSection"></a>
  
## See also
  
[Diagnostics and memory tracking](../features\console\memory/system-memory-diagnostics.md)  
[WIN32_HEAP_STATISTICS](../structs/win32_heap_statistics.md)  
[XMem](../reference\system\xmem/xmem_members.md)  
  

