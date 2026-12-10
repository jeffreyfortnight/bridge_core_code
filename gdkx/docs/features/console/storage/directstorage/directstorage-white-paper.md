---
author: M-Stahl
title: "DirectStorage Usage and Internal Details"
description: "Describes DirectStorage functionality that's used with the Microsoft Game Development Kit (GDK)."
kindex: DirectStorage Usage and Internal Details
ms.author: afarrier
ms.topic: article
edited: 12/11/2020
ms.date: '08/01/2022'
permissioned-type: private
---

# DirectStorage Usage and Internal Details

This topic covers a new API that's created for the Microsoft Game Development Kit that's called DirectStorage. The goal of DirectStorage is to improve performance and reduce CPU usage when loading data from the NVMe SSD that's built into the Xbox Series consoles.

## In this topic
 * [Introduction](#introduction)
 * [Architecture](#architecture)
 * [Concepts](#concepts)
 * [API overview](#apioverview)
   *  [IDStorageFactoryX](#idstoragefactoryx)
   * [IDStorageFileX](#idstoragefilex)
   * [IDStorageQueueX](#idstoragequeuex)
 * [Best practices](#bestpractices)
 * [Do's and don'ts](#dosanddonts)


<span id="introduction"></span>
## Disclaimer

All the numbers that are provided in this topic use the industry-standard notation to differentiate between Base-10 and Base-2 numbers. 

Base-2 numbers use the kibibyte (KiB) or mebibyte (MiB) notation. Base-10 numbers use the SI prefix, kilobyte (KB) or megabyte (MB) as shown in the following examples.
 * 1 MB is equal to 1,000,000 bytes
 * 1 MiB is equal to 1,048,576 bytes

## Introduction

This topic covers the DirectStorage API, how to use each element, and best practices for maximum performance.

Reading data from an NVMe SSD has different requirements than reading from a rotational drive. The bandwidth that's available with the Xbox Series consoles is almost 33 times higher than the Xbox One family of consoles. 

The bandwidth promise improves from 60 MB/s to 2 GB/s, and the bottleneck shifts from the SSD to the CPU. The title quickly processes the completed read requests while the drive receives  new requests for data.

The existing Win32 API set can have significant overhead, which limits throughput and has high CPU usage. For many read patterns, it's impossible to request data fast enough from the SSD for it to achieve its maximum performance. The DirectStorage APIs are designed for closer interaction between the hardware, which removes most of the operating system (OS) overhead.

<span id="architecture"></span>
## Architecture

DirectStorage was designed to achieve the highest bandwidth with the lowest amount of CPU overhead. The goal is less than 10 percent of a single CPU core at 50,000 IO operations per second (IOPS). 

For example, similar requests that use Win32 take approximately an entire CPU core, and that's before considering decompression. 

When reading blocks that are less than or equal to 40 KiB in size, a single CPU core that's using Win32 can't feed the drive fast enough to achieve maximum bandwidth. These are the common sizes for reads when using Sampler Feedback Streaming (SFS).

### Queued pipeline model

To achieve this low CPU overhead, DirectStorage uses a multi-stage pipeline model as shown in the following screenshot. Requests are moved as a batch from one stage to the next stage. Batch movements are one of the primary methods that are used to reduce CPU overhead. 

The CPU doesn't need to process an interrupt every time a single request is ready to move. The system can now work on a heartbeat model, checking periodically for the next batch that can be moved. 

> [!NOTE]
> The primary rule for performance is *don't* create bubbles in the pipeline if a stage doesn't have enough work to perform while waiting for the next batch. 

**Figure 1. Shows the phases for a request that are grouped together into a single stage of the pipeline**

![Screenshot of the phases of a request that are group together in a single stage of the pipeline](dstorage-pipeline.png)

Titles add to a queue by using the functions `EnqueueRequest`, `EnqueueStatus`, `EnqueueSignal`, and `EnqueueSetEvent`. When they're ready, submit the contents of the queue to the first stage of the pipeline by using `Submit`.

For more information about these parameters, see [Interface contents (IDStorageQueueX)](../reference\system\dstorage\interfaces\IDStorageQueueX/idstoragequeuex.md).

At the heartbeat, requests in the submitted state are added to the SSD queue. The requests that are completed by the SSD are moved to the Memory Decompression Unit (MDU) queue. 

The requests that are completed by the MDU are processed, and then any necessary notifications are signaled.

The nature of the heartbeats leads to a latency of up to 8 ms before the results from a single request are received. One way to create bubbles in the pipeline is to submit one request, wait for the results, and then submit the next request. 

To achieve maximum performance, titles should avoid dependency chains in which the data from one request determines the next read to perform.

### Notification

Completion notifications for requests signal in a first-in, first-out order. This removes the need to check the status of each individual request as you would with asynchronous completion. Titles enqueue notification entries based on their needs. After all preceding entries in the queue are complete, the notification entry is marked as completed. As soon as a notification occurs, you're guaranteed that all previous requests are complete. However, the hardware is still allowed to reorder operations as needed to achieve maximum bandwidth.

DirectStorage provides three methods to signal completion of the previous read requests. Two of them are polling based and one is interrupt based.

The two polling methods are either using an [IDStorageStatusArrayX](../reference\system\dstorage\interfaces\IDStorageStatusArrayX/idstoragestatusarrayx.md) entry or an [ID3D12Fence](/windows/win32/api/d3d12/nn-d3d12-id3d12fence). In both cases a memory value is directly updated by DirectStorage and a title can poll the memory to check if the reads are complete.

Some titles are tempted to use the [ID3D12Fence::SetEventOnCompletion](/windows/win32/api/d3d12/nf-d3d12-id3d12fence-seteventoncompletion) function to make the system act like an interrupt driven system. However on the console this function spins constantly and checks the [ID3D12Fence](/windows/win32/api/d3d12/nn-d3d12-id3d12fence) value before setting the Event. The exact same behavior can be obtained by using an [IDStorageStatusArrayX](../reference\system\dstorage\interfaces\IDStorageStatusArrayX/idstoragestatusarrayx.md) entry, and by setting how often the title checks the value.

The recommended method for interrupt based signaling is to use a Window Event object along with [WaitForSingleObject](/windows/win32/api/synchapi/nf-synchapi-waitforsingleobject). A signaling request for an Event can be added using the [EnqueueSetEvent](../reference\system\dstorage\interfaces\IDStorageQueueX1\methods/idstoragequeuex_enqueuesetevent.md) function. This method is available through the [IDStorageQueueX1](../reference\system\dstorage\interfaces\IDStorageQueueX1/idstoragequeuex1.md) interface which is a sub-class of [IDStorageQueueX](../reference\system\dstorage\interfaces\IDStorageQueueX/idstoragequeuex.md).

The recommendation for which method to use within your title is based on two factors. What does your existing code expect and can the GPU use the data immediately without CPU intervention. 

If the existing code is already interrupt based using an Event within an *OVERLAPPED* structure then the recommendation is to use `EnqueueSetEvent`. If the existing code is already setup for polling on an *OVERLAPPED* object, for instance using [HasOverlappedIoCompleted](/windows/win32/api/winbase/nf-winbase-hasoverlappediocompleted) then the recommendation is to use an `IDStorageStatusArrayX` entry. Lastly if the GPU can use the data immediately without CPU intervention then the recommendation is to use an `ID3D12Fence` object.



### Staging

Internally, DirectStorage uses a 32-MiB staging buffer that's allocated from title memory at the time the [IDStorageFactoryX](../reference\system\dstorage\interfaces\IDStorageFactoryX/idstoragefactoryx.md) object is created. 

The staging buffer is used as the destination for blocks that read from the SSD. All data is first passed through the decryption hardware.
 
If the data requires decompression, it's routed through the MDU for decompression. In all cases, the CPU isn't involved in the decryption or decompression operation.

> [!NOTE]
> Mixing compressed and decompressed reads won't increase bandwidth. It's not possible for the SSD to read fast enough to saturate the available bandwidth of either the decryption or decompression hardware.

There are several advantages to using a dedicated staging buffer. The title has no restrictions for the alignment of uncompressed data. The only alignment requirement is that compressed data must start on a 16-byte boundary.

The staging buffer is the determinant of the maximum read size that's using DirectStorage. Currently it's not possible to perform a read larger than 32 MiB. 

However, requests are broken into sub-blocks in which each sub-block is allocated from the staging buffer. A sub-block must wait until there's enough free memory in the staging buffer before that sub-block is submitted to the hardware. 

In some cases, the wait time has the potential to increase contention for free space in the staging buffer, competing against larger reads. 

However, because of this sub-block allocation pattern that's attempting to vary read sizes, DirectStorage won't have any benefit. For larger reads, we recommend using Win32, which can be used with DirectStorage on the same file.

When the Win32 APIs need to copy data between buffers, it uses the CPU. Even though DirectStorage always uses a staging buffer, it doesn't use the CPU to perform the copy. The MDU and DMA hardware write into the buffer that's provided by the title without affecting the CPU.

<span id="concepts"></span>
## Concepts

The common usage patterns for Win32 don't apply when you're using DirectStorage. A straight conversion of an existing Win32 file loading system into DirectStorage has a high likelihood of poor performance. Consider what your title needs when planning your DirectStorage implementation.

### Bandwidth 

Xbox Series consoles has a guarantee of 2 GB/s that's averaged over a 250 ms window for raw data that's retrieved from the SSD. This guarantee is both an upper and a lower bound on the bandwidth the title sees if it follows the guidelines. 

This reserves enough bandwidth for the OS, and it allows for the natural reduction in bandwidth over the life of the SSD from wear. The title sees 2 GB/s of bandwidth that's used on a new console, a full drive, a background OS update, and a console that's been in use for years.

Compared to the Xbox One family, the bandwidth has increased by 33 times to 50 times (from 40/60 MB/s to 2 GB/s) while the CPU has only increased by four times. This shifts the bottleneck from the drive to the CPU on load times. The CPU must feed the SSD with enough requests to saturate the available bandwidth.

Xbox Series consoles supports the addition of dynamic-user&ndash;installable Xbox Series Expandable Storage that are NVMe SSD-based. The same performance guarantee that's provided for the internal drive is also provided for the user installed drive. 

The title doesn't need to adjust its loading patterns or code based on the internal or external drive that's being used.

> [!NOTE]
> You can use unaligned reads with DirectStorage. This isn't the same as the 4-KiB alignment that's required by the NTFS block size. DirectStorage does this by adjusting the size and location of the read to align to 4 KiB, and it returns only the required subsection. 

>An unaligned read can request up to an additional 8 KiB&mdash;4 KiB before the requested section and 4 KiB after. This aligned value is used against the 2 GB/s guarantee. An unaligned 8-KiB read could count as a 16-KiB read in relation to the 2 GB/s guarantee. 

>The numbers provided in this entry use 4-KiB&ndash;aligned reads that have zero extra overhead that would be caused by the extra memory that's needed for unaligned reads.

### Requests in flight

To achieve the highest bandwidth, the drive needs to have multiple requests that are running at the same time. With multiple requests, the drive can reorder when they're processed to achieve the best performance. 

This is done when the title has multiple simultaneous requests in flight. In Win32, this is known as the *queue depth*.

The previous recommendation for Win32 and rotational hard-drives was to maintain 12 to 16 asynchronous requests in flight at a time. Any larger, and you wouldn't see any performance benefits. 

Any smaller, and the request rate would significantly hurt performance. This leads to titles working harder to balance their outstanding read requests to stay within the recommended target.

With DirectStorage and the SSD, the title doesn't need to try and balance between outstanding work and requests in flight. The title should submit all outstanding requests. 

There isn't any benefit to holding requests back. Holding requests back hurts the bandwidth and stalls the hardware that's waiting for new requests from the CPU. 

### Queue 

Requests are managed by a [IDStorageQueueX](../reference\system\dstorage\interfaces\IDStorageQueueX/idstoragequeuex.md) within DirectStorage. A title submits requests at the end of the queue (also known as the "tail"), and then the drive reads from the beginning of the queue (also known as the "head"). There is also a [IDStorageQueueX1](../reference\system\dstorage\interfaces\IDStorageQueueX1/idstoragequeuex1.md) queue type which is a sub-class of `IDStorageQueueX` that adds the new `EnqueueSetEvent` method.

> [!NOTE]
> These queues don't behave the same way that DirectX queues behave, and the title shouldn't use similar patterns.

A DirectStorage queue is managed as a circular buffer that's always active. The title submits requests at the same time that the hardware processes requests. 

Because of this, there isn't a need to constantly create and destroy queues. This pattern will only lead to increased CPU overhead, which can lead to lower bandwidth if requests can't be submitted fast enough to the drive. 

We recommend allocating most queues at the time of app startup, and keep them active through the lifetime of the title.

### Queue entry state

An entry in a DirectStorage queue can be in a free state, an enqueued state, or a submitted state. Entries cycle through each state in that order. 

Because completion happens in a first-in, first-out order, this breaks the queue into three consecutive blocks as shown in the following screenshot.

**Figure 2. Shows the different states of a queue**

![Screenshot of the different states of a queue](dstorage-queue-entry-state.png)

When titles call `EnqueueRequest`, `EnqueueStatus`, `EnqueueSignal`, or `EnqueueSetEvent`, the new data is placed at the Enqueue Head pointer, and then it's moved one slot to the left. When a title calls `Submit`, the Enqueue Tail (also known as the Submit Head) pointer is moved to the Enqueue Head pointer. 

As a request is completed, the Read Position pointer is moved to the left, and then the slot is marked as free and becomes available for the next call to the queue. When it passes an [IDStorageStatusArrayX](../reference\system\dstorage\interfaces\IDStorageStatusArrayX/idstoragestatusarrayx.md) entry, an [ID3D12Fence](/windows/win32/api/d3d12/nn-d3d12-id3d12fence) or Windows Event they are signaled marking them as completed.


### Notification

In the Win32 architecture, a significant amount of overhead is spent on completion notifications for read requests. The title can either wait for an associated Event handle, poll an `OVERLAPPED` structure, or perform a synchronous blocking read. Overall, this increases the resource demands for each read request.

The DirectStorage notification system isn't bound to a single read request. It's an entry that's placed within the queue, and then is signaled when all the preceding requests are complete. 

This gives the title control over how much detail it wants for its notifications. A notification is always signaled in queue order. The queue is considered a first-in, first-out list. The title only needs to query the last relevant notification. All previously queued requests are guaranteed to be complete. 

Notifications aren't bound to when requests are submitted. It's only bound to where the [IDStorageStatusArrayX](../reference\system\dstorage\interfaces\IDStorageStatusArrayX/idstoragestatusarrayx.md) entry, [EnqueueSetEvent](../reference\system\dstorage\interfaces\IDStorageQueueX1\methods/idstoragequeuex_enqueuesetevent.md), or [ID3D12Fence](/windows/win32/api/d3d12/nn-d3d12-id3d12fence) is placed in the queue. Notifications are marked as completed when all previous requests in the queue are complete. 

It doesn't matter if there were multiple submissions before the notification request was submitted.

### Batch

With the first-in, first-out nature of notifications, consider groups of read requests as a single batch. For example, all the read requests that are needed to create a unique entity in the game world can be tied to a batch closely to a single notification request. 

With this method, one notification is used for each batch. When the matching notification entry has been signaled it's guaranteed that all the assets within the batch are loaded.

It's becoming more common for the GPU to drive itself without the need for the CPU to create the command queues. Due to this, three notification systems were created. Two was designed for the CPU, and one designed for the GPU. 

The recommendation for which method to use within your title is based on two factors. What does your existing code expect and can the GPU use the data immediately without CPU intervention. 

If the existing code is already interrupt based using an Event within an *OVERLAPPED* structure then the recommendation is to use [EnqueueSetEvent](../reference\system\dstorage\interfaces\IDStorageQueueX1\methods/idstoragequeuex_enqueuesetevent.md). If the existing code is already setup for polling on an *OVERLAPPED* object, for instance using [HasOverlappedIoCompleted](/windows/win32/api/winbase/nf-winbase-hasoverlappediocompleted) then the recommendation is to use an [IDStorageStatusArrayX](../reference\system\dstorage\interfaces\IDStorageStatusArrayX/idstoragestatusarrayx.md) entry. Lastly if the GPU can use the data immediately without CPU intervention then the recommendation is to use an [ID3D12Fence](/windows/win32/api/d3d12/nn-d3d12-id3d12fence) object.

### Priority

Each queue can be given a priority level with DirectStorage, and each entry in the queues inherits that priority. The three main priority levels are low, normal, and high, and the one special priority is real-time.

#### Low, normal, and high priorities

Low, normal, and high priority requests are processed by using a weighted round-robin format that's based on processed bytes. 

For example, process *X* byte blocks at a high priority before processing one block at the normal priority. Then process *Y* byte blocks at a normal priority before processing one block at a lower priority. 

This allows for fair distribution between requests, in which a large request can't take the higher priority from smaller requests .

The weight between the three priority levels is approximately one order of magnitude between each level (100:10:1). This means approximately 10 blocks from the high priority queue are processed between each normal priority block, and approximately 10 normal priority blocks are processed before one low priority block. 

So, approximately 100 high priority blocks are processed before one low priority block is processed. If a given priority class has no outstanding requests, then its available bandwidth is given to the other priorities that do have outstanding requests. 

For example, if there aren't any outstanding normal priority requests, then the high and low priorities receive extra bandwidth. However, even with this change, the ratio between the priority classes stays the same.

Existing Win32 read requests are routed through the same priority system and are considered normal priority.

#### Real-time

There's a special priority called real-time. Requests in a real-time priority queue are considered high priority when they're weighted against the other priority levels. 

However, the requests in this queue bypass the pipeline system. As soon as a submission is requested for a real-time priority queue, all pending requests are sent directly to the hardware. 

There's no heartbeat as the request moves between each stage of the pipeline. All transitions are immediate. Real-time priority queues increase the CPU overhead to reduce the latency for requests to the same level as Win32, and in some cases better.

### Cancellation

Each DirectStorage read request has a title-provided 64-bit mask that's associated with it. The mask is used as a parameter that supports cancellations of pending read requests. 

The title can cancel requests that match a specific set of bits within the mask.

Cancellation is always a best effort. Depending on which stage the request is in the pipeline, it might not be possible to cancel the request.

**Figure 3. Shows the phases of a request in the pipeline by using crosshatching-that represents hardware**

![Screenshot of the phases of a request in the pipeline that uses crosshatching that represents hardware](dstorage-cancel-pipeline.png)

The crosshatched blocks represent hardware. Each piece of hardware has two queues that are associated with it. One queue is used for pending, and one queue is used for completed requests. 

A request can be in one of the queues, or it's being processed by the hardware. If a request is in one of the queues it can be cancelled. 

If the hardware is actively processing the request, it can't be cancelled.

After a cancellation is requested, the title must wait until a notification is marked as complete to reuse the associated resources. However, new requests that the match flags are queued and won't be cancelled.

<span id="apioverview"></span>
## API Overview

The DirectStorage interfaces follow the same pattern as the Direct3D interfaces. The title initially creates a factory similarly to creating the device in Direct3D. 

The factory is used to create queues, status arrays, and open files.

<span id="idstoragefactoryx"></span>
### IDStorageFactoryX

[IDStorageFactoryX](../reference\system\dstorage\interfaces\IDStorageFactoryX/idstoragefactoryx.md) is an object that's responsible for creating queues, creating status arrays, opening files, and managing global settings.

When the factory is created, a 32-MiB staging buffer is allocated from the title partition. It's possible to dynamically create or destroy this buffer by using the [SetStagingBuffer](../reference\system\dstorage\interfaces\IDStorageFactoryX\methods/idstoragefactoryx_setstagingbuffersize.md) function. 

The title can have the buffer only allocated during initial level load, which gives the title more memory after loading completes for general play. However, the buffer can only be changed when DirectStorage is idle with no open files and no allocated queues.

All DirectStorage work is locked to the last two cores with the other system threads. The thread affinity for DirectStorage can be changed by using the [SetCPUAffinity](../reference\system\dstorage\interfaces\IDStorageFactoryX\methods/idstoragefactoryx_setcpuaffinity.md) function.

Where possible, the work is performed within the title-called function. For more information about the CPU cost of these functions, see the Interfaces subsection of this topic.

DirectStorage supports a debug layer that can help track down bugs. A title can enable or disable various options with the [SetDebugFlags](../reference\system\dstorage\interfaces\IDStorageFactoryX\methods/idstoragefactoryx_setdebugflags.md) interface. 

Errors are displayed in the debugger, the debugger breaks on errors, and the names for objects are added to the ETW events that are used by the Performance Investigator for Xbox (PIX). However, the debug layer only validates parameters for function calls. 

For example, the debug layer validates parameters when an object reads outside the bounds of a file. It can't validate raw data that's within buffers, such as detecting an invalid compressed stream. 

However, all errors will still come through the normal DirectStorage error system even if the debug layer is enabled.


<span id="idstoragefilex"></span>
### IDStorageFileX

All files must be initially opened by DirectStorage by using the [IDStorageFactoryX::OpenFile](../reference\system\dstorage\interfaces\IDStorageFactoryX\methods/idstoragefactoryx_openfile.md) object. This is equivalent to using `CreateFile` in the Win32 API interfaces.

Files are opened with the `GENERIC\_READ` permission and `FILE\_SHARE\_READ` sharing mode. Titles can simultaneously open files by using both Win32 and DirectStorage, provided that the proper permissions are respected. 

However, it's not possible to open a file with Win32 for writing and use it with DirectStorage at the same time.

It's possible to obtain a copy of the Win32 file handle from DirectStorage with the [GetHandle](../reference\system\dstorage\interfaces\IDStorageFileX\methods/idstoragefilex_gethandle.md) function. This is a normal Win32 `HANDLE` object that can be used with all associated Win32 functions. 

For example, to find the size of the file, use this handle with the `GetFileSize` function. This `HANDLE` should be freed when not needed by using the `CloseHandle` function. It's reference counted, so this won't close the underlying [IDStorageFactoryX](../reference\system\dstorage\interfaces\IDStorageFactoryX/idstoragefactoryx.md) object.

`IDStorageFileX` objects are closed by explicitly calling the [Close](../reference\system\dstorage\interfaces\IDStorageFileX\methods/idstoragefilex_close.md) function, or when the last reference to the object is released. 

However, all outstanding IO operations must be complete before the file can be closed. This means that both methods to close a file will block until all outstanding IO operations are complete. 

Because the underlying Win32 `HANDLE` is reference counted, it's possible to keep that `HANDLE` object and use it with Win32. The `Close` function only closes the file with respect to DirectStorage.


<span id="idstoragequeuex"></span>
### IDStorageQueueX/IDStorageQueueX1

Read requests are submitted to the SSD through an [IDStorageQueueX](../reference\system\dstorage\interfaces\IDStorageQueueX/idstoragequeuex.md) of [IDStorageQueueX1](../reference\system\dstorage\interfaces\IDStorageQueueX1/idstoragequeuex1.md) object. However, the requests aren't submitted to the device until the title calls `Submit` on the queue. 

Individual requests are enqueued into the queue with a single user-level addition to a circular buffer. Submissions are handled as a single transition to the next stage in the pipeline. This allows the title to control when the CPU cost happens for transition between the title and the kernel.

#### Properties

`IDStorageQueueX` objects have three defining properties known as `SourceType`, `Priority,` and `Capacity`.

##### SourceType

Queues are set to either read from the SSD or perform memory-to-memory copy or decompression. Queues that read from the SSD can also decompress the data that's read as a single operation.

> [!NOTE]
> Memory-to-memory queues must be a real-time priority.

##### Priority

All requests that are placed in a queue share the same priority level. The three main priority levels (low, normal, and high) are processed in a weighted round-robin format that's based on blocks of a set size. 

The weights are set so that each level is approximately one order of magnitude higher than the next level down.

The fourth priority level (real-time) is treated at the same priority as a high priority level for the weighted round-robin algorithm. However real-time requests go through each stage immediately, bypassing the heartbeats. This type of queue trades CPU overhead for lower latency. 

The latency is like using Win32, however the CPU cost is significantly lower than Win32.

##### Capacity

Queues are managed internally as a fixed size circular buffer. An entry is marked as used until the corresponding request or notification is completed by the hardware. 

Take care picking the correct queue size at the time of creation, because attempting to enqueue a request to a full queue blocks until an entry becomes free. We recommend having approximately two times the capacity of the expected number of entries in flight, so that there's enough room to handle any unexpected events as well as drift in bandwidth. 

The 2 GB/s is an average across a 250 ms window, but there can be drift within this window.

Capacity is the determining factor in the amount of memory DirectStorage uses. At the time of queue creation, the circular buffer is allocated once by using a memory-size that's linearly related to the number of slots and the size of the `DSTORAGE\_REQUEST` structure. There's no additional title memory that's allocated for the queue after creation.

#### Interfaces

There are five main interface groups in an `IDStorageQueueX` object. The ability to enqueue requests, enqueue notifications, submit to the hardware, cancel, and detect errors.

##### EnqueueRequest

The `EnqueueRequest` interface is the same as the Win32 `ReadFile` interface. Individual read requests are created and enqueued to the queue. The enqueue operation stays entirely in user mode and is a simple addition onto the end of the circular buffer.

There are two times when `EnqueueRequest` performs extra work. The first occurs if the number of unsubmitted requests is greater than the number of free slots that are in the queue. The second occurs if the queue is currently full. 

If an attempt is made to enqueue a request, when the queue is full, there's a stall until a slot becomes available. 

Because `EnqueueRequest` doesn't return an error code, the thread suspends until a slot becomes available. Because of the automatic-submission policy, it's guaranteed that some of the requests in the queue are already being processed by the hardware. There's no possibility of a dead-lock.

If needed, the title can call the [Query](../reference\system\dstorage\interfaces\IDStorageQueueX\methods/idstoragequeuex_query.md) function on the queue to retrieve the number of empty slots and requests that can be enqueued before the next auto-submission.

##### EnqueueStatus/EnqueueFence/EnqueueSetEvent

Requests can be enqueued and treated as a series of related requests that are considered one batch. This is done by enqueuing for a single notification when the processing has reached a certain point in the queue. 

Notifications are processed only when all previous read requests are complete. This guarantees that data is immediately available from all previous requests.

The title has three methods for notification. The title can enqueue an [ID3D12Fence](/windows/win32/api/d3d12/nn-d3d12-id3d12fence) object, an [IDStorageStatusArrayX](../reference\system\dstorage\interfaces\IDStorageStatusArrayX/idstoragestatusarrayx.md) entry, or a Windows Event. The `ID3D12Fence` object behaves as expected for an `ID3D12Fence` object.
The Windows `Event` object behaves as expected for an `Event` object and can be used directly with any of the Wait functions, such as [WaitForSingleObject](/windows/win32/api/synchapi/nf-synchapi-waitforsingleobject).

We recommend using an `IDStorageStatusArrayX` entry when the CPU is required to perform initial work on the data. If the GPU can use the data immediately, use an `ID3D12Fence` object.

The `ID3D12Fence`, `IDStorageStatusArrayX` entry, and Windows `Event` can be reused for future notifications. The `EnqueueStatus` call resets the `IDStorageStatusArrayX` to not completed. However, the `ID3D12Fence` won't have its current value changed.

> [!NOTE]
> The same automatic submission and suspension that can happen with `EnqueueRequest`, can also happen with `EnqueueStatus`, `EnqueueSignal`, and `EnqueueSetEvent`.

##### Submit

When the title has completed enqueuing a series of requests, submit it to the pipeline for processing by using the [Submit](../reference\system\dstorage\interfaces\IDStorageQueueX\methods/idstoragequeuex_submit.md) function. 

This is the only function used within the loading cycle that performs a kernel transition. Internally, the function advances the Submit Head Pointer to the Enqueue Head Pointer and notifies the driver of the change. All current slots in the enqueued state transition to the submitted state.

Relative to enqueueing and checking for completion of requests, this is the most expensive for a CPU. However, the cost is almost the same as a single `ReadFile` cost at around 30 microseconds (Î¼s).

We recommend calling `Submit` at natural breakpoints in the loading pipeline for the title. The natural breaks include any time there might be a pause in requests that are ready to be enqueued. 

For example, after 100 requests are enqueued, the next set might not be ready for 500 Î¼s. The title should call `Submit` at this natural break. 

Doing so gets the hardware processing the requests as soon as possible, which is the primary reason that the automatic-submission behaves as it does.

##### CancelRequestsWithTag

DirectStorage supports the cancellation of requests. Each request has a title-defined 64-bit tag that's associated with it. The purpose is to serve as a bitmask for cancellation as shown in the following screenshot. 

The title supplies a mask and a value for cancellation. The queue will attempt to cancel all requests that match the criteria: tag & mask == value.

**Figure 4. Shows the phases for a request that's in the pipeline with crosshatching that represents hardware**

![Screenshot of the phases of a request that's in the pipeline with crosshatching that represents hardware](dstorage-cancel-pipeline.png)

Cancellation is a best-effort operation. Requests that are in one of the crosshatched stages can't be canceled if they're actively being processed by the hardware.

The API returns and doesn't block while waiting for all canceled requests to be processed. Titles must wait until a later notification in the queue is marked complete before freeing the resources that are associated with canceling requests.

DirectStorage is normally thread-safe. However, canceling is one case in which care must be taken. When this function is executing, the behavior is undefined when the title is enqueuing new requests on another thread. 

However, requests that are added to the queue, after the call to the [CancelRequestsWithTag](../reference\system\dstorage\interfaces\IDStorageQueueX\methods/idstoragequeuex_cancelrequestswithtag.md) function has completed, won't be canceled even if the criteria are matched.

##### RetrieveErrorRecord

The internal file system encounters errors that are outside the developer's control in two scenarios. The first is if corruption is detected within the source data. 

This can result from attempted malicious attempts to hack the title or the drive failing. This is frequently a terminal event for the running title. 

The second case is if the title is running from the user's external drive, and that external drive is removed.

Many titles don't perform full error detections and handling on file IO operations in the retail environment. Because of this, DirectStorage doesn't return errors in the main path. This was explicitly chosen to support performance-enhanced code.

However, there might be cases in which the title should know about possible errors during regular development. A title has two choices for receiving error results from read operations. It can either get a raw `HRESULT` from an [IDStorageStatusArrayX](../reference\system\dstorage\interfaces\IDStorageStatusArrayX/idstoragestatusarrayx.md) entry, or from the queue. 

> [!NOTE]
> If a read request causes an error, that read is considered complete for notification.

An `IDStorageStatusArrayX` entry is an `HRESULT`, and the [GetHResult](../reference\system\dstorage\interfaces\IDStorageStatusArrayX\methods/idstoragestatusarrayx_gethresult.md) function returns that value. If there are any pending requests, the return code is `E\_PENDING`. 

After all requests are completed, the return code will be the result of the first failed request since the last notification entry, or it's `S\_OK`. There isn't a way to get the same behavior by using an [ID3D12Fence](/windows/win32/api/d3d12/nn-d3d12-id3d12fence) for notification.

It's possible to get more detailed error data by using [RetrieveErrorRecord](../reference\system\dstorage\interfaces\IDStorageQueueX\methods/idstoragequeuex_retrieveerrorrecord.md) and [GetErrorEvent](../reference\system\dstorage\interfaces\IDStorageQueueX\methods/idstoragequeuex_geterrorevent.md) in the queue. The function `GetErrorEvent` retrieves the Event that's signaled when an error is detected. 

The function `RetrieveErrorRecord` returns the total number of errors and the full request details on the first failed request after the last call to the function. The title shouldn't call `RetrieveErrorRecord` continuously. 

The results are undefined if the Event isn't signaled, and the Event is reset on each call to `RetrieveErrorRecord`.

If a title wants an individual `HRESULT` for every request, it's possible to enqueue a status entry after every request. However, this can cause additional overhead in the system. 

More space is needed within the queue to hold both a request and a status. With a status entry for every request, the bandwidth can be negatively affected for read sizes smaller than 32 KiB, because of the small increase in CPU overhead that's used for processing more entries. 

Larger read sizes can absorb this cost without affecting bandwidth. The negative effect on bandwidth is avoided by increasing the batch size to at least four. This is one status entry for every four requests.

<span id="bestpractices"></span>
## Best practices 

The core rule of using DirectStorage is, "Don't stall the pipeline." 

Are the queues large enough to avoid waiting for a free slot? Are the read sizes large enough to avoid extra overhead? Are any asset dependency chains being handled correctly?

### Read sizes

The original advice for a rotational hard-drive was to read in at least 128-KiB chunks. Reading smaller chunks starts to rapidly decrease bandwidth. However, the performance increases with larger block sizes. 

To achieve the best performance with Xbox One family of consoles, we recommended 512-KiB chunks.

The lack of moving parts on the SSD removes the heavy expense of seek times, which leads to much lower thresholds on recommended read sizes as shown in the following screenshot.

**Figure 5. Shows bandwidth usage and various read sizes of DirectStorage**

![Screenshot of the bandwidth usage and various read sizes of DirectStorage](dstorage-bandwidth.png)

The read performance quickly increases until 16 KiB, which is close to the maximum guaranteed bandwidth. It starts to top out with 32-KiB reads. Reading larger than this doesn't necessarily increase performance. 

This means less effort is needed to merge data into larger blocks that are in the package.

The slight drop in performance at the larger read sizes comes from the limit of the 32-MiB staging buffer. The entire read is allocated from the staging buffer in several smaller sub-reads. 

As each sub-read is completed, its associated memory block is returned to the staging buffer. However, with larger reads there's more contention on free space in the buffer. 

This creates a higher likelihood that a later read waits until enough memory is available.

> [!NOTE]
> The title can perform unaligned reads by using DirectStorage. The 4-KiB alignment that's required by the NTFS block size isn't necessary. DirectStorage manages this by adjusting the size and location of the read to align to 4KiB, and returning only the required subsection. 

An unaligned read requests up to an additional 8 KiB, 4 KiB before and 4 KiB after the requested section. It's this aligned value that's used against the 2 GB/s guarantee. An unaligned 8-KiB read can count as a 16-KiB read in relation to the 2 GB/s guarantee. 

All the numbers provided in this entry use 4-KiB&ndash;aligned reads, which have zero extra overhead that's caused by the extra memory that's needed for an unaligned read.

There's a rapid rise for the smaller read sizes that use DirectStorage versus the longer ramp-up time it takes to hit full bandwidth while using Win32 as shown in the following screenshot. 

However, there's still a very slight drop in bandwidth when using DirectStorage for the largest read sizes.

**Figure 6. Shows the bandwidth comparison between DirectStorage and Asynchronous Win32**

![Screenshot of the bandwidth usage between DirectStorage and Asynchronous Win32](dstorage-vs-win32.png)

For the smaller read sizes, it's not possible to submit requests fast enough to the drive by using a single CPU core and Win32. 

The larger read sizes are hampered by the staging buffer size and future requests that are blocked and waiting for free space.

Based on a title's read pattern and available CPU resources, there might not be as much to gain by switching to DirectStorage. However, for titles using smaller read sizes, or are limited in CPU resources, it's beneficial to switch to DirectStorage. 

For titles that use Sampler Feedback Streaming (SFS), they should use DirectStorage. Most of these read sizes are in the 32-KiB to 64-KiB range.

### Order

With rotational hard-drives, effort was spent to order the location of reads on the hard-drive. The ideal situation was to read from sequential locations on the hard-drive. 

This created a minimum amount of movement by the hard-drive head, which removed seek time. Doing this could increase performance by an order of magnitude. 

It was even beneficial to submit random reads that were sorted by location. In some cases, this was two times faster.

With the SSD that's in Xbox Series consoles, there isn't a need to sort requests before submitting them because there's no seek time. It's more important to give the drive enough work to keep it saturated. You don't want the drive to be idle because that's wasted bandwidth.

There's no difference in the bandwidth between sequential or random access on the drive as shown in the following screenshot. The title can very quickly hit the 2 GB/s with 16-KiB read sizes that are independent of the read location that's on the hard-drive.

**Figure 7. Shows the difference between sequential versus random read locations**

![Screenshot that compares sequential versus random read locations](dstorage-sequential-vs-random.png)

### Memory

The following are contributing factors that affect the overhead of the [IDStorageQueueX::Submit](../reference\system\dstorage\interfaces\IDStorageQueueX\methods/idstoragequeuex_submit.md) function, and they're all related to the type of memory that's used for the title-supplied buffers.

 * Virtual addresses versus physical addresses
   * Physical addresses are pages that are returned in the `PageArray` parameter by using [XMemAllocatePhysicalPages](../reference\system\xmem\functions/xmemallocatephysicalpages.md). All other references to memory are virtual addresses.
   * The hardware only works with physical addresses, and the [IDStorageQueueX::Submit](../reference\system\dstorage\interfaces\IDStorageQueueX\methods/idstoragequeuex_submit.md) function needs to walk the page table to perform the conversion from virtual to physical addresses.
 * Total size of the destination buffers
   * The virtual-to-physical conversion must be done for every memory page that's used by the title-supplied buffers.
   * The larger the title-supplied buffers are, the greater the number of pages that need to be converted.
 * Page size
   * Memory can be allocated by using either 4 KB pages, 64 KB pages, or 2 MB pages. 
   * Using 4 KB pages requires more conversions from virtual to physical addresses, because of processing a larger number of pages as opposed to 2 MB pages.
    > [!NOTE] 
    > The CPU only uses 4 KB and 2 MB pages, the 64 KB page size is converted to 16 contiguous 4-KB blocks that are used by the CPU.

These factors only exist if virtual addresses are used for the title-supplied buffers in the `EnqueueRequest` function. Using physical pages as the title-supplied buffers skips this work and results in faster performance from `IDStorageQueueX::Submit`.



### Queue size and requests in flight

The recommendation with rotational hard-drives and Win32 was to have a queue depth, or requests in flight, that were between 12 and 16. A larger queue depth wasn't beneficial, and there was significant performance reduction by using smaller queue depths.

The NVMe specification states that an NVMe drive supports multiple queues with a size of up to 65,536 entries per queue. The Xbox Series X&#124;S SSD supports this requirement, and the title can simultaneously submit thousands of requests by using DirectStorage.

With DirectStorage, the SSD can read at 2 MB/ms. You can strive for enqueuing requests for at least 2-MB worth of data every millisecond on average. With the heartbeat system, you'll want to keep a minimum of 16-MB worth of data in flight.

If a title only updates requests once a frame, it should adjust the minimum amount of data that's in flight. At 60 FPS, there are 16.6-ms worth of time between each update. During that time, the drive can read 33.2-MB worth of data. 

To keep the drive fully saturated, at least 33.2-MB of requests should be enqueued each frame. We don't recommend that you store any pending requests and only enqueue them once a frame. Instead of storing the request, immediately enqueue it to DirectStorage so that processing can begin as soon as possible.

However, if possible, enqueue more requests to act as a buffer against any possible bubbles.

Queues are circular buffers that shouldn't be continuously created and deleted for each set of reads. We recommend that you create as many of your queues during title launch and reuse them for the lifetime of the title. Constant creation and destruction of queues negatively affects the performance of DirectStorage.

We recommend that you create a queue that has a capacity of at least twice the largest expected number of requests that are in flight at the same time. 

This avoids possible stalls during enqueue while waiting for free space in the queue, and the queue should have enough capacity to handle any shifts in completion time that's caused by possible interactions with other systems in the console. 

The 2 GB/s guarantee is an average over a 250 ms window. This avoids possible stalls during enqueue while waiting for free space in the queue. <span id="_Toc40456002" class="anchor"></span>

### Real-time queues

File loading shouldn't be done in a synchronous manner, because the OS can't batch multiple requests together without dominating the CPU cost. DirectStorage is even more affected by the inherent OS overhead with its pipeline model that leads to a higher latency than Win32.

DirectStorage supports a priority that's called [DSTORAGE\_PRIORITY\_REALTIME](../reference\system\dstorage\enums/dstorage_priority.md), which reduces the latency to approximately the same levels as Win32. 

It achieves this by immediately moving requests between pipeline stages. There's no heartbeat where blocks of requests are advanced. This does double the CPU cost compared to using other queue priorities. 

However, the CPU cost for Win32 is still up to six times higher than a real-time priority queue. It's treated as high priority when weighed against other queues as shown in the following screenshot.

**Figure 8. Shows the comparison between a normal priority queue versus a real-time priority queue when using synchronous IO patterns**

![Screenshot comparing normal and real-time priority queues](dstorage-normal-vs-realtime.png)

The inherent latency with the DirectStorage pipeline model is effective in lowering the overall bandwidth. The use of a real-time queue reduces the latency, but using an asynchronous model is drastically faster for a large range of read sizes.

The higher bandwidth by using synchronous real-time against DirectStorage is based on the reuse of the staging buffer. With real-time, there's a shorter turnaround time for reuse because requests are marked as completed faster. 

There's no need to wait for the heartbeat to mark the request as complete. Marking the request complete releases its memory that's allocated from the staging buffer.

However, the real takeaway from the graph is that titles shouldn't use synchronous IO in any case. Even with real-time queues, the bandwidth difference for 32-KiB reads is 108 MB/s versus 2 GB/s. Using synchronous IO makes the drive behaves like a rotational drive.

The best use for a real-time priority queue is if it's impossible to remove all asset dependency chain systems. The title would read a *dictionary* file by using a real-time priority queue. 

When that request was complete, the requests that are generated by the dictionary can be created in one of the other three priority levels. This allows for the maximum bandwidth while still reducing overall CPU usage.

### Notification management

The recommendation for notifications is to bind them to batches so that each batch represents a related group of assets. A group of related assets might be all the data that's needed to create an entity in your title. 

With completion happening in a first-in, first-out order, as soon as the notification is complete, it's guaranteed that all assets that are required for the entity are available.

The choice between using an [ID3D12Fence](/windows/win32/api/d3d12/nn-d3d12-id3d12fence), an [IDStorageStatusArrayX](../reference\system\dstorage\interfaces\IDStorageStatusArrayX/idstoragestatusarrayx.md) entry, or a Windows Event is dependent on what the title needs. We recommend using the `ID3D12Fence` object when the data can be consumed immediately by the GPU. 

If the data needs to be processed by the CPU before it can be used, an `IDStorageStatusArrayX` entry or Windows Event is recommended.

It's possible to create a one-to-one mapping of notifications to a read request. This is done by enqueuing a status entry or fence immediately after every read request. One use-case might be for more detailed error handling in a debug build. 

There's a performance cost for reads that are smaller than 32-KiB. However, the performance cost disappears with a batch size of at least four. Also, every notification takes a slot in the queue. 

A one-to-one mapping requires a queue size that's twice the number of expected requests that are in flight.

### DirectStorage versus Win32 CPU usage

DirectStorage was designed to reduce the amount of CPU overhead from the file system. This is the time spent in the kernel and the driver as shown in the following screenshot.

**Figure 9. Shows the time spent in the kernel, measured in milliseconds for 2 GiB of data that's loaded**

![Screenshot of the time spent in the kernel](dstorage-kernel-time.png)

The time starts to converge at the larger read sizes purely because of the lower number of read requests. The critical, less than 128-KiB, sizes are when DirectStorage is beneficial. 

It's hard to see in the graph, but in those cases, DirectStorage is one-tenth the cost of Win32 in kernel time.

It's important to remember that this is only kernel time and doesn't include title time. There's savings that come from the first-in, first-out nature of completion. 

A title only needs to check one notification per batch as opposed to every read. This time is entirely dependent on the title and its batch sizes.

### Secondary considerations

With the potential of a much higher number of requests in flight, avoid creating bottlenecks in other parts of the title. The costs for the title to manage the requests could quickly overwhelm the savings that are achieved by DirectStorage.

We recommend looking at all supporting code, per request, and determine what can be minimized. Locks are often used to update managers. If locks are often used to update managers then consider going lockless as much as possible. Locks create more contention the more updates that are performed.

In addition, speculative loading requires more memory and creates new requests with each support cancellation. Consider hard limits on speculation thresholds to reduce this load.

<span id="dosanddonts"></span>
## Do's and Don'ts

Our DirectStorage recommendations and best practices are grouped into the following list of do's and don'ts.

### Do's

The pipeline model, along with the use of notifications, has several of the following *do's* for how to use DirectStorage.

 * Submit as many requests at a time as you can to DirectStorage.
   * Previously with the rotational drive in the Xbox One family the recommendation was to keep between 12 and 16 requests in flight at a time. However, this leads to poor performance when using DirectStorage. 
   * We recommend submitting as many requests as possible.
     * The drive can read at 2 MB/ms. Using the heartbeat value, have at least 16-MB worth of data in flight at a time.
     * The only limit on the number of requests in flight is the size of the queues that the title creates.
 * Submit requests in batches when using DirectStorage.
   * Assets are multiple blocks of data within the title package, and notification occurs in a first-in, first-out order which submits requests in batches.
   * Enqueue read requests for all the data that's needed to create the in-game asset, and then enqueue one `IDStorageStatusArrayX` entry or `ID3D12Fence` at the end. When the `IDStorageStatusArrayX` entry or `ID3D12Fence` is signaled, all the data that's needed for the asset is guaranteed to be available.
 * Read in 32 KiB or larger block sizes.
   * We recommend reading at least 32 KiB with each read request. Smaller reads negatively affect the overall bandwidth.
 * Size your queues correctly.
  * There's a significant penalty when a read is enqueued and the queue is full. The `IDStorageQueueX::EnqueueRequest`, `IDStorageQueueX::EnqueueStatus`, `IDStorageQueueX::EnqueueSignal`, and `IDStorageQueueX1::EnqueueSetEvent` functions must spin while waiting for a free slot. This penalty could easily result in several milliseconds.
   * We recommend approximately two times your expected maximum number of elements in the queue at any single point in time so that there's enough buffer space to handle possible variations in timing.
   * Remember the queues are circular buffers. As soon as a read is completed, its slot is available for a new request.

### Don'ts

Win32 and DirectStorage have different usage cases. Some patterns that were common in Win32 will negatively impact performance in DirectStorage. The following are *don'ts* when using DirectStorage.

 * Don't use DirectStorage with dependency chain assets.
   * The data from asset A determines the next asset that loads.
   * Because of the inherent latency that's in a single DirectStorage read, you can have a significant impact on performance by using this pattern.
   * Consider the case when waiting 8 ms for a single 512-KB read. This comes out to a bandwidth of 64 MB/s. This is the same speed as the rotational drive in an Xbox One&nbsp;X.
 * Don't fear automatic submissions.
   * Automatic-submission occurs when the number of unsubmitted requests is greater than the number of free slots in the queue.
   * Automatic-submission avoids bubbles in the pipeline. There are a significant number of ready requests that are based on the title's chosen size of the queue, so the NVMe SSD should be notified when to start processing.
   * The cost for automatic-submission is the same as a single call to `IDStorageQueueX::Submit`, which is approximately 50 Î¼s.
   * There isn't any effect on the notification of completed reads. Notifications are entirely based on the `IDStorageStatusArrayX` entry or `ID3D12Fence` markers.
 * Don't constantly create `IDStorageQueueX` objects for each batch of assets.
   * Creation of a new `IDStorageQueueX` requires at least some form of memory allocation. Just the overhead of memory allocation can be enough to affect bandwidth. Too many memory allocations and the title can't submit request fast enough to keep the NVMe SSD busy.
   * We recommend creating most of your `IDStorageQueueX` objects during title startup, as opposed to creating the objects for each batch of assets.
   * `IDStorageQueueX` objects are a circular buffer, which only have a simultaneous request limit that's equal to the size of the queue at the time of creation.
 * Don't use an `ID3D12Fence` for assets that need to be processed by the CPU first.
   * When given the choice between using an `IDStorageStatusArrayX` or an `ID3D12Fence` for notifications, use an `IDStorageStatusArrayX` entry if the assets need to be processed by the CPU before usage.
   * Usage of an `ID3D12Fence` should only be used for assets that can be immediately used by the GPU without CPU interaction.
   * The `ID3D12Fence::SetEventOnCompletion` function is a spin loop that's constantly checking the value before calling `SetEvent`. It doesn't suspend the calling thread.
 * Don't enqueue an `IDStorageStatusArrayX` entry or an `ID3D12Fence` for every read.
   * An `IDStorageStatusArrayX` entry or an `ID3D12Fence` request should be used around batches.
   * Each request takes a slot in the queue and just leads to more processing overhead. However, read errors are bound to status array entries and fence objects, and the error could be from any of the previous reads. In this case, include the extra `IDStorageStatusArrayX` entries at development time to help locate content errors.
 * Don't worry about 4-KB alignment restrictions
   * Win32 has a restriction that states that asynchronous requests are aligned on a 4-KB boundary, and they're a multiple of 4 KBs in size.
   * DirectStorage doesn't have a 4-KB alignment or size restriction. You don't have to pad your data, adding extra size to your package and internal buffers. 
   * The only alignment requirement is for compressed data which must be 16-byte aligned within the file.
   * For more information about blocked-based updates and how this might adjust your data, see the [Content Update section in Packaging updates](https://developer.microsoft.com/games/xbox/docs/gdk/packaging-updates).


## See also

[DirectStorage](../gdk-dev\console-dev\overviews\file-system/storage.md)

[Optimizing compressed content by using DirectStorage and XBTC](../gdk-dev\console-dev\overviews\file-system/storage.md)

[Analyzing DirectStorage performance](../tools\tools-console\pix/pix-directstorage.md)

Xfest 2019 talks "DirectStorage" and "Deeper into the Xbox Series X&#124;SFile System",
<https://forums.xboxlive.com/articles/96129/xfest-online-2019-archive.html>


