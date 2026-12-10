---
author: M-Stahl
title: "Writeable Memory Mapped Files"
description: "Describes the usage of writeable memory mapped files in the Microsoft Game Development Kit (GDK)."
kindex: Writeable Memory Mapped Files
ms.author: scmatlof
ms.topic: article
edited: 10/10/2023
ms.date: 10/10/2023
permissioned-type: private
---

# Contents

[Overview](#overview)

[Enabling writeable memory mapped files](#enabling-writeable-file-mappings)

[Using writeable memory mapped files as a PageFile](#using-writeable-file-mappings-as-a-page-file)

[Performance and usage considerations](#performance-and-usage-considerations)

[See Also](#see-also)

## Overview

`File mapping` is the association of a file's contents with a portion of the virtual address space of the title.
A `file view` is the portion of virtual address space that the title uses to access the file's contents.

One advantage of memory mapped files is that the mapped view can be larger than the available physical memory on the machine.
This allows the title to treat the file as if it is located entirely in memory and the operating system will handle ensuring the data is available to satisfy a request by the CPU.

Page handling for file mappings work similarly to the file system cache and competes for the same resources.
* Any available memory will be used to pull pages in, as they are accessed, at 4KB granularity.
* File mapped memory does not count towards the title's used memory. See [XMemGetWorkingSetStatistics](../../../reference/system/xmem/structs/xmem_working_set_statistics.md).

When modified pages are released, the operating system will ensure changes are flushed to disk prior to pulling in new pages.

>![alert](note.gif) 
**IMPORTANT** Any data written as part of file mapping operations counts towards the [local storage](../storage/local-storage.md) write limitations.
If there is a lot of memory pressure and the memory is updated frequently, it is easy to exceed the local write budget.

## Enabling writeable file mappings

In the Microsoft GDK Game OS, file mappings are read-only by default, however it is possible to enable writeable file mappings.
A title must opt-in to enable writeable file mappings by using [XMemSetOption](../../../reference/system/xmem/functions/xmemsetoption.md) and setting the `eXMEMOPT_ALLOW_WRITEABLE_FILEMAPPINGS` option.
Once enabled, writeable file mappings are created using `CreateFileMappingA` or `CreateFileMappingW`, and using one of the write-oriented protection flags, such as `PAGE_READWRITE`.

```cpp
XMEM_OPTION option;
option.Option = eXMEMOPT_ALLOW_WRITEABLE_FILEMAPPINGS;
option.u.Bool = true;

XMemSetOption(option);
```

## Using writeable file mappings as a Page File

It is possible to create pageable regions of memory to allocate from (also known as a `Page File`) using writeable file mappings.
Once the file mapping is created and the file view is mapped to an address range using `MapViewOfFileEx`, memory management operations can be done by constructing a heap using [XMemCreateWin32Heap](../../../reference/system/xmem/functions/xmemcreatewin32heap.md) for that range.
Use `HeapAlloc` and `HeapFree` to allocate and free memory in the mapped region.
Data inside the region will behave as if it is backed by a page file, swapping pages out to disk as needed (see [Performance and usage considerations](#performance-and-usage-considerations) below).

>![alert](note.gif) Allocations made inside of a file mapping are always backed by 4KB pages and cannot be used for graphics allocations.

Below is example code demonstrating this use case, using the title's temp drive to hold the page file. 

```cpp
// Create the file to be used as a PageFile and set its size prior to mapping
HANDLE file = CreateFileW(L"T:\\mmfile.dat",                    // name
    GENERIC_READ | GENERIC_WRITE,                               // access
    0,                                                          // share mode
    NULL,                                                       // security
    CREATE_ALWAYS,                                              // disposition
    0,                                                          // flags and attributes
    nullptr);                                                   // template

// Map the file and create a view for the entire file size
HANDLE mapping = CreateFileMappingW(file,                       // handle
                                    nullptr,                    // attributes
                                    PAGE_READWRITE,             // protection
                                    0,                          // size (high)
                                    512 * 1024 * 1024,          // size (low)  -- 512MB
                                    nullptr);                   // name

void* viewData = MapViewOfFileEx(mapping,                       // mapping object
                                 FILE_MAP_ALL_ACCESS,           // access
                                 0,                             // offset high
                                 0,                             // offset low
                                 0,                             // number of bytes to map
                                 0);                            // base address

// Create a heap on the address range mapped above
HANDLE heap = XMemCreateWin32Heap(XMEM_HEAP_INPLACE, viewData);
char name[] = "PageableHeap";
XMemSetWin32HeapName(heap, name, _countof(name));

// Allocate memory out of the heap
uint8_t* bytes = static_cast<uint8_t*>(HeapAlloc(heap, 0, 1024));

// use memory as normal

// Release memory back to the heap
HeapFree(heap, 0, bytes);

// Clean up
UnmapViewOfFile(viewData);
CloseHandle(mapping);
CloseHandle(file);
```

## Performance and usage considerations

* File mapped memory is only accessible by the CPU.
* Pages are released as demand for additional memory from the title occurs.
* Page reads and writes compete with other file I/O operations.
* Avoid accessing file mapped memory from [Time-sensitive threads](../../../gdk-dev/console-dev/overviews/threads/time-sensitive-threads.md) threads when possible as it may result in additional file operations.
* Prefer storing data which is modified infrequently to minimize swap latency and disk writes.
* Use the PIX [write monitor](../../../tools/tools-console/pix/pix-nvme-write-monitor.md) to ensure the title stays within the write limitation budget.

## See also

[File Mapping (Win32)](/windows/win32/memory/file-mapping)
