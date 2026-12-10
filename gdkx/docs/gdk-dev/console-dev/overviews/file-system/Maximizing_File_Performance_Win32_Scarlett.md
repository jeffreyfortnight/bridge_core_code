---
author: M-Stahl
title: "Maximizing File Performance on Xbox Series X&#124;S"
description: "Describes how to get the best performance for the file system by using the Win32 APIs on Xbox Series X&#124;S."
kindex: Maximizing File Performance on Xbox Series X&#124;S
ms.author: afarrier
ms.topic: article
edited: 01/06/2021
ms.date: '08/01/2022'
permissioned-type: private
---

# Maximizing File Performance on Xbox Series X&#124;S

This topic shows real-world data on what type of performance you can get by using several methods to load data
on the Xbox Series X&#124;S NVMe SSD by using the Win32 File IO API. Long load times can annoy and frustrate users. They want to play your game as quickly as possible.
Maximizing file-loading performance can have a drastic effect on the
enjoyment of your game.  

For information about the new options that are available in Xbox Series X&#124;S, see [DirectStorage](./storage.md) and [DirectStorage Usage and Internal Details](../features\console\storage\directstorage/directstorage-white-paper.md).

## Contents

[Introduction](#introduction)

[Loading data](#loading-data)

[Caching](#caching)

[Access time](#access-time)

[Throughput](#throughput)

[NVMe SSD considerations](#unique-nvme-ssd)

[Notifications](#notifications)

[Recommendations](#recommendations)

[Summary](#summary)

## Disclaimer

All the numbers in this topic use the industry-standard notation
to differentiate between Base-10 and Base-2 numbers. Base-2 numbers use
the kibibyte (KiB) or mebibyte (MiB) notation. Base-10 numbers use the
SI prefix, kilobyte (KB) or megabyte (MB).

 * 1 MB is equal to 1,000,000 bytes
 * 1 MiB is equal to 1,048,576 bytes

<span id="introduction"></span>

## Introduction

You can use several different methods when using Win32 to load data from
the NVMe SSD in Xbox Series X&#124;S. In this topic, we show real-world data
on what type of performance you can get by using each of the methods. We
realize that making some of the changes that we recommend can have a
significant effect on your schedule. Using this data, you can make an informed
decision about what changes to make in your title to achieve the maximum
performance from the Microsoft GDK Game OS file system and Xbox hardware in relation
to your schedule.

All the data for this topic was obtained by using an encrypted
packaged build that was created by the [makepkg](../features\common\packaging\deployment/makepkg.md) tool with the test
encryption key. You should use this method for all loading tests because
it most closely matches the user experience. Use of [overlays](../tools\tools-console\commandlinetools/xbapp.md)
allows easy replacement of key files such as the executable. This allows
rapid iteration time by avoiding a full rebuild of the package from
something like a simple code change.

<span id="loading-data"></span>

## Loading data

Using Win32, there are two ways to load data from the hard drive. The first
way is a blocking load where a single request is made, and the [ReadFile](/windows/win32/api/fileapi/nf-fileapi-readfile)
call doesn't return until the data is available. The second way is to
use asynchronous IO where there are multiple requests in flight at a
time.

### Blocking loads

*Blocking loads* are defined as any call to the operating system to load data from a
file where the calling thread is blocked until the load finishes. 

A prime example of a blocking load is by using the C++ Standard Library
functions [fopen](/cpp/c-runtime-library/reference/fopen-wfopen), [fread](/cpp/c-runtime-library/reference/fread), and [fclose](/cpp/c-runtime-library/reference/fclose-fcloseall). In this example, the caller
must wait for [fread](/cpp/c-runtime-library/reference/fread) to finish loading the data before they can
continue. This pattern is generally seen in titles that are
cross-platform because these functions exist on all platforms. The
problem is that using these functions produces the slowest load
times.

The second example where blocking loads happen is by using [CreateFile/CreateFile2](/windows/win32/api/fileapi/nf-fileapi-createfile2) and
[ReadFile](/windows/win32/api/fileapi/nf-fileapi-readfile) without using the `FILE\_FLAG\_OVERLAPPED` flag with
[CreateFile/CreateFile2](/windows/win32/api/fileapi/nf-fileapi-createfile2) along with a correct [OVERLAPPED](/windows/win32/api/minwinbase/ns-minwinbase-overlapped) structure with
[ReadFile](/windows/win32/api/fileapi/nf-fileapi-readfile).

> [!NOTE]
> During the blocking load, any read operations from the same file by other threads are blocked as well. Even though the reads are coming from different threads they do not operate in parallel.

### Asynchronous loads

*Asynchronous loads* are defined as using overlapped IO where more than
one request is being processed by the operating system at the same time.
The term for how many requests are in flight is *queue depth*. In
general, it's preferable to keep the queue depth as high as possible.
This gives more information to the hardware to help it to optimize for
better bandwidth. Keeping the queue depth high also helps avoid
bubbles. There's always work that can be done by the hard drive.

> [!NOTE]
> The performance when using overlapped IO with a queue depth of one
is the same as performing blocking loads. This should be avoided when
possible.

Create fully asynchronous loads by using the
`FILE\_FLAG\_OVERLAPPED` and `FILE\_FLAG\_NO\_BUFFERING` flags when
opening the file with [CreateFile/CreateFile2](/windows/win32/api/fileapi/nf-fileapi-createfile2), and then use a unique
[OVERLAPPED](/windows/win32/api/minwinbase/ns-minwinbase-overlapped) structure for each request that's still in flight by using [ReadFile](/windows/win32/api/fileapi/nf-fileapi-readfile).

<span id="caching"></span>

## Caching

Two levels of file cache are used by the Microsoft GDK Game OS. The size of
each cache is indirectly controlled by the title.

### Xbox game cache

Xbox One&nbsp;X and Xbox Series X allow a title to choose how much memory
is available during gameplay. This is done by setting the
`XboxOneXTitleMemory` or
`XboxAnacondaTitleMemory` fields in the *Microsoft.config* file.
When these fields are set to `Standard`, less memory is available to
the title. However, the unused memory is used for the *Xbox game cache*, which functions similarly to the regular Windows file
cache.  When an Xbox Series S title uses `XboxLockhartTitleMemory` setting `Standard` the system instead uses the additional 
memory to ensure title suspension is not necessary when invoking some system services like the web browser. 

If your title doesn't need all the memory that's provided by `Advanced`, we
recommend that you set the memory configuration to `Standard`. This allows for
a higher bandwidth, especially on rotational hard drives or when reloading
previously loaded data.

This cache is used no matter what type of Win32 file operations are
being performed. Even if the file is opened with the
`FILE\_FLAG\_NO\_BUFFERING` flag, the Xbox game cache is still used to increase
performance.

> [!NOTE]
> The Xbox game cache doesn't exist on a Development Kit. This cache is
only in use on retail consoles. This allows you to develop against a
worst-case scenario.

### File caching

The Microsoft GDK Game OS on the console includes the normal Windows file cache system
that exists on the desktop (Windows PC). This means that all unallocated memory in the
title partition can be used to help cache file access. How much benefit your
title can see from the file cache depends on how much memory your
title uses for itself. The Windows file cache dynamically adjusts its
size so that it won't interfere with title memory usage&mdash;it only
uses what's currently free.

When the `FILE\_FLAG\_NO\_BUFFERING` flag is used, the cache is
bypassed for that particular file. With asynchronous file reads, it can
be beneficial to use `FILE\_FLAG\_NO\_BUFFERING` because it removes memory
copies in and out of the cache. The driver can write the data from the
hard drive directly into the title-supplied buffer. If the title read patterns
would gain no benefit from the cache, using
`FILE\_FLAG\_NO\_BUFFERING` results in better performance.

In the following numbers, the file cache has been disabled for all
tests with the `FILE\_FLAG\_NO\_BUFFERING` flag. The main reason for
this is that the effect of the file cache is dependent on free memory,
and the amount of free memory is dependent on the title. By bypassing
the cache, more consistent numbers can be created that would match the
worst case. Titles that have available free memory that can be used by
the cache would see a faster loading time.

<span id="access-time"></span>

## Access time

The root cause of most file performance problems is the initial time to start reading from the hard drive. This is the time it takes for the hardware to respond as
well as the overhead of the operating system.

Xbox Series X&#124;S replaces the rotational hard drive that's used in the Xbox One family with an NVMe SSD. The change to an NVMe SSD removes the following two major
hindrances with the previous rotational hard drive.

* The NVMe interface has a higher bandwidth than the previous SATA
    interface.

* The SSD has no moving parts, removing seek times that are common to
    rotational hard drives.

Even with the removal of seek times, you still need to consider an access cost. Each read request has a certain amount of
overhead from the operating system itself. With larger read sizes, the
overhead becomes smaller in relation to the total time that's needed to load
the data. With multiple requests in flight, the operating system can also
coalesce requests to amortize the overhead across several reads.

On Xbox Series X&#124;S, converting from a 4-KiB read size to a 128-KiB read
size decreases loading times by nine times for random locations on the hard drive.
With the removal of seek times, there's no benefit to reading from
sequential versus random locations with synchronous load. However, there's
a benefit to reading from random locations and certain read sizes. More
details are covered in the bandwidth sections later in this topic.

### Resolution

The way to resolve the issue of access time is to reduce the number of
read calls, which means reading in larger sizes. An alternate solution is to convert to [DirectStorage](./storage.md), which was designed to handle large numbers of reads with minimal CPU overhead while still achieving the bandwidth guarantees.

#### Reduce read calls

Requesting larger amounts of data per read call directly lowers the
number of read calls (figure 1). This directly reduces the total time spent in
general read overhead.

**Figure 1.   Performance increase from larger read size and random
locations on the hard drive**

![Screenshot of a graph that shows performance increases from larger read size and random locations on the hard drive](max-file-blocking-delta.png)

Figure 1 shows that the performance increases as the size of the
reads increase. For example, the difference in time between 8-KiB reads
and 1024-KiB reads is almost 28 times faster on Xbox Series X&#124;S. On
it, the overhead of Win32 becomes less of a factor as more
time is spent reading from the hard drive versus the time spent by the CPU that's
processing the request.

#### Asynchronous

The best solution to decreasing loading times is to switch to
asynchronous read calls. This is done by using the
`FILE\_FLAG\_OVERLAPPED` flag with [CreateFile/CreateFile2](/windows/win32/api/fileapi/nf-fileapi-createfile2) along with a unique
[OVERLAPPED](/windows/win32/api/minwinbase/ns-minwinbase-overlapped) structure for each [ReadFile](/windows/win32/api/fileapi/nf-fileapi-readfile) call that's in flight.

When performing asynchronous read calls, you should use the `FILE\_FLAG\_UNBUFFERED`
flag. This allows fully asynchronous operations but adds
one major requirement: the read location and size must be aligned
to a multiple of 4 KiB. Depending on access patterns, some titles can see
higher performance with 4-KiB alignment, but this isn't true in a lot
of cases. We recommend that you at least align the
destination memory on at least a 16-byte alignment because that's the
alignment required to use hardware decompression.

The main benefit from using asynchronous IO is that you can have more
than one request in flight at a time (the queue depth). The hard drive 
reorders all requests in flight and possibly merges adjacent requests into
one request to the hardware.

The first step is usually to convert to using asynchronous IO but only
keeping one request in flight at a time. This requires ensuring that
all read requests are following the rules for alignment. In this case,
the [ReadFile](/windows/win32/api/fileapi/nf-fileapi-readfile) call is immediately followed by a
[WaitForSingleObject](/windows/win32/api/synchapi/nf-synchapi-waitforsingleobject) call on an event used in the [OVERLAPPED](/windows/win32/api/minwinbase/ns-minwinbase-overlapped)
structure. This makes the entire process act like a blocking load for
the rest of your engine. It's possible to spin by using
[HasOverlappedIoCompleted](/windows/win32/api/winbase/nf-winbase-hasoverlappediocompleted). However, this doesn't fully mimic the
behavior of synchronous IO because the thread doesn't suspend during
the read operation.

The gains from making this conversion are almost nonexistent. This is
because of the inability for the hard drive to reorder and merge requests. The
hardware and operating system only know about one read request at a
time. This is the same behavior as using blocking reads. However, this
is an important step to ensure that the rest of the title's IO code can
handle the 4-KiB alignment requirement.

Asynchronous operations start to show significant
improvements in loading times when the number of simultaneous
requests in flight is increased. In this case, the hard drive has more
information to reorder and merge requests to reduce access times.

Previously we recommended that the number of requests in flight for a rotational
hard drive was in the 16&ndash;20 range. Our recommendation for the SSD has
changed to as many as reasonably possible. The title should attempt to
maintain at least eight requests in flight (figure 2). However, there's no benefit from
holding requests back. In some cases, this could be detrimental.

**Figure 2.   Performance increase from using asynchronous IO with a queue
depth of eight**

![Screenshot of a graph that shows a performance increase from using asynchronous IO with a queue depth of eight](max-file-async-vs-sync.png)


The graph in figure 2 shows the performance gain when there's a maximum of eight
requests in flight at one time. The gain starts to level off as the read
sizes get larger versus using blocking IO. This is primarily because of the
overall lower number of requests for the same total amount of data in
both tests. The gain at the lower read sizes is from the larger data set
that the hard drive has available to optimize for the file load order.

The plateau between 64 KiB and 256 KiB is interesting. Both asynchronous
and synchronous read patterns are improving. However, asynchronous is
improving more than three times faster than the synchronous pattern. The hard drive
has enough data to keep constantly busy, unlike with a synchronous
pattern where the hard drive constantly stalls waiting for a new request.
This is also around the point that the general overhead from the OS starts to
become the smaller value in the total cost to read data from the hard drive.

<span id="throughput"></span>

### Throughput

The previous section covered the gain between the different methods to
load files, but you need to know the actual megabytes per second that can be
achieved.

Xbox Series X&#124;S provides a guarantee of 2 GB/s over any 250 ms window.
However, this guarantee is both an upper bound and a lower bound. The
work being done by the OS can change from one frame to the next and is
entirely out of the control of the title. Because of this, a choice was
made to cap the bandwidth seen by the title to 2 GB/s. SSDs also
naturally wear out over time and can get slower as they age. The title
sees a consistent bandwidth, no matter what the OS is doing or the
age of the console.

<span id="throughput-blocking"></span>

#### Blocking

The worst performance comes from using blocking IO (figure 3). There's no ability
for the SSD to merge requests, and the full read overhead needs to be
paid for with each read. The hard drive stalls between each read request,
waiting for the next request from the title.

**Figure 3.   Throughput by using blocking reads and random locations on Xbox Series X&#124;S**

![Screenshot of a graph that shows throughput by using blocking reads and random locations on Xbox Series X&#124;S](max-file-sync-bw.png)

There's some difference between sequential and random at various read
sizes. Parts of this are because of the geometry of the hardware. However,
the key principle is the low bandwidth. The differences at the 128-KiB
size is approximately 368 MB/s versus approximately 472 MB/s. This bandwidth is well below the
2 GB/s guarantee. It isn't until the title is reading in the 8-MiB block
range that it can achieve 2 GB/s. The hard drive can only see one request at a
time and is constantly stalling, waiting for a new request. Requests
can't be grouped together to amortize the OS overhead.

<span id="throughput-async"></span>

#### Asynchronous

The best performance comes from using asynchronous read operations (figure 4).

Previously the number of requests in flight that we recommended for a rotational
hard drive was in the 16&ndash;20 range. However, the SSD in Xbox Series X&#124;S has
a much larger hardware queue and can handle more than the 32-entry limit
of the rotational hard drive in Xbox One. The SSD can handle thousands of
requests in flight at the same time. We recommend that you have as many
requests in flight as possible. There's no benefit from feeding
requests to the hard drive in small amounts at a time, and it can hurt overall
performance. We recommend that at least eight requests should
be in flight at a time to keep the hard drive constantly busy.

**Figure 4.   Throughput asynchronous versus synchronous with random locations
on Xbox Series X&#124;S**

![Screenshot of a graph that shows throughput asynchronous vs. synchronous with random locations on Xbox Series X&#124;S](max-file-bw-async-vs-sync.png)


With the removal of seek time and the lower OS overhead for overlapped
reads, the throughput for 128-KiB reads goes from 368 MB/s to 1,350
MB/s. With the larger 256-KiB reads, it's possible to get close to the
maximum hard drive performance. Synchronous reads at this size could only
achieve 509 MB/s.

There's an interesting phenomenon when using overlapped IO in relation
to sequential versus random access patterns (figure 5). For the smaller read sizes,
random access is faster than sequential.

**Figure 5.   Bandwidth comparing asynchronous sequential versus random read
patterns**

![Screenshot of a graph of bandwidth comparing asynchronous sequential versus random read patterns](max-file-async-seq-vs-random.png)

Without going into too much detail, this is primarily because of how SSDs
work. Internally, they are a collection of memory "banks" where the hard drive
can read from multiple banks in parallel. However, if the hard drive needs to
perform several reads from the same bank, it must process those serially.
With random access patterns, there's a higher likelihood of reading from
multiple banks at the same time, allowing more reads to happen in
parallel. Sequential reads would be going to the same bank for several
requests, which is slower because of the serialization. This difference
disappears at the larger read sizes where the size of the read is going
to be spread across multiple banks, allowing more operations to happen in
parallel.

<span id="unique-nvme-ssd"></span>

## Unique NVMe SSD considerations

The SSD in Xbox Series X&#124;S has some unique considerations when compared
with the previous rotational hard drives. There's a minimum amount of
overhead required per read call. With a rotational hard drive, this cost was
relatively minor. The cost of physically reading the data from the
hardware was much higher. However, with the SSD, these overhead costs can
become relatively significant.

The time for one asynchronous call to [ReadFile](/windows/win32/api/fileapi/nf-fileapi-readfile) is approximately 20 us. In that
time, the SSD can read approximately 40 KiB of data. With only one CPU core
submitting requests, it's not possible to saturate the hard drive and achieve
maximum bandwidth with requests smaller than 40 KiB. With blocking IO,
the overhead of [ReadFile](/windows/win32/api/fileapi/nf-fileapi-readfile) also needs to include the overhead of a
context switch while the thread waits for the read to complete. The
overhead from a context switch adds about another 10 us to the overhead.

**Figure 6.   Throughput by using synchronous reads for both sequential and
random locations**

![Screenshot of a graph that shows throughput by using synchronous reads for both sequential and random locations](max-file-sync-bw.png)

The bandwidth when using synchronous IO clearly shows the minimum
overhead that's caused by the file system. The hard drive is constantly stalling,
waiting for the next request. It's not actually possible to saturate the hard
drive until the read sizes are at least 8 MiB in size. When using
asynchronous IO, there's enough buffer from multiple requests to keep
the hard drive busy while the title makes more requests.

### Larger queue depth

Our recommendation for the rotational hard drive in the Xbox One family was a
queue depth in the 16&ndash;20 range. Our recommendation changes for Xbox Series X&#124;S. The hard drive can achieve maximum bandwidth at a lower queue
depth. However, there's no penalty for using a higher queue depth. Our
recommendation is to keep the queue depth as high as possible. This
lowers the average overhead per read call as time is amortized across
all the reads and gives the hard drive more data to rearrange and/or merge
reads for the maximum performance.

**Figure 7.   Throughput between various queue depths on Xbox Series X&#124;S**

![Screenshot of a graph that shows throughput between various queue depths on Xbox Series X&#124;S](max-file-async-bw.png)

In figure 7, with a queue depth of only four, there's some loss of
bandwidth until the title gets requests at least 512 KiB in size. This
is primarily because of not enough buffer in the number of requests in
flight to handle possible variations in the bandwidth, which can cause
stalls. The bandwidth guarantee is over a 250 ms window, and one request might
go long. However, that means the next might go faster than expected and
quickly empty the queue. After the title has at least eight requests in
flight at the same time, there's enough buffer in the queue to absorb the
fluctuations.

<span id="notifications"></span>

## Notifications 

When the hardware completes a read from the disk the driver needs to notify the title of the completion. The notification happens through an Asynchronous Procedure Call (APC) that the driver queues on the thread that called ReadFile. The APC updates the results of the read for the kernel and can also signal an Event, signal the file handle, unblock the thread using a synchronous ReadFile call, or various other signaling methods the I/O layer supports. Since the APC is executed on the same thread that called ReadFile it will execute at the same priority as that thread. This means if a low priority thread calls ReadFile, the completion notification can be preempted by a higher priority thread. The recommendation is to make the call to ReadFile from a thread that won't be significantly delayed by a higher priority thread preempting it.

<span id="recommendations"></span>

## Recommendations 

Our recommendations can be summed up as follows.

* Reduce the operating system overhead.
  * Every call has a minimum amount of time to be processed.
  * Fewer and/or larger reads as opposed to many smaller reads.
  * By their nature, larger reads reduce the relative operating system overhead.
  * Consecutive multiple requests can be merged by the operating system. This allows the cost to be amortized.
* Use asynchronous IO with multiple requests in flight at the same time so that the hard drive can reorder them to minimize seek time.
  * On Xbox Series X&#124;S, target a queue depth of at least eight.
  * If possible, increase the queue depth as much as reasonable for your title.

<span id="summary"></span>

## Summary

You can use a variety of ways to load data from the Xbox Series X&#124;S NVMe
SSD that can result in performance differences. We showed that it's
preferable to use asynchronous IO and larger read sizes. By keeping
this data in mind, you can make the most of the performance
characteristics of the Microsoft GDK Game OS file system on Xbox Series X&#124;S. 

For more information, see [DirectStorage](./storage.md). It allows lower CPU overhead as well as direct access to hardware decompression.


