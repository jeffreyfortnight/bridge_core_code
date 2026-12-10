---
author: tadswift
title: "BVH Compression"
description: "Provides an overview of BVH Compression / Decompression on Xbox Series X&#124;S hardware."
kindex:
- BVH, Compression
ms.author: tadswift
ms.topic: article
edited: 05/13/2024
ms.date: '08/01/2022'
permissioned-type: private
---

# BVH Compression

With the launch of the Xbox Series consoles, Raytracing is becoming more commonplace and with it the offline generation of BVH structures for game assets. These assets can be large and consume a lot of disk space, potentially leading to games having to cut content in other areas to fit within the confines of physical media disks.

To help reduce the impact, we have developed a targetted BVH Compression technology that can significantly reduce the overall size of your BVHs on disk while still having a fast decompression speed at runtime. This technology will be available from the March 2022 GDK.

In our tests we have seen compression ratios of between **3.5x to 6.6x**, depending on the size of the original BVH.

## Considerations

> [!NOTE]
> There are a few caveats to using the BVH Compressor that you should consider before using it :

1. BVH Compression is currently only supported in the Offline BVH builder
2. BVH Compression **only** affects the size of the data on disk, not when decompressed into memory
3. The compressed BVH structure must be decompressed at runtime by the CPU before it can be used

## BVH Offline Compression

Creating a compressed BVH structure can be easily achieved using the Scarlett PC driver that is normally used, but providing a new flag into the *CopyRaytracingAccelerationStructure* call which will serialize and compress the BVH structure ready for saving to disk.

The flag is **D3D12XBOX_RAYTRACING_ACCELERATION_STRUCTURE_COPY_MODE_SERIALIZE_AND_COMPRESS**.

**Note:** The compressed BVH structure can still be compressed using standard ZLIB compression to further reduce the overall size.

## BVH Runtime Decompression

To decompress the BVH structure at runtime you need to use the "XG" library.  The decompression process currently only runs on the CPU and is single threaded.  You can easily create and use the decompressor as shown in this example code:

```c++
// Create a BVHComputer for the BVH Decompression
XGBVHComputer* bvhComputer = nullptr;
DX::ThrowIfFailed(XGCreateBVHComputer( &bvhComputer ));

bvhComputer->DecompressBVH(...);
```

If you need to validate that a loaded BVH structure is compressed then you can use the following call, passing in the flags from the BVH structure header:

```c++
bvhComputer->XdxrBvhIsCompressed(myBVHHeaderFlags)
```

**Note:** The decompressor is fast, but the NVMe SSD in the Xbox Series consoles might stream data to your game quicker than the CPU can decompress it.  If you find that loading-time decompression is a bottleneck then you might consider using multiple decompression threads, spread across multiple physical CPU cores.

## Xbox ATG Sample 

We have recently updated the [OfflineRT](gdk-samples-list.md#graphics) graphics sample to demonstrate the offline creation and runtime decompression of BVH structures. Ensure you have the latest version, available from [here](https://aka.ms/gdkdl), which includes these changes.