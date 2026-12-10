---
author: M-Stahl
title: "XMemCreateWin32Heap"
description: "Creates a Win32 heap."
kindex: XMemCreateWin32Heap
ms.author: mikester
ms.topic: reference
edited: '08/28/2020'
ms.date: '08/01/2022'
permissioned-type: private
---

# XMemCreateWin32Heap
  
Creates a Win32 heap.  
  
<a id="syntaxSection"></a>
  
## Syntax
  
```cpp
HANDLE XMemCreateWin32Heap(  
         ULONGLONG HeapFlags,  
         PVOID baseAddress  
)  
```  
  
<a id="parametersSection"></a>
  
### Parameters
  
*HeapFlags* &nbsp;&nbsp;\_In\_  
Type: ULONGLONG  
  
Indicates the source of memory for the heap to be created.  
  
| Flag | Description |  
| --- | --- |  
| `XMEM_HEAP_DEFAULT` | Heap memory is allocated from the title partition. You must specify `NULL` for *baseAddress* when using this flag. |  
| `XMEM_HEAP_TOOL` | Heap memory is allocated from the tools partition, if the partition is available. You must specify `NULL` for *baseAddress* when using this flag. |  
| `XMEM_HEAP_INPLACE` | The memory block specified in *baseAddress* is used by the heap. You must specify an address in committed memory for *baseAddress* when using this flag. |  
| `XMEM_HEAP_64K_PAGES` | Heap memory is allocated using 64KB pages instead of 2MB pages. |  
  
*baseAddress* &nbsp;&nbsp;\_In\_  
Type: PVOID  
  
The base address for the in-place heap allocation. If `HeapFlags` is set to `XMEM_HEAP_INPLACE`, this value must point to an address in committed memory that is aligned to a 4-KB boundary; otherwise, this value must be set to `NULL`.  
  
<a id="retvalSection"></a>
  
### Return value
  
Type: HANDLE  
  
Returns a handle to the created Win32 heap, if successful; otherwise, returns `NULL`. If it's available, extended error information is provided to the current [XErrorCallback](../../xerror/functions/xerrorcallback.md) callback for your app.  
  
<a id="remarksSection"></a>
  
## Remarks
  
This function creates a Win32 heap, allocating memory for the heap from the source and base address indicated by `HeapFlags` and `baseAddress`, respectively. If `XMEM_HEAP_INPLACE` was not specified in `HeapFlags` when the heap was created, the heap is backed by either 2MB pages (or 64KB pages if XMEM_HEAP_64K_PAGES is specified). If an error occurs while attempting to create a Win32 heap, this method returns `NULL` and, if available, the error is reported to the current [XErrorCallback](../../xerror/functions/xerrorcallback.md) callback for your app. For more information about handling exceptional error cases, see [XError](../../xerror/xerror_members.md).  
  
For more information about configuring and accessing memory, see [Configuring memory for your title and dev kit](../features\console\memory/system-memory-tooling.md).  
  
<a id="remarks_tooling"></a>
  
### Allocating tooling memory
  
If `XMEM_HEAP_TOOL` is specified in `HeapFlags`, the function attempts to allocate memory from the tools partition to create the Win32 heap, depending on Profiling Mode and Iteration Mode settings:  
  
- If Iteration Mode is disabled and Profiling Mode is enabled, the function attempts to allocate the requested amount of memory from the tools partition. If the requested amount is unavailable, an error occurs.
- If Iteration Mode is disabled and Profiling Mode is disabled, an error occurs.
- If Iteration Mode is enabled, the function attempts to allocate the requested amount of memory from the title partition. If the requested amount is unavailable, an error occurs.
  
When Profiling Mode is enabled, extra memory is made available to your title that can be used during development for anything from game engine tools to unoptimized game assets. For more information about Profiling Mode, see [Profiling Mode](../gdk-dev\console-dev\debug\overviews/profiling-mode.md). The tools partition is unavailable when Iteration Mode is enabled.  
  
You can use the [XMemIsToolsMemAvailable](./xmemistoolsmemavailable.md) function to check whether memory from the tools partition is available in Profiling Mode.  
  
<a id="requirementsSection"></a>
  
## Requirements
  
**Header:** xmem.h  
  
**Library:** xmem.lib  
  
**Supported platforms:** Xbox One family consoles and Xbox Series consoles  
  
<a id="seealsoSection"></a>
  
## See also
  
[Memory](../features\console\memory/system-memory-overview.md)  
[XMem](../reference\system\xmem/xmem_members.md)  
  


