---
author: aablackm
title: "PIX custom memory allocators"
description: "Describes integrating data from custom memory allocators into PIX timing captures."
ms.assetid: 031a0b72-7cd1-efa9-6fce-41b53275f97d
kindex:
- PIX Custom Memory Allocators
- PIX, Custom Memory Allocators
- Custom Memory Allocators (PIX)
ms.author: stevenpr
ms.topic: article
edited: 10/24/2019
ms.date: '08/01/2022'
permissioned-type: private
---

# PIX custom memory allocators

PIX timing captures can track memory allocations and frees made by your custom memory allocators. This topic describes how to annotate your custom allocators so they are visible to PIX.

## Reporting memory allocations and frees from custom allocators   


The [PIXRecordMemoryAllocationEvent](../../../reference/tools/pix3/functions/pixrecordmemoryallocationevent.md) and [PIXRecordMemoryFreeEvent](../../../reference/tools/pix3/functions/pixrecordmemoryfreeevent.md) APIs provide the data that PIX needs to display information about all memory allocations made from within your title's custom memory allocators in timing captures. By providing this data, PIX shows all the same data for your custom allocators that it does for calls to [XMemVirtualAlloc](../../../reference/system/xmem/functions/xmemvirtualalloc.md)/<a href="/windows/desktop/api/memoryapi/nf-memoryapi-virtualfree">VirtualFree</a>  and HeapAlloc/HeapFree.  


To call [PIXRecordMemoryAllocationEvent](../../../reference/tools/pix3/functions/pixrecordmemoryallocationevent.md) and [PIXRecordMemoryFreeEvent](../../../reference/tools/pix3/functions/pixrecordmemoryfreeevent.md) and to view the resulting data in PIX, include pixmemory.h in your source code, and ensure that USE_PIX is defined. Call [PIXRecordMemoryAllocationEvent](../../../reference/tools/pix3/functions/pixrecordmemoryallocationevent.md) and [PIXRecordMemoryFreeEvent](../../../reference/tools/pix3/functions/pixrecordmemoryfreeevent.md) as shown in the following example.   
```cpp
            #include "pixmemory.h"
            void* TitleAllocate(size_t size, UINT64 metadata)
            {
              void *pAddress = layer_allocate(size);
              if (pAddress == NULL)
                return NULL;
              PIXRecordMemoryAllocationEvent(TITLE_ALLOCATOR, pAddress, size, metadata);
                return pAddress;
            }
            void TitleFree(void* baseAddress, size_t size, UINT64 metadata)
            {
              layer_free(baseAddress, 0);
              PIXRecordMemoryFreeEvent(TITLE_ALLOCATOR, baseAddress, size, metadata);
            }  
```  

## Viewing your allocation and free events in PIX   


To see memory events corresponding to your calls to [PIXRecordMemoryAllocationEvent](../../../reference/tools/pix3/functions/pixrecordmemoryallocationevent.md) and [PIXRecordMemoryFreeEvent](../../../reference/tools/pix3/functions/pixrecordmemoryfreeevent.md), select the **Custom Allocator events** check box before starting a timing capture as shown in the following figure.   

![Custom Allocator events check box](pix-timing-capture-customalloc-option.png)   

PIX displays information about your custom allocations and frees alongside the data for other allocation types in the **Range Details** view of timing captures. See [Analyzing Memory usage and performance in Timing Captures](./pix.md) for more information.


## See also  

 [PIX](../tools\tools-console\pix\gpu/pix-gpu-resources.md)

 [PIXRecordMemoryAllocationEvent](../../../reference/tools/pix3/functions/pixrecordmemoryallocationevent.md)

 [PIXRecordMemoryFreeEvent](../../../reference/tools/pix3/functions/pixrecordmemoryfreeevent.md)  

 [Analyzing Memory usage and performance in Timing Captures](./pix.md)


