---
author: M-Stahl
title: "Cost for Synchronization Primitives"
description: "Describes the performance costs for using the various thread synchronization primitives."
kindex: Cost for Synchronization Primitives
ms.author: afarrier
ms.topic: article
edited: 00/00/0000
ms.date: '08/01/2022'
permissioned-type: private
---

# Cost for Synchronization Primitives

Microsoft offers a wide range of thread synchronization primitives. Each
comes with a cost when either checking the status of the primitive or
having to wait on the primitive. This paper covers the costs for all the
major synchronization primitives provided by Microsoft in the major
scenarios on the Xbox family of consoles.

## Contents

[Introduction](#introduction)

[Overview](#overview)

[Kernel level](#kernel-level)

[User level](#user-level)

[Recommendations](#recommendations)

<span id="recommendations"></span>

## Introduction

When using various synchronization primitives on Xbox, it's useful to
know the median overall cost for each call. These numbers can be
difficult to quantify because there is such a wide variety of cases and
usage patterns. This paper covers the most extreme case, when two
threads need to communicate between different processor cores, either
physical, logical, or virtual. In this case, some form of communication
is required.

Due to the way the underlying thread lists and synchronization primitive
data are maintained an increased cost is not based on the number of
total threads in the system, but on the number of threads interacting
with the synchronization primitive. However, the higher the number of
threads in the system, the higher the chance of interference in the test
runs. Because of this chance of interference, all tests were executed
with only the minimum required threads.

All the tests were done on an Xbox One, an Xbox One X, an Xbox Series S,
and an Xbox Series X console with the August 2020 QFE5 GDK release. The
Xbox Series consoles consoles have both SMT enabled and SMT disabled. The
scheduler used by a title is contained as part of the GDK. This means
that the costs should stay consistent throughout the lifetime of your
title; they will not change as new recovery images are released to
retail customers.

<span id="overview"></span>

## Overview

The synchronization primitives can be broken down into two categories:

  - **Kernel level** - These primitives always transition to the kernel
    (Ring 0) on any call that uses them. For example, just checking
    their status causes a transition that has a cost of several thousand
    cycles. The primary reason for this cost is the ability to use these
    primitives between different processes.

  - **User-level** - These primitives attempt to stay at the user-level
    (Ring 3). The only time a user-level primitive will transition to
    the kernel is if the calling thread must suspend for any reason. You
    lose the ability to share these primitives across different
    processes, but they are faster than kernel-level primitives if the
    thread does not have to suspend.

Two major operations that you can perform on a synchronization primitive
are:

  - **Release the primitive** - A primitive can be in one of two states:
    *ready to acquire* and *not ready to acquire*. Releasing the
    primitive switches it to *ready to acquire state*. If there are any
    threads waiting on it, they will be released. If the primitive is
    already in the *ready to acquire state*, nothing happens.

  - **Acquire the primitive** - This performs one of two actions
    depending on the state of the primitive:
    
      - **Ready to Acquire** - The primitive can be acquired
        immediately. The requesting thread returns immediately from the
        request with the primitive acquired. This is known as the *No
        Contention* case.
    
      - **Not Ready to Acquire** - The primitive cannot be acquired. If
        the thread needs to acquire the primitive, it needs to suspend
        until the primitive can be acquired. This is known as the
        *Contention* case. The times given are for how long it takes the
        thread to start running as soon as it can acquire the primitive.

In general, the Xbox Series consoles times will be lower than those for the
Xbox One family. This is entirely due to the faster processor in the
Xbox Series consoles consoles over the Xbox One family.

<span id="kernel-level"></span>
## Kernel level

The following are the three major kernel-level primitives we'll cover in
this paper:

  - [**Semaphore**](/windows/win32/sync/using-semaphore-objects) - Generally used when multiple threads can acquire the
    primitive at the same time. When the semaphore value is greater than
    0, it can be acquired. Each time the semaphore is acquired, the
    state is decremented by 1. When a thread releases a semaphore, the
    state is incremented by 1, thus letting another thread acquire it.

  - [**Event**](/windows/win32/sync/using-event-objects) - Generally used to signal that something has changed in
    the system. For example, data requested from a file is available
    now. The event can be acquired when it is signaled. When the event
    is acquired, the event state can either stay signaled and be
    acquirable by other threads, or the state can flip to not
    acquirable. This is the *bManualReset* parameter used in
    [*CreateEvent*](/windows/win32/api/synchapi/nf-synchapi-createeventa).

  - [**Mutex**](/windows/win32/sync/using-mutex-objects) - Generally used to provide mutual exclusion to a
    resource. One and only one thread can acquire the primitive at a
    time. A mutex also supports recursive locks, something that is not
    common in synchronization primitives.

All kernel-level primitives will transition to the kernel when
performing any of these three operations: setting the state, querying
the state, and acquiring. This creates a minimum cost for each operation
even for the basic query operation. The costs for these primitives are
almost identical across all the tests. Internally they work the same
way; it is just the external interfaces that change.

### How they work

These primitives tend to work through a linked list attached to the
primitive. When a thread tries to acquire the primitive and fails it is
added to the end of the linked list. When the primitive is
released/signaled this list is queried and the next thread is notified
to resume and take ownership of the primitive.

If there are multiple threads waiting on a primitive that can be resumed
at the same time, they are all grouped together into one notification.
For example, an [*Event*](/windows/win32/sync/using-event-objects) using manual reset will notify all the threads
waiting on it. Using [*ReleaseSemaphore*](/windows/win32/api/synchapi/nf-synchapi-releasesemaphore) can resume threads up to the
release count. This does mean though that the cost scales linearly by
the number of threads that can resume.

### Data

#### Release with no contention

The cost to release a kernel primitive when there is no contention can
be considered the minimum cost for using any of the kernel primitives.
This operation performs the least amount of work since there is no
waiting threads attached to the primitive to process.

Table 1. Times for release with no contention in microseconds.

| Console                  | Time   |
| ------------------------ | ------ |
| Xbox One, Xbox One S     | 0.49μs |
| Xbox One X               | 0.37μs |
| Xbox Series S - 3.4GHz   | 0.15μs |
| Xbox Series X/S - 3.6GHz | 0.14μs |
| Xbox Series X - 3.8GHz   | 0.13μs |

The cost is consistent across all the cores on the console. The
difference in times between consoles ties directly back to the
differences in clock speed.

As mentioned, this is the minimum amount of work that needs to be done
on the primitive; it just sets the state from one value to another
value. No notification needs to be done in the system because no other
threads are currently waiting on the primitive.

#### Release with contention

When another thread is currently waiting to acquire the primitive more
work needs to be done. This is the case where we say there is contention
on the object. The costs are higher because notification now needs to be
handled. If the thread in question is on another core, an interrupt
needs to be sent to the second core so that the second core can
determine if it needs to perform a context switch to the new thread.
This is done through an IPI (Inter Processor Interrupt).

There are three cases to consider here.

* Physical
  * This represents the case were the two threads in question are
    running on the same physical core but on separate logical cores.
  * This test is only valid when SMT is enabled and two logical
    cores are available on the single physical core.
* Cluster
  * This represents when the two threads in question are running on
    separate physical cores but on the same cluster.
* Cross-Cluster
  * This represents when the two threads in question are running on
    separate clusters.
  * This is the most expensive because of the longer time needed for
    communication between the two clusters versus in between
    physical cores in the same cluster.

Table 2. Times for release with contention in microseconds.

| Console                  | Physical | Cluster | Cross Cluster |
| ------------------------ | -------- | ------- | ------------- |
| Xbox One, Xbox One S     | N/A      | 4.60μs  | 6.50μs        |
| Xbox One X               | N/A      | 3.25μs  | 4.62μs        |
| Xbox Series S - 3.4GHz   | 1.69μs   | 1.26μs  | 2.25μs        |
| Xbox Series X/S - 3.6GHz | 1.65μs   | 1.26μs  | 2.25μs        |
| Xbox Series X - 3.8GHz   | N/A      | 1.21μs  | 2.10μs        |

As you can see, the median cost has risen from 0.49μs to 4.60μs on Xbox
One—almost a tenfold increase in cost. The same behavior can be seen on
Xbox Series consoles where the cost goes from 0.14μs to 1.26μs . The source
of this increased cost is the management of the internal linked list of
waiting threads that need to be notified along with the cost for the
notification.

The physical case is interesting since it has a slightly increased cost
over the cluster cost. This is due to how the benchmark measures and how
SMT works on the processor. With SMT enabled a higher number of
operations can be completed per physical core, however it can also
increase the latency for the operations on a single logical core due to
the sharing of physical core resources. The benchmark constantly spins
on one of the logical cores which increases the latency of instructions
slightly for the other logical core which looks like a higher cost.

#### Acquire with no contention

The cost to acquire a primitive when there is no contention is almost
identical to the cost to release the primitive. In both cases, the major
cost is to transition into the kernel and the minimum bookkeeping that
needs to be done.

Table 3. Times for acquire with no contention in microseconds.

| Console                  | Time   |
| ------------------------ | ------ |
| Xbox One, Xbox One S     | 0.57μs |
| Xbox One X               | 0.43μs |
| Xbox Series S - 3.4GHz   | 0.17μs |
| Xbox Series X/S - 3.6GHz | 0.16μs |
| Xbox Series X - 3.8GHz   | 0.15μs |

Overall, the acquire cost is \~15% higher than the release cost. This is
due to underlying race condition protection if multiple threads attempt
to acquire the primitive at the same time.

#### Acquire with contention

The most expensive cost is to acquire a primitive when there is
contention. In this case, the thread needs to suspend until the
acquisition can happen. The numbers given here are how long it takes the
thread to resume after the primitive has been released.

This table shows the cost for a thread to transition to the running
state when it had to block waiting to acquire the primitive.

Table 4. Times for acquire with contention in microseconds.

| Console                  | Physical | Cluster | Cross Cluster |
| ------------------------ | -------- | ------- | ------------- |
| Xbox One, Xbox One S     | N/A      | 7.69μs  | 11.01μs       |
| Xbox One X               | N/A      | 5.82μs  | 8.43μs        |
| Xbox Series S - 3.4GHz   | 2.65μs   | 2.61μs  | 4.26μs        |
| Xbox Series X/S - 3.6GHz | 2.65μs   | 2.61μs  | 4.33μs        |
| Xbox Series X - 3.8GHz   | N/A      | 2.49μs  | 4.16μs        |

As with the release with contention case,
there is an increased cost in the notification when the cores in
question are on different modules. In these cases, it's between 30% and
40% more expensive when the two threads in question are on different
clusters versus on the same cluster.

The reason for the slightly higher cost for the physical case versus the
cluster case is the same as the release with contention test. With SMT
enabled a higher number of operations can be completed per physical
core, however it can also increase the latency for the operations on a
single logical core due to the sharing of physical core resources. The
benchmark constantly spins on one of the logical cores which increases
the latency of instructions slightly for the other logical core which
looks like a higher cost.

<span id="user-level"></span>

## User level

The key feature with user-level primitives is the reduction in costs.
The primitive is not required to transition to the kernel when there is
no contention on the primitive. This results in up to a ten-fold
improvement in the performance.

Three user-level objects are covered in this section:

- [**CRITICAL\_SECTION**](/windows/win32/sync/critical-section-objects) - Provides the same level of mutual exclusion
  as a mutex. The main difference compared to a mutex is the inability
  to share the [*CRITICAL\_SECTION*](/windows/win32/sync/critical-section-objects) between separate processes. Because
  of this restriction, the [*CRITICAL\_SECTION*](/windows/win32/sync/critical-section-objects) can stay at the
  user-level for most of the operations and will perform faster than a
  mutex.

- [**SRW**](/windows/win32/sync/slim-reader-writer--srw--locks) - Shorthand used by Microsoft for its Slim Reader/Writer
  locks. The primitive can be acquired in either read mode or write
  mode. In read mode, any number of threads can acquire it in read
  mode as well. In write mode, one and only one thread can acquire it.
  If a thread has acquired the primitive in write mode, no other
  threads can acquire it in either read or write mode until it is
  released.

- [**WaitOnAddress**](/windows/win32/api/synchapi/nf-synchapi-waitonaddress) - Similar to an [*Event*](/windows/win32/sync/using-event-objects); however, no direct
  primitive is involved. The process can choose any address within its
  address space. The thread can "acquire" when the value at the memory
  location is different from a specified value.

### How they work

The user-level primitives work slightly differently than the kernel
primitives when a thread needs to wait for acquisition. Instead of a
list of waiting threads attached to the primitive there are a list of
waiting threads attached to the thread that currently holds the lock.
This is done for a variety of reasons the biggest being overall lower
overhead in the kernel in general. The data may show them slightly
faster in some cases or slightly slower in other cases. The delta
primarily comes from supporting a spin count on acquisition as well as
general noise of the testing. The spin on acquisition increases the
chances for acquiring the primitive without requiring the thread to
suspend.

### Data

#### Release with no contention

Releasing a user-level primitive when there are no other threads waiting
is mostly an interlocked compare and exchange on a single memory
location. [*CRITICAL\_SECTION*](/windows/win32/sync/critical-section-objects) has a little bit more expense to support
its spin count which leads to a slight increased cost, however only on
Xbox One does this rise above the noise and is only 0.01μs.

Figure 1. Times for release with no contention for each primitive in
microseconds.

![Times for release with no contention for each primitive in microseconds.](cost-sync-user-release-no-contention.png)  

#### Release with contention

Releasing when there is another thread waiting on a user-level primitive
requires a very similar amount of work as releasing any kernel
primitive. This is due to the transition to the kernel to notify the
waiting thread. The more interesting data is to compare the kernel times
with the user times.

This graph shows the delta between releasing a user-level primitive vs.
a kernel-level primitive when there are waiting threads. In all cases
the user-level primitive is cheaper than the kernel-level primitive for
release.

Figure 2. Delta percentage in time for release with contention for each
primitive in microseconds.

![Delta percentage in time for release with contention for each primitive in microseconds.](cost-sync-kernel-vs-user-release.png)

The key take-away is that the user-level primitives are slightly cheaper
than kernel-level primitives when there is a thread waiting on the
primitive. However, this delta gets relatively much smaller with Xbox
Series X/S consoles. The primary reason is the difference in processor
speed and architecture which allow for faster processing through the
different linked lists.

#### Acquire with no contention

The code required to acquire a user-level primitive when there is no
contention is very minor and almost below the level of noise in these
benchmarks. The effect of the cache can be significant since for
[*CRITICAL\_SECTION*](/windows/win32/sync/critical-section-objects) and [*SRW*](/windows/win32/sync/slim-reader-writer--srw--locks) the operation is a spin around an
interlocked compare and exchange. The overhead from loading from memory
is higher than the cost for the compare and exchange.

Figure 3. Times for acquire with no contention for each primitive in
microseconds.

![Times for acquire with no contention for each primitive in microseconds.](cost-sync-user-acquire-no-contention.png)

[*WaitOnAddress*](/windows/win32/api/synchapi/nf-synchapi-waitonaddress) is an interesting case since it's slightly more
expensive than the other primitives. This is due to its internal
mechanics to avoid a race condition. The code first must transition to
the kernel to mark itself as waiting on the address to change; only then
can it check if the value is already different. Without this ordering,
the thread could check the value, see it isn't different, and then tell
the kernel it's waiting. Between the two steps, the value could have
changed, but the kernel will not know that the thread was waiting, and
the thread will not notified.

#### Acquire with contention

When there is contention, the cost goes back to the average cost for a
kernel-level primitive. The system is required to transition to the
kernel, notify the waiting thread, and perform the context switch. This
work dominates the overall cost.

As before when viewing the release with contention case, viewing the
delta time between a user primitive and a kernel primitive is a better
way to visualize the data. In most cases the user-level primitive is
similar in cost compared to the kernel-level primitive on acquisition by
a waiting thread. This is because the notification to start the waiting
thread dominates the cost.

Figure 4. Delta percentage in time for acquire with contention for each
primitive in microseconds.

![Delta percentage in time for acquire with contention for each primitive in microseconds.](cost-sync-kernel-vs-user-acquire.png)

The delta for SRW locks on the Xbox Series S/X platforms are a clear
standout here. The reason for this is because a slim reader/writer lock
needs to perform more work after the acquiring thread resumes. It needs
to attempt to acquire the lock on resume, in this case the lock is not
given directly to the acquiring thread by the releasing thread as a
kernel-level primitive would perform.

<span id="recommendations"></span>

## Recommendations

Three main pieces of information come out of these tests as
recommendations:

- Reduce contention on primitive use. If the requesting thread needs
  to suspend, there is a drastic cost increase.

- Use the user-level primitives whenever possible. The no contention
  cost is approximately 10 times faster than using kernel-level
  primitives.

- Avoid having threads communicate between clusters on the Xbox
  hardware. This can result in approximately a 25% cost increase.