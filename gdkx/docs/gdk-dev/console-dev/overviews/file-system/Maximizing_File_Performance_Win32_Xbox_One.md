---
author: M-Stahl
title: "Maximizing File Performance on Xbox One"
description: "Describes how to get the best performance for the file system by using the Win32 APIs on Xbox One."
kindex: Maximizing File Performance on Xbox One
ms.author: afarrier
ms.topic: article
edited: 12/31/2020
ms.date: '08/01/2022'
permissioned-type: private
---

# Maximizing File Performance on Xbox One

This topic shows real-world data on what type of performance you can get by using several
methods to load data from the Xbox One and Xbox One&nbsp;X hard drives. Long load times can annoy and frustrate users. They want to play your game as quickly as possible.
Maximizing file-loading performance can have a drastic effect on the
enjoyment of your game. 

For details about the NVMe SSD in Xbox Series X&#124;S, 
see [Maximizing File Performance on Xbox Series X&#124;S](./Maximizing_File_Performance_Win32_Scarlett.md).

## Contents

[Introduction](#introduction)

[Loading data](#loading-data)

[Caching](#caching)

[Xbox One&nbsp;X](#xbox-one-x)

[Access time](#access-time)

[Throughput](#throughput)

[Xbox One&nbsp;X Dev Kit](#xbox-one-x-dev-kit)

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
the Xbox One hard drive. In this topic, we show real-world data on what
type of performance you can get by using each of the methods. We realize
that making some of the changes that we recommend can have a significant
effect on your schedule. Using this data, you can make an informed decision
about what changes to make in your title to achieve the maximum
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

Using Win32, there are two ways to load data from the hard drive. The first way
is a blocking load where a single request is made, and the
[ReadFile](/windows/win32/api/fileapi/nf-fileapi-readfile) call doesn't return until the data is available. The
second way is to use asynchronous IO where there are multiple requests
in flight at a time.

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
> The performance when using overlapped IO with a queue depth of 1
is the same as performing blocking loads. This should be avoided when
possible.

Create fully asynchronous loads by using the
`FILE\_FLAG\_OVERLAPPED` and `FILE\_FLAG\_NO\_BUFFERING` flags when
opening the file with [CreateFile/CreateFile2](/windows/win32/api/fileapi/nf-fileapi-createfile2), and then use a unique
[OVERLAPPED](/windows/win32/api/minwinbase/ns-minwinbase-overlapped) structure for each request by using [ReadFile](/windows/win32/api/fileapi/nf-fileapi-readfile) that's still in flight.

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

<span id="xbox-one-x"></span>

## Xbox One&nbsp;X

Xbox One&nbsp;X includes improvements to the hardware and the underlying file
system to increase performance. You'll see these increases in the
bandwidth numbers that are shown in this topic. However, it's important to follow
the same best practices as previously mentioned to achieve maximum performance in
reading your title. If it loads fast on Xbox One, it loads faster on
Xbox One&nbsp;X.

The Xbox One&nbsp;X Dev Kit also includes an SSD to greatly reduce daily
iteration times. These numbers are also included in the tests. But as
you would expect, the bandwidth for the SSD is drastically higher than for
the rotational hard drive. When finalizing your loading code, it's important
to test it on the rotational hard drive. This is done by installing your title
package on the retail hard drive by using the `/Drive:retail` flag with the
`xbapp install` command.

<span id="access-time"></span>

## Access time

The root cause of all file loading problems is the time that's needed for the
hard drive head to move from one location on the platter to another
location. This makes the time seem small by comparison for reading in the data after
the head is in the correct location. Average access times are measured
in milliseconds for a typical physical hard drive such as the hard drive in
the Xbox One console. This means that each blocking read call
takes, on average, several milliseconds at a minimum.

For comparison on Xbox One, converting from a 4-KB read size to a 128-KB
read size decreases loading times by 30 times for random locations on the
hard drive. The larger read size results in fewer reads and thus fewer seeks
for the same total data read.

If it's possible to convert to 128-KB read sizes and place the data
sequentially in your package, the decrease in loading times could be up
to 200 times. Placing the data sequentially has the added benefit of reducing
the average distance that the head must move. This reduces the average
seek times.

### Resolution

The issue with seek times can be resolved in several ways. They depend on your engine
architecture and the time you're willing to commit to updating it.

#### Caveat

In all the presented data, there appears to be some anomalies in the
graphed results. For example, a spike on the time to read data. Those
cases are because of the random nature of the data read locations that are used in
the test. This was done to try to simulate each title having different
patterns in how it reads data. The numbers provided are guidelines
to show general trends. You should always try several different numbers
for read size and queue depth with your title to find the optimal
parameters.

#### Reduce read calls

Reading in larger amounts of data per read call directly lowers the
number of read calls. This directly reduces the number of seeks
because there's only one seek per read call.  

The graph in figure 1 shows that the performance drastically improves as the size
of the reads increases. For example, the 512-KB reads are almost 90
times faster than 4-KB reads. This is directly related to the reduction
in the number of read calls.  

**Figure 1.   Performance increase from larger read size and random
locations on a hard drive**  

![Screenshot of a graph that shows performance increases from a larger read size and random locations on a hard drive](max-file-blocking-delta-xbox-one.png)

The gains aren't as pronounced on the SSD or the Xbox One&nbsp;X hard drive.
This is because of the overall increase in throughput for these devices.
The gain comes more from the reduced overhead in the operating system,
because of the reduced number of requests.

#### Sequential access

If the data that's needed for each read call is located sequentially from the
previous read call, the head on the hard drive needs to move only the
minimum amount. This results in a dramatically lower average seek time,
decreasing overall load times.

A common performance trick is to sort a title's file access that's based on
location in the package. This creates a semi-sequential read order.
There's still a random offset between each call. This produces a
reasonable performance increase on Xbox One but only for lower read sizes.

The gain starts to level off around 64-KB reads (figure 2). This is still because of the
reduction in the number of reads, which is already lowering the number
of seeks. With the lower number of seeks, the difference starts to
become noise in the system. The total variance gained by this method is
lower because there are fewer reads.

**Figure 2.   Performance increase from sorting read locations**

![Screenshot of a graph that shows a performance increase from sorting read locations](max-file-random-vs-seq-random-xbox-one.png)

Xbox One&nbsp;X sees more gain from this pattern because of tighter packing
of the tracks on the rotational hard drive. This causes an overall decrease in
the amount of head movement from one location to another, resulting in lower
seek times.

If the layout on the hard drive can match the true read order of data with no
gaps between locations, you can also receive a significant performance
increase.  

The graph in figure 3 shows the difference between reading random
locations. Truly sequential locations can be significant for smaller
read sizes. The larger read sizes don't have as much of a gain because
the data is already sequential for each read call. The real gain in
these cases comes from the much smaller seek times in relation to random
locations throughout the hard drive.  

**Figure 3.   Performance increase from using true sequential read
locations**  

![Screenshot of a graph that shows a performance increase from using true sequential read locations](max-file-random-vs-seq-xbox-one.png)

#### Asynchronous

The best solution to decreasing loading times is to switch to
asynchronous read calls. This is done by using the
`FILE\_FLAG\_OVERLAPPED` flag with [CreateFile/CreateFile2](/windows/win32/api/fileapi/nf-fileapi-createfile2) along with a unique
[OVERLAPPED](/windows/win32/api/minwinbase/ns-minwinbase-overlapped) structure for each [ReadFile](/windows/win32/api/fileapi/nf-fileapi-readfile) call that's in flight.

When performing asynchronous read calls, you should use the `FILE\_FLAG\_UNBUFFERED`
flag. This allows fully asynchronous operations but adds
one major requirement: the read location and size must be aligned
to a multiple of 4 KiB. There isn't a requirement on the alignment for
the destination. However, in some cases, a title can have some performance
increase if the destination is also aligned to 4 KiB.

The main benefit from using asynchronous IO is that you can have more
than one request in flight at a time (the queue depth). The Xbox One hard
drive reorders all requests in flight. This automatically minimizes seek
times that are based on the location of the head in relation to the location of
the data on the hard drive.

The first step is usually to convert to using asynchronous IO but only
keeping one request in flight at a time. This requires ensuring that
all read requests are following the rules for alignment. In this case,
the [ReadFile](/windows/win32/api/fileapi/nf-fileapi-readfile) call is immediately followed by a
[WaitForSingleObject](/windows/win32/api/synchapi/nf-synchapi-waitforsingleobject) call on the event that's used in the [OVERLAPPED](/windows/win32/api/minwinbase/ns-minwinbase-overlapped)
structure. This makes the entire process act like a blocking load for
the rest of your engine. It's possible to spin by using
[HasOverlappedIoCompleted](/windows/win32/api/winbase/nf-winbase-hasoverlappediocompleted). However, this doesn't fully mimic the
behavior of synchronous IO because the thread doesn't suspend during
the read operation.

The gains from doing this conversion are almost nonexistent (figure 4). This is because
the number of seeks is the same and because Xbox One can't reorder the
requests. The Xbox One hardware knows about only one read request at a
time.

**Figure 4.   Switch from blocking to asynchronous with a queue depth of 1**

![Screenshot of a graph that shows switching from blocking to asynchronous with a queue depth of 1](max-file-async-vs-sync-xbox-one.png)

The gains on the SSD come from the reduced overhead in the operating
system for asynchronous IO. Blocking IO requires extra copies to get
the final data into the correct position. This overhead isn't seen from
rotational hard drives because of the drastically increased cost to read from
them.

Asynchronous operations start to show significant improvement in loading
times when the number of requests in flight is increased. In this case,
the Xbox One hard drive has more information to use to reorder the
requests to reduce seek times.

The graph in figure 5 shows that the gain for 4-KB reads goes from
nonexistent to 1.3 times faster. In the attached raw data, this is only a change from approximately 190 KB/s to approximately 220 KB/s for the 4-KB
read size.

**Figure 5.   Doubling the queue depth from 1 to 2 on asynchronous reads**

![Screenshot of a graph that shows doubling the queue depth from 1 to 2 on asynchronous reads](max-file-async2-vs-sync-xbox-one.png)

A good number of requests to have in flight is in the 16&ndash;20 range.
The Xbox One hard drive has space for 32 requests in its command queue.
The 16&ndash;20 range allows room for any potential system requests to sit
in the queue at the same time. Overall, this provides the maximum amount
of usable information, so the hard drive can reorder requests to
minimize the amount of seeking. In general, the gains start to
level off with a larger queue depth.

The drop in performance increases as the read size increases is because of
the overall reduction in the number of reads. The larger read sizes are
already getting the benefit of the data being more sequential on the
hard drive.

The graph in figure 6 shows the performance gain when there's a maximum of 16 requests
in flight at a time. The gain has started to level off at slightly
over a twofold improvement over using blocking IO. As the previous test in figure 5
shows, there's a drop in the performance increase as the read size
increases. This is primarily because of the lower number of requests overall
for the same total amount of data in both tests. The gain at the lower
read sizes is from the larger data set that Xbox One must optimize for
the file load order.

**Figure 6.   Recommended queue depth of 16 requests in flight**

![Screenshot of a graph that shows the recommended queue depth of 16 requests in flight](max-file-async16-vs-sync-xbox-one.png)

One final test is to give Xbox One as much data as possible by
increasing the number of requests in flight to the maximum amount. In
this case, all reads needed to load a level are known ahead of time. The title requests all the data at the same time.

The numbers in figure 7 are better than the numbers when the maximum queue depth was
only 16 requests. The bandwidth could increase slightly as the depth
increased in size, but the resource pressure on the system increased as
well. There's also a gating factor: a limit of 32 entries in the
command queue on the hard drive. This means that it can support a maximum of
32 requests at a time for reordering. These 32 requests are also shared with any
other requests that are coming from the operating system&mdash;for example, reading
from the file allocation table. These tests have zero contention from
other sources, which accounts for the higher perceived gain. In retail,
however, there's increased contention from other systems such as
connected storage. Therefore, we recommend maintaining about 16
requests in flight at a time. We've found it to be a good tradeoff with
operating system work and title resource limits.

**Figure 7.   Maximum queue depth on asynchronous reads**

![Screenshot of a graph that shows the maximum queue depth on asynchronous reads](max-file-async-max-vs-sync-xbox-one.png)

> [!NOTE]
> In these tests, the queue depth could reach almost 19,000
in flight at a time. The title code was required to slightly reduce the number of requests in flight because of resource limits on Xbox One for various internal objects.

<span id="throughput"></span>

### Throughput

The previous sections covered the gain between the different methods to
load files, but you need to know the actual megabytes per second that can be
achieved. With all the data presented, keep in mind that we
guarantee only an average throughput of 40 MB/s over any two-second
window. This means that if your title gets only 20 MB/s for one second,
the next second it gets 60 MB/s. All captures were performed when
there was no contention on the hard drive from other applications such
as the system OS. This represents the optimal performance, where you
could see times greater than the promised 40 MB/s.

Because of improvements in the hardware and software, Xbox One&nbsp;X consoles
have a higher minimum bandwidth guarantee: 60 MB/s over any two-second
window.

#### Caveat

In all the presented data, there appears to be some anomalies in the
graphed results. For example, a spike in throughput. Those cases are because of the random nature of the data read locations. This was done to try to
simulate each title having different patterns in how it reads data. The
numbers provided are all a guideline to show general trends. You should
always try several different numbers for read size and queue depth with
your title to find the optimal parameters.

#### Blocking

The worst performance comes from using blocking IO from random
locations in your data files (figure 8).

**Figure 8.   Throughput by using blocking reads and random locations**

![Screenshot of a graph that shows throughput by using blocking reads and random locations](max-file-block-bandwidth-xbox-one.png)

The throughput from using 4-KB reads is only 190 KB/s on Xbox One and 200
KB/s on Xbox One&nbsp;X. This means that it would take a little over an hour to
load 1 GB of data for a level. The throughput starts to increase
drastically as the read sizes get larger. The gains are all coming from
the lower number of seeks because of the lower number of read requests.

As expected, the numbers for the SSD go off the chart very quickly. They
go to a maximum of 392 MB/s.

The final numbers for blocking reads are seen if the title can perform
true sequential reads with a zero offset between each read location.

In figure 9, the 4-KB read size has gone from 190 KB/s for truly random to
3.14 MB/s on Xbox One. Xbox One&nbsp;X is faster at 3.97 MB/s. We've finally
broken the one-hour mark for loading times. In this case, it's down to
slightly over 5 minutes.

**Figure 9.   Throughput by using blocking reads and true sequential locations**

![Screenshot of a graph that shows throughput by using block reads and true sequential locations](max-file-block-seq-xbox-one.png)
#### Asynchronous

The absolute best performance comes from using asynchronous read
operations. We recommend that the number of requests in flight at a time is in
the 16&ndash;20 range. Below that range, the performance isn't as
optimal, and the gain starts to level off above those numbers. However,
the larger read sizes don't need as many requests in flight to achieve their
peak. Again, you must measure against your title access pattern for the
best number. However, staying with the 16&ndash;20 range is safe.  

The performance difference between asynchronous and
blocking reads is very measurable (figure 10). The throughput when using blocking
reads at random locations for 256-KB read sizes was 10 MB/s on Xbox One.
The throughput for the same asynchronous reads, with 16 in flight, goes
to 19 MB/s. This is almost a twofold improvement in read performance.
Xbox One&nbsp;X shows the same relative performance gains.

**Figure 10.   Throughput by using asynchronous reads and random locations with
16 requests in flight at a time**  

![Screenshot of a graph that shows throughput by using asynchronous reads and random locations with 16 requests in flight at a time](max-file-async-random-16-xbox-one.png)

The next step was to create the random read requests in sorted order that are
based on location (figure 11). This minimizes the seek distance between reads. The
operating system reorders the inflight requests, but it only has a
certain size window to see all the requests that are based on how many requests
you give it.

**Figure 11.   Throughput by using asynchronous reads and sorted random
locations with 16 requests in flight at a time**

![Screenshot of a graph that shows throughput by using asynchronous reads and sorted random locations with 16 requests in flight at a time](max-file-async-rand-seq-16-xbox-one.png)

In this case, the change to blocking sorted random reads at 256-KB read
size goes from 10 MB/s to 21 MB/s on Xbox One. This is because of the
window of requests that Xbox One has showing data that's physically
located nearby. This is the same relative performance gain as seen when
using truly random locations.

The supreme achievement comes from using truly sequential read locations
with asynchronous read operations (figure 12). In this case, the maximum throughput
starts at the 64-KiB read size mark, achieving about 110 MB/s
for Xbox One. The throughput for blocking reads at this size was only 36
MB/s for true sequential locations. This is also a crossover
point for the Xbox One&nbsp;X hard drive, where it goes to greater than 132
MB/s.

**Figure 12.   Throughput by using asynchronous reads and sequential locations
with 16 requests in flight at a time**

![Screenshot of a graph that shows throughput by using asynchronous reads and sequential locations with 16 requests in flight at a time](max-file-async-seq-xbox-one.png)

It's important to remember that these are optimal numbers. They are based on no
other activity happening on the hard drive. We guarantee only 40 MB/s
average over any two-second window. If you get 20 MB/s for one second,
you get 60 MB/s the next second. Because of improvements in the hardware,
Xbox One&nbsp;X consoles have a higher minimum bandwidth guarantee: 60 MB/s
over any two-second window. Following these suggestions lowers the
overhead that was caused by the different access patterns.

<span id="xbox-one-x-dev-kit"></span>

## Xbox One&nbsp;X Dev Kit

The Xbox One&nbsp;X Dev Kit includes an SSD to decrease times for daily
iteration work (figure 13). It's important not to use the SSD for performance-tuning
of the loading system.

**Figure 13: Throughput by using SSD versus using a retail drive**

![Screenshot of a graph that shows throughput by using SSD versus using a retail drive](max-file-ssd-vs-retail-xbox-one.png)

The SSD very quickly surpasses the retail hard drive. The smaller
read sizes are already surpassing the optimal patterns on the rotational
hard drive. The 12-KB read from the SSD can reach 100 MB/s. However, the
rotational hard drive in the same scenario can only reach 1.2 MB/s. Using the
optimal patterns, you can easily surpass 1 GB/s bandwidth.

<span id="notifications"></span>

## Notifications 

When the hardware completes a read from the disk the driver needs to notify the title of the completion. The notification happens through an Asynchronous Procedure Call (APC) that the driver queues on the thread that called ReadFile. The APC updates the results of the read for the kernel and can also signal an Event, signal the file handle, unblock the thread using a synchronous ReadFile call, or various other signaling methods the I/O layer supports. Since the APC is executed on the same thread that called ReadFile it will execute at the same priority as that thread. This means if a low priority thread calls ReadFile, the completion notification can be preempted by a higher priority thread. The recommendation is to make the call to ReadFile from a thread that won't be significantly delayed by a higher priority thread preempting it.

<span id="recommendations"></span>

## Recommendations 

You should do everything possible to reduce the number and size of seeks
for loading data. The primary way to do this is to attempt to reduce the
total number of read calls. The secondary way is to create multiple
requests in flight at a time. The underlying file system reorders
the requests for you to minimize the time taken by the seeks. Make sure
to try out different numbers as parameters for your file system to find
the best performance for your title.

<span id="summary"></span>

## Summary

You can use a variety of ways to load data from the Xbox One hard drive
that can result in drastic performance differences. We showed that it's
preferable to use asynchronous IO and to order your read requests by
the location on the hard drive. By keeping this information in mind, you can
make the most of the performance characteristics of the Xbox One file
system.

For details about the NVMe SSD in Xbox Series X&#124;S, 
see [Maximizing File Performance on Xbox Series X&#124;S](./Maximizing_File_Performance_Win32_Scarlett.md).


