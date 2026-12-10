---
author: aablackm
title: "Xbox game cache on Xbox One&nbsp;X"
description: "Describes the Xbox game cache on Xbox One&nbsp;X."
kindex:
- Xbox game cache
- File system cache
- Xbox One X, Game cache
ms.author: dmcmahon
ms.topic: article
edited: 06/08/2020
ms.date: '08/01/2022'
permissioned-type: private
---

# Xbox game cache on Xbox One&nbsp;X

Xbox One&nbsp;X includes a read-only file system cache, and any memory that you don't allocate to your title is used for that file system cache. The cache intelligently loads frequently used title assets for rapid access by the title. This reduces load and reload times, which results in an improved user experience. You should test your title to see what split between title memory and file system cache memory gives the best user experience for your title.

If your title doesn't need all 9152 MB of memory, we recommend allocating at least 1024 MB for the file system cache. However, the more memory you can allocate to the cache, the better your title's load and reload times will be. For example, if you set `TitleMemory` to 5120 MB, we allocate 4096 MB to the file system cache.

## Benefit that a title would see from the file system cache on Xbox One&nbsp;X  
  
Real-world performance varies, depending on title read patterns, resource sizes, hard drive fragmentation, and cache size. We recommend that you test your title to see what split between title memory and file system cache memory gives you the best results. Following are the performance test results we see on an Xbox One&nbsp;X dev kit, comparing the internal hard drive to cache performance when the content being read is 100 percent in the cache. As you can see, the file system cache can give dramatic improvements. 

| Read operation| No cache| 100 percent cache hit| 
| --- | --- | --- | 
| 4K random read, 1 thread| 0.4 MB/s| 45 MB/s| 
| 4K random read, 3 threads| 0.6 MB/s| 130 MB/s| 
| 4K sequential read, 1 thread| 6.6 MB/s| 47 MB/s| 
| 4K sequential read, 3 threads| 14 MB/s| 130 MB/s| 
| 512K random read, 1 thread| 36 MB/s| 1500 MB/s| 
| 512K random read, 3 threads| 43 MB/s| 3200 MB/s| 
| 512K sequential read, 1 thread| 120 MB/s| 1500 MB/s| 
| 512K sequential read, 3 threads| 40 MB/s| 3200 MB/s| 

## Testing your TitleMemory setting and the Xbox game cache
  
The following requirements must be true to test the effect of the file system cache on your title on an Xbox One&nbsp;X dev kit or test kit.
   
* You must turn off profiling/tooling memory. For details about how to turn profiling memory on and off, see [Configuring memory for your title and dev kit](../features\console\memory/system-memory-tooling.md).  
* You must use a signed packaged build. Loose file builds don't benefit from the cache.  
   
> [!NOTE]
> To flush the cache, simply run a sample game with `TitleMemory` set to 9152 MB.  

## Other considerations related to title memory  
  
* The system automatically determines what to cache based on file IO patterns. You can't control what is and what isn't cached.  
* The cache persists across title launches. If the title terminates and the same title is launched, the cache is already hot.  
* If a different title is launched, the old title will just age out as the new title fills the cache.

## See also  

[Microsoft Game Development Kit console modes](../archive/console-modes-toc.md)  


