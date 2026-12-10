---
author: M-Stahl
title: "Xbox One vs. Xbox Series X&#124;S CPU and memory"
description: "Provides details on the differences in the CPU and memory between Xbox One and Xbox Series X&#124;S."
kindex: Xbox One vs. Xbox Series X&#124;S CPU and memory
ms.author: afarrier
ms.topic: article
edited: 02/11/2021
ms.date: '08/01/2022'
permissioned-type: private
---

# Xbox One vs. Xbox Series X&#124;S CPU and memory

The Xbox One and Xbox Series X&#124;S CPU and memory are similar in many respects. However, Xbox Series consoles are next-generation consoles that offer improvements across the board in those areas. This topic goes into detail on the improvements and provides recommendations on how to achieve maximum performance for your title.

[Introduction](#introduction)  
[CPU overview](#cpu-overview)  
[CPU frequency](#frequency)  
[Cache sizes](#caches)  
[ALU, FPU, and AGU](#alufpuagu)  
[New instructions](#new-instructions)  
[Core indexing](#core-indexing)  
[SMT overview](#smt-overview)  
[Memory speeds](#memory)  
[Cache costs of shared data](#cache-costs-shared-data)  
[AVX vs. AVX2](#avx-vs-avx2)  
[128-bit vs. 256-bit](#128-bit-vs-256-bit)  
[Thread synchronization](#thread-synchronization)  
[SMT and non-SMT](#smt-and-non-smt)  
[Summary](#summary)  
[Code example: \_\_rdtscp frequency query](#rdtscp-frequency-query)  

<a id="Introduction"></a>
## Introduction

---

This topic compares the hardware differences between Xbox One family consoles and Xbox Series consoles for the CPU, memory, and hard drive. The differences between the consoles for the GPU are too significant to be covered in this topic.

The guidance in earlier documentation remains mostly the same for Xbox Series consoles. Where appropriate, this topic includes details on guidance changes between Xbox One family consoles and Xbox Series consoles.

This topic covers five consoles.

- Xbox One family
   - Xbox One
   - Xbox One&nbsp;S
   - Xbox One&nbsp;X
- Xbox Series consoles
   - Xbox Series S
   - Xbox Series X

 [Return to the top of this topic.](./XboxOne-vs-ProjectScarlett.md)

<a id="cpu-overview"></a>
## CPU overview

---

The Xbox One family uses a custom eight-core AMD Jaguar processor. The Xbox Series X&#124;S uses a custom AMD Zen 2 processor code-named Hercules.

Both processors contain two clusters, and each cluster contains four physical cores. However, the Hercules processor supports [Simultaneous Multithreading](https://en.wikipedia.org/wiki/Simultaneous_multithreading). Each physical core contains two logical cores, so each physical core can run two threads simultaneously.

Between the generational jump and the increased [CPU frequency](#frequency), titles can see CPU performance that's three to four times faster. Enabling [SMT](#smt-overview) improves performance even more.

All consoles continue to reserve one physical core for system work. Seven physical cores are thus available to the title, or fourteen logical cores for Xbox Series X&#124;S.

 [Return to the top of this topic.](./XboxOne-vs-ProjectScarlett.md)

<a id="frequency"></a>
## CPU frequency

---

Xbox One family consoles run at two different frequencies. The Xbox One and Xbox One&nbsp;S both run at 1.75 GHz; the Xbox One&nbsp;X runs at 2.3 GHz. Xbox Series X&#124;S keeps the two-frequency model: Xbox Series S runs at 3.4 GHz or 3.6 GHz, and Xbox Series X runs at 3.6 GHz or 3.8 GHz. The frequency for each console depends on whether simultaneous multithreading (SMT) is enabled.

| SMT  | Xbox Series S | Xbox Series X |
|---|---:|---:|
| SMT disabled | 3.6 GHz | 3.8 GHz |
| SMT enabled | 3.4 GHz | 3.6 GHz |

Enabling SMT causes the CPU to use more power, which requires the clock speed to be lowered to compensate. For more details on how to enable or disable SMT, see [SMT overview](#smt-overview) later in this topic.

The CPU in every Xbox console runs at a fixed frequency. The CPU stays at the listed frequency for that console for the entire run of the title.

Although the clock frequency varies between console types, the frequency of [\_\_rdtscp](/cpp/intrinsics/rdtscp) remains the same: 1.75 GHz. At the end of this topic is a [code example](#rdtscp-frequency-query) that shows how to determine the frequency of `\_\_rdtscp` at runtime to help you scale your code between desktop (Windows PC) and console.

 [Return to the top of this topic.](./XboxOne-vs-ProjectScarlett.md)

<a id="caches"></a>
## Cache sizes

---

The cache architecture for Jaguar and Hercules is similar. However, Hercules adds a third level of cache, which operates in a unique way.

Each cluster in the Jaguar processor contains a total of 2.25 MB of cache divided into two levels (figure 1). Each physical core has separate L1 instruction and data caches. The four physical cores in a cluster share a single L2 cache.

**Figure 1.   Cache layout of the Jaguar processor.**

![Block diagram that shows the cache layout of the Jaguar processor](jaguar-block.png)

Each cluster in the Hercules processor contains a total of 6.25 MB of cache divided into three levels (figure 2). Each physical core has separate L1 instruction and data caches. Each physical core also has its own L2 cache. The four physical cores in a cluster share a single L3 eviction cache.

**Figure 2.   Cache layout of the Hercules processor.**

![Block diagram that shows the cache layout of the Hercules processor](hercules-block.png)

### L1 cache

On all consoles, each physical core has two L1 caches&mdash;one for data (L1D) and one for instructions (L1I). The data cache is similar in both processors: 32 KB with eight-way set associativity. However, the instruction cache differs between processors. Jaguar has only two-way set associativity; Hercules offers eight-way set associativity.

Jaguar requires an average of four cycles to access the L1D cache but can transfer only 128 bits per cycle. This limitation means that a load to any of the 256-bit registers requires an extra cycle. Even with full out-of-order execution, the Jaguar processor can support only one load and one store operation simultaneously.

Hercules has the same average of four cycles to access the L1D cache. However, it doubles the data path to 256 bits, so it can load into the 256-bit registers in one operation. Hercules increases the number of simultaneous operations to two loads and one store.

The main difference between Jaguar and Hercules in the L1I cache is how much prefetching occurs in the event of a cache miss. On Jaguar, a maximum of 3 adjacent 64-byte blocks are prefetched into the instruction cache. On Hercules, prefetching is expanded to a maximum of 14 adjacent 64-byte blocks.

### L2 cache

Both processors contain 2 MB of L2 cache, but they're laid out differently.

On Jaguar, the L2 cache is a single block that's shared by all physical processors in the cluster. On Hercules, the L2 cache acts as an extension to the L1 cache in the physical core. The 2-MB block is divided into individual 512-KB blocks for each physical core. In both cases, the contents of L2 are inclusive of L1I and L1D. For Jaguar, L2 serves all four cores; for Hercules, L2 serves a single core.

Because the Hercules L2 cache serves a single core rather than a cluster, it's faster to access when a miss occurs in L1. Jaguar uses an average of 17 cycles to access L2. Hercules uses an average of 12 cycles.

### L3 cache

Hercules has a single L3 cache per cluster that's shared by the four physical cores in the cluster. Accessing an entry in L3 takes an average of 39 cycles.

The L3 cache doesn't operate like the other caches. It's an eviction cache for the four L2 caches in the cluster. The contents of L3 are *not* inclusive of L1 or L2. If an entry is evicted from L2, it's placed in L3, potentially evicting an older entry from L3. Data is chosen to evict from L2 by using a least-recently used (LRU) algorithm.

There's an eviction exception for data that has been non-temporally loaded into L2. The non-temporal load can originate from either the hardware prefetcher or a `PREFETCHNTA` operation. This data is always chosen first for eviction. It's not placed in L3; it's simply discarded.

The L3 cache also contains a set of "shadow tags" for the contents of L2 on each core in the cluster. In the event of an L3 cache miss, the contents of the shadow tags are checked to determine whether the data is available on another core in the cluster. If the data is available on another core, the hardware initiates a direct L2-to-L2 transfer for improved performance.

The contents of the L3 cache are updated according to a different set of rules. The following pseudocode explains them in detail.

**Pseudocode for L3 cache behavior**

```
if (L2 miss)
{
    if (L3 hit)
    {
        select cache line
        if (code fetch)
        {}  // Do nothing; leave L3 line resident.
        else if (data store)
        {
            evict cache line hit
        }
        else  // Data load.
        {
            if (single core request)
                evict cache line hit
        }
    }
    else  // L3 miss.
    {
        if (shadow tag hit)
        {
            initiate L2-to-L2 transfer with cluster
            update shadow tags
        }
        else
        {
            send request to data fabric
            insert line into L3
        }
    }
    if (L2 line evicted)
    {
        if (L3 line evicted)
            select newly evicted L3 line
        else
            select L3 line for eviction using LRU
        place L2 eviction into L3 evicted line
    }
    return selected L3 cache line
}
```

### Timings

Although the number of cycles needed to access a cluster-level cache on Hercules appears to be greater than on Jaguar (table 1), this is not true in real use cases. Hercules runs approximately 1.65 times faster, and its caches are approximately 2.7 times larger. The result is a much higher chance of a cache hit within the physical core, which lowers the amortized cost.

**Table 1.   Average cache access time.**

| Cache operation | Jaguar | Hercules |
|:---|---:|---:|
| L1 hit | 4 cycles | 4 cycles |
| L2 hit | 17 cycles | 12 cycles |
| L3 hit | n/a | 39 cycles |
| L3 hit, local L2 hit   | n/a | 90 cycles |
| L3 hit, remote cluster | n/a | 328 cycles |
| Remote L2 hit | 100 cycles | n/a |
| Remote L1 hit | 120 cycles | n/a |

### Translation lookaside buffers

Both the Jaguar and the Hercules processors contain separate instruction and data [translation lookaside buffers](https://en.wikipedia.org/wiki/Translation_lookaside_buffer) (TLB) divided into two levels, L1 and L2 (table 2).

**Table 2.   TLB entries per physical core.**

| TLB | Jaguar | Hercules |
|---|---|---|
| L1 instruction | 32 4-KB pages and 8 2-MB pages | 64 generic pages (4-KB, 16-KB, or 2-MB) |
| L1 data        | 40 4-KB pages and 8 2-MB pages | 64 generic pages (4-KB, 16-KB, 2-MB) |
| L2 instruction | 512 4-KB pages | 512 generic pages (4-KB, 16-KB, or 2-MB) |
| L2 data | 512 4-KB pages and 256 2-MB pages | 2048 generic pages (4-KB, 16-KB, or 2-MB) |

The TLBs operate similarly in both processors, with the major difference being that the Hercules entries are generic&mdash;each can hold a 4-KB, 16-KB, or 2-MB page. The 16-KB page is an Xbox-specific size that happens when four 4-KB pages are adjacent in both virtual and physical addresses. In this case, the four pages occupy only one entry in the TLB.

The same recommendation applies to both Jaguar and Hercules: Use 2-MB pages for maximum performance. On Jaguar, using 2-MB pages covers a total of 528 MB before a cache miss requires a load from DRAM. On Hercules, using 2-MB pages covers 4.2 GB before a cache miss occurs. With proper portioning of data between CPU cores, you can keep TLB misses to a minimum.

 [Return to the top of this topic.](./XboxOne-vs-ProjectScarlett.md)

<a id="alufpuagu"></a>
## ALU, FPU, and AGU

---

The best way to describe the changes between Jaguar and Hercules is that Hercules has twice the resources of Jaguar. The number of pipes in the arithmetic logic unit (ALU) and the floating-point unit (FPU) have doubled, and the size of the floating-point data path has also doubled (table 3).

**Table 3.   Instruction execution overview.**

| Component(s)  | Jaguar | Hercules |
|:---|:---:|:---:|
| ALU pipes | 2 | 4 |
| FPU pipes | 2 | 4 |
| AGU | 1 load, 1 store | 2 load/store, 1 store |
| Dispatch rate | 6 micro-ops per cycle | 11 micro-ops per cycle |
| Retire rate | 2 macro-ops per cycle | 8 macro-ops per cycle |
| FPU data path | 128 bits | 256 bits |

Both processors are super-scalar, with the ability to perform out-of-order execution of instructions. They both contain decoupled execution units with their own schedulers that can dispatch instructions in parallel. They also contain physical-register files, which map the x86-64 registers to multiple physical registers. This mapping enables reuse of x86-64 registers without stalling the pipeline when instructions have no dependencies.

Each instruction (macro-op) can consist of multiple operations (micro-ops). Most instructions are either one or two micro-ops. For example, a move between memory and a register is one micro-op (load), and a move from an immediate to memory is two micro-ops (move-imm, store).

The schedulers track dependencies between micro-ops. A scheduler won't issue a micro-op to an execution unit until all of its dependencies have completed.

As macro-ops are completed, they are placed in the retire queue. The retire queue tracks completion of individual micro-ops. As soon as all micro-ops for a single macro-op are completed, the macro-op is marked complete and eligible for retirement.

### Jaguar

Jaguar contains three independent schedulers, an integer unit, an address-generation unit (AGU), and a floating-point scheduler. Each scheduler has two pipes attached to it, which means that the processor can dispatch six micro-ops per cycle.

The retire unit can receive and retire two macro-ops per cycle. However, it's capable of tracking 64 macro-ops in flight at once.

The integer unit contains four pipes: two ALU, one load AGU, and one store AGU. Only one ALU pipe can handle multiplication and division. Jaguar can perform only 32-bit-by-32-bit multiplication as a single operation. A 64-bit-by-64-bit multiplication requires two operations to complete.

The FPU contains two pipes: a 128-bit floating-point multiplier (FPM) and a 128-bit floating-point adder (FPA), as shown in table 4. Attempting to perform multiple consecutive operations that need the same pipe will stall as the operations wait for the pipe to become available.

**Table 4.   Jaguar FPU pipe usage.**

| Operation | Pipe 0 | Pipe 1 |
|---|:---:|:---:|
| Logical/move/shuffle | Yes | Yes |
| Vector integer | Yes | Yes |
| Vector integer multiplication | Yes |   |
| Floating-point addition | Yes |   |
| Store/convert |   | Yes |
| Floating-point multiplication |   | Yes |
| Floating-point division/square root |   | Yes |

The size of the FPU data path is only 128 bits, so a 256-bit operation must be "double-pumped". This happens at the macro-op level, not the micro-op level. A single 256-bit operation is divided into two macro-ops, and then each macro-op is mapped to the matching micro-ops. Using 256-bit operations instead of 128-bit operations neither yields a benefit nor incurs a penalty. A single 256-bit operation takes the same amount of time as two separate 128-bit operations.

### Hercules

Hercules is set up a bit differently, with the integer scheduler divided into four independent units, one for each ALU, instead of the single scheduler used on Jaguar. Each scheduler can issue a micro-op to each pipe in the same number of cycles. This means that Hercules can issue 11 micro-ops per cycle.

The retire unit received a major upgrade over Jaguar. It can now retire eight macro-ops per cycle while tracking 224 macro-ops in flight.

The integer unit contains seven pipes: four ALU and three AGU. Two of the AGU pipes can handle load operations; all three can handle store operations. Previously only one pipe could handle multiplication and division. On Hercules, though, multiply, divide, and cyclic redundancy check (CRC) operations are handled by separate ALU pipes. The processor can perform all three operations in parallel instead of sequentially. Hercules can also perform 64-bit-by-64-bit multiplication as one operation; Jaguar requires two operations.

The FPU contains four pipes: two 256-bit FPMs and two 256-bit FPAs (table 5). Attempting to perform multiple consecutive operations that need the same pipe will cause stalls as the operations wait for the pipe to become available.

**Table 5.   Hercules FPU pipe usage.**

| Operation | Pipe 0 | Pipe 1 | Pipe 2 | Pipe 3 |
|---|:---:|:---:|:---:|:---:|
| Logical/move/shuffle | Yes | Yes | Yes | Yes |
| Shuffle/permute |   | Yes | Yes |   |
| Vector integer | Yes | Yes |   | Yes |
| Vector integer multiplication | Yes |   |   |   |
| Floating-point addition |   |   | Yes | Yes |
| Store |   |   | Yes |   |
| Conversion |   |   |   | Yes |
| Floating-point multiplication/FMA | Yes | Yes |   |   |
| Floating-point division/square root |   | Yes |   |   |

The size of the FPU data path increased from 128 bits to 256 bits for all operations. This means that 256-bit operations are no longer divided into two 128-bit macro-ops but rather stay as a single macro-op. Converting code from using 128-bit floating-point operations to 256-bit floating-point operations will, on average, double performance.

A 100-cycle micro-fault occurs across the entire FPU when a title switches between SSE and Advanced Vector Extensions (AVX) code when the upper half of any YMM register isn't zero. To avoid this penalty, your title should execute either `vzeroupper` or `vzeroall` when transitioning between SSE, AVX, or unknown code. The Visual Studio 2019 compiler emits this instruction when you use the `/d2vzeroupper` compiler option (`/d2:-vzeroupper` if using LTCG).

> VS 2019 defaults to not emitting `vzeroupper` or `vzeroall`, while VS 2022 defaults to using it. Therefore, when targeting the Jaguar CPU with VS 2022, you need to use the `/d2vzeroupper-` compiler option (`/d2:-vzeroupper-` if using LTCG) to avoid a penalty on Xbox One consoles.

 [Return to the top of this topic.](./XboxOne-vs-ProjectScarlett.md)

<a id="new-instructions"></a>
## New instructions

---

Jaguar supports all instruction sets up through AVX, including half-precision float conversion (F16C) and Advanced Encryption Standard New Instructions (AES-NI). However, Jaguar doesn't support any of the following instruction sets.

- Fused Multiply-Add (FMA)
- Trailing Bit Manipulation (TBM)
- Lightweight Profiling (LWP)
- Advanced Vector Extensions 2 (AVX2)
- Bit Manipulation Instruction Set 2 (BMI2)

Hercules adds support for FMA, AVX2, BMI2, the cache line write back (CLWB) instruction, and a new AMD-exclusive instruction pair, MONITORX and MWAITX.

The CLWB instruction is another option for writing a modified cache line to memory. The difference between CLWB and CLFLUSH is that CLWB doesn't invalidate the cache line. CLFLUSH invalidates the cache line after writing, requiring it to be reloaded from memory on the next access.

By using MONITORX and MWAITX, a logical core can suspend until a specific address is modified. You can create a spin lock with none of the penalty associated with the traditional implementation.

**Traditional spin lock that uses __mm_pause**

```cpp
void lock() 
{
    while (true)
    {
        if (lockFlag == 0) 
        {
            if (!InterlockedCompareExchange(&lockFlag, 1, 0)) 
            { 
                return;
            }
        }
        _mm_pause();
    }
}

void unlock()
{
    lockFlag = 0;
}
```

Instead of spinning while trying to acquire the lock with an `\_mm\_pause` intrinsic between spins, the title can use MONITORX and MWAITX to suspend the logical core until the interlock can succeed. While the logical core is suspended, the second logical core gets the full resources of the physical core.

**Example spin lock that uses the MONITORX and MWAITX instructions**

```cpp
void lock() 
{
    while (InterlockedCompareExchange(&lockFlag, 1, 0)) 
    {
        _mm_monitorx(&lockFlag, 0, 0);
        if (InterlockedCompareExchange(&lockFlag, 1, 0))
            _mm_mwaitx(0x02, 0, timeOut);
        else
            break;
    }
}

void unlock()
{
    lockFlag = 0;
}
```

The important takeaway from table 6 is that you're improving performance on the second logical core on the same physical core. This helps you only when your title has SMT enabled and the physical core has two logical cores.

**Table 6.   Comparison of number of operations on the second logical core.**

| Operation  | Integer | Floating point | Copy |
|---|:---:|:---:|:---:|
| Spin {\_mm\_pause} | 21,025 | 35,652 | 1,000,943 |
| MONITORX/MWAITX | 31,376 | 39,297 | 1,046,605 |
| *Delta* | 149% | 110% | 105% |
| Single thread (for reference) | 32,770 | 39,721 | 1,063,267 |

 [Return to the top of this topic.](./XboxOne-vs-ProjectScarlett.md)

<a id="core-indexing"></a>
## Core indexing

---

All the core indexing rules are the same between Jaguar and Hercules. The core numbers given here are one-based.

- There are 8 physical cores broken into two clusters of four physical cores in each cluster. 
- The 8th physical core is reserved for the System VM.
   - This means the title gets access to 7 physical cores.
   - There is no way for a title to see or use the 8th physical core.
- Non-title threads (OS-work) are locked to the last two cores and shared with the title threads.
   - Note lack of the terms logical or physical in this rule.
   - (The 6th and 7th physical core) or (the 13th and 14th logical core)
- The other cores will not have OS work scheduled on them unless requested by the title.
   - Titles are effectively given 100% of these cores with no interference by OS threads.

<br>
Given the above rules there is only one difference between Jaguar and Hercules.

- The 7th physical core time slicing with the System VM is different.
   - Jaguar - The Title VM gets 50%-80% of the core.
   - Hercules - The Title VM gets 100% of the core.

<br>  
The overall mapping looks like this. 

- Jaguar
   - No-SMT `<T-T-T-T> <T-O-S-X>`
- Hercules
   - Non-SMT `<T-T-T-T> <T-O-O-X>`
   - SMT Enabled `<T-T-T-T-T-T-T-T> <T-T-T-T-O-O-X-X>`
- Definitions 
   - T - Only title threads run on this core.
   - O - OS and title threads are allowed to run on this core.
   - S - Core is shared (time sliced) between the Title VM and System VM.
   - X - Only System VM work runs on this core, the title has no visibility into this work.

Note: Title threads are allowed to run on the same cores as the OS threads. They will follow the standard Windows threading model rules in regards to affinity and priority for when a thread can execute. All work done on these cores will also be visible to the title, the debugger, and profiling tools such as PIX.

 [Return to the top of this topic.](./XboxOne-vs-ProjectScarlett.md)

<a id="smt-overview"></a>
## SMT overview

---

Because the Hercules processor supports SMT, one physical processor can act as two logical processors and execute two threads simultaneously. It can do this because a single thread rarely uses all the resources of a single physical core. For example, a thread performing heavy integer work won't use the FPU. Another thread could use the FPU at the same time without a drop in performance for either thread. Another example: when a thread stalls waiting on data because of a cache miss, the second thread has full access to the physical core during this time.

When two threads need to access the same resources, those resources are shared in a round-robin manner. For example, a single ALU can perform integer multiplication. If both threads need to perform a series of integer multiplications, their multiply instructions are interleaved.

Depending on the workload of a title, using SMT might or might not be beneficial, so titles have the option to disable SMT. A benefit of having SMT disabled is that the clock frequency of the processor increases by 0.2 GHz. When SMT is disabled, Xbox Series X runs at 3.8 GHz and Xbox Series S runs at 3.6 GHz.

SMT is controlled by the *Microsoft.config* file and is set for the entire processor when the title starts. The title can't dynamically adjust SMT in any way during runtime.

 [Return to the top of this topic.](./XboxOne-vs-ProjectScarlett.md)

<a id="memory"></a>
## Memory speeds

---

Xbox Series X&#124;S has a unified memory architecture with two choices of memory speed: a GPU Optimal range and a Standard range. The GPU Optimal range provides greater bandwidth than the Standard range. The Xbox One family has only the Standard range.

For both Xbox Series X and Xbox Series S, the title has priority access to the GPU Optimal range; the system uses only the Standard range. Table 7 compares the total memory on the console to the amount of memory available to the title.

**Table 7.   Title memory characteristics.**

| Category  | Xbox One | Xbox One&nbsp;S | Xbox One&nbsp;X | Xbox Series S<br>Standard | Xbox Series S<br>GPU Optimal | Xbox Series X<br>Standard | Xbox Series X<br>GPU Optimal |
|---|:---:|:---:|:---:|:---:|:---:|:---:|:---:|
| Bandwidth  | 68 GB/s | 68 GB/s | 326 GB/s | 56 GB/s | 224 GB/s | 336 GB/s | 560 GB/s |
| Title memory | 5 GB | 5 GB | 8.9 GB | 0.5 GB | 7.8 GB | 3 GB | 10 GB |

The advanced memory configuration on Xbox Series X&#124;S gives the maximum memory to the title and results in the split shown in table 8. Neither Jaguar nor Hercules can make full use of the available memory bandwidth. They aren't able to make enough requests per cycle to saturate the memory system.

**Table 8.   Memory operation speeds in GB/s (one core / all cores) using 64k blocks**

|  Operation | Xbox One | Xbox One&nbsp;X | Xbox Series S | Xbox Series X<br>Standard | Xbox Series X<br>GPU Optimal |
|---|:---:|:---:|:---:|:---:|:---:|
| Cached write | 4.21 / 7.63 | 5.94 / 10.69 | 13.64 / 45.23 | 15.36 / 46.67 | 16.34 / 53.13 |
| Non-temporal | 4.63 / 8.02 | 6.29 / 10.77 | 32.75 / 73.23 | 32.03 / 72.19 | 31.94 / 71.36 |
| memcpy   | 3.33 / 6.84 | 5.22 / 10.51 | 8.33 / 21.63 | 8.69 / 23.91 | 9.30 / 27.99 |
| xmemcpy | 3.39 / 6.76 | 5.49 / 10.53 | 14.51 / 43.13 | 14.53 / 44.27 | 15.30 / 46.80 |

A title can choose which memory to allocate by choosing Standard or GPU Optimal as well as Preferred or Required. With Required, the allocation fails if no memory of that type is available. With Preferred, the title first attempts to allocate from the requested type. If no memory of that type is available, the title attempts to allocate from the other type. Memory allocated with `XMEM\_GRAPHICS` is treated by default as GPU Optimal Preferred; otherwise, the default is Standard Preferred. For console configurations where only one memory type is available, the bandwidth flags are ignored.

 [Return to the top of this topic.](./XboxOne-vs-ProjectScarlett.md)

<a id="cache-costs-shared-data"></a>
## Cache costs of shared data

---

When data is shared between processors, accessing that data incurs an extra cost. The cost might not look significant, but accessing data could easily be 5 to 15 times slower just within the same cluster. These costs can quickly add up to a major impact on the title. In this section, we provide details on the real-world costs that are associated with a variety of operations.

In tables 9 and 10, the numbers are relative to a single core raw read. This approach allows easy comparison within each console family. The costs relative to the single core read remain the same, despite the change in frequency.

In the tables, "shared" means a single shared memory address and "unique" means each thread gets its own memory block. The definitions of the tests are as follows.

- **Raw read:** A simple read from a memory location into a register
- **Atomic load:** A `std::atomic::load` operation
- **Raw write:** A simple write from a register to a memory location
- **Atomic store:** A `std::atomic::store` operation
- **CAS:** Compare and exchange/swap between current value and new value (requires atomic load to get current value)

**Table 9.   Xbox One, Xbox One&nbsp;S, and Xbox One&nbsp;X cross-core costs, normalized against raw read.**

| Core usage  | Raw read | Atomic load | Raw write | Atomic store | CAS |
|---|---:|---:|---:|---:|---:|
| Single core | 1.00 | 1.00 | 1.99 | 9.04 | 9.73 |
| Cross-physical shared | 1.00 | 1.00 | 17.68 | 50.89 | 42.35 |
| Cross-physical unique | 1.00 | 1.00 | 1.93 | 9.01 | 9.71 |
| Cross-cluster shared | 1.01 | 1.01 | 27.13 | 109.02 | 144.10 |
| Cross-cluster unique | 1.01 | 1.01 | 1.69 | 9.06 | 9.72 |
| All cores shared | 1.00 | 1.00 | 104.88 | 243.44 | 257.46 |
| All cores unique | 1.00 | 1.00 | 1.67 | 9.05 | 9.74 |
  
**Table 10.   Xbox Series S and Xbox Series X cross-core costs, normalized against raw read.**

| Core usage | Raw read | Atomic load | Raw write | Atomic store | CAS |
|---|---:|---:|---:|---:|---:|
| Single core | 1.00 | 1.00 | 1.00 | 17.51 | 17.22 |
| Cross-logical shared | 1.03 | 1.00 | 5.71 | 58.22 | 50.02 |
| Cross-logical unique | 1.04 | 1.00 | 1.00 | 17.07 | 17.71 |
| Cross-physical shared | 1.01 | 1.01 | 25.14 | 100.33 | 68.64 |
| Cross-physical unique | 1.02 | 1.01 | 1.02 | 17.52 | 17.21 |
| Cross-cluster shared | 1.03 | 1.02 | 19.63 | 61.95 | 62.73 |
| Cross-cluster unique | 1.03 | 1.02 | 1.04 | 17.56 | 17.24 |
| All cores shared non-SMT | 0.96 | 0.96 | 76.06 | 307.13 | 240.83 |
| All cores unique non-SMT | 0.96 | 0.96 | 0.97 | 16.62 | 16.33 |
| All cores shared SMT | 1.00 | 1.00 | 74.24 | 345.04 | 288.65 |
| All cores unique SMT | 1.00 | 1.00 | 1.00 | 17.10 | 16.32 |

Several key scenarios help explain the numbers in tables 9 and 10.

- **Raw read vs. atomic load**
   - Both processors implement a strong memory model, so both operations use the same instructions.
- **Raw write vs. atomic store**
   - The operation is a read followed by a write to the same location.
   - The atomic store is implemented by using an `xchg` operation instead of a `mov` operation.
   - The `xchg` operation is always a locking operation, which is naturally more expensive than `mov`.
- **Atomic store overhead**
   - A locked instruction always stalls until all previous load and store operations to the memory location have completed.
   - A locked instruction always stalls future load and store operations to the memory location until it has completed.
   - In effect, the entire loop being tested can't use out-of-order execution because it's so tight.
- **Atomic store for shared memory locations**
   - When memory is shared between cores, the rules for locked instructions magnify the cost.
   - Because the cache line is locked during the duration of the instruction, the other cores stall during this time.
   - All cores begin to operate in a synchronous way.

 [Return to the top of this topic.](./XboxOne-vs-ProjectScarlett.md)

<a id="avx-vs-avx2"></a>
## AVX vs. AVX2

---

Hercules adds support for the AVX2 instruction set. We recommend that you enable AVX2 for your Xbox Series X&#124;S builds. Measurement across multiple titles shows a performance boost of 2 to 5 percent.

The definitions for the tests shown in table 11 are as follows.

- **Matrix multiply:** Multiply two 4-by-4 matrices.
- **Vector transform:** Multiply a vector by a 4-by-4 matrix.

**Table 11.   Comparison of operations in AVX and AVX2, with times in microseconds.**

| Operation | AVX | AVX2 | Delta |
|---|:---:|:---:|:---:|
| Matrix multiply 128-bit | 15.42 | 14.52 | 6.2% |
| Matrix multiply 256-bit | 13.45 | 13.05 | 3.1% |
| Vector transform 128-bit | 12.44 | 11.01 | 12.9% |
| Vector transform 256-bit | 6.49 | 5.66 | 14.6% |

The reason for the large gain in the vector transform micro-benchmark is the FMA instruction in AVX2. The instruction merges what was two separate operations into one operation. The vector transform test uses this pattern extensively.

 [Return to the top of this topic.](./XboxOne-vs-ProjectScarlett.md)

<a id="128-bit-vs-256-bit"></a>
## 128-bit vs. 256-bit

---

The most significant change between Jaguar and Hercules is the doubling of the size of the internal data path in the FPU.

On Jaguar, the data path is only 128 bits, so the processor must "double-pump" 256-bit operations. Each 256-bit operation is divided into two 128-bit operations that are executed separately. Effectively, using 256-bit operations provides no benefit because the total cost is the same as using twice the number of 128-bit operations. However, 256-bit operations also have no penalty.

Hercules doubles the data path size to 256 bits, so it can operate on 256-bit data as a single operation as opposed to two separate operations needed for Jaguar. Because Hercules can perform the same amount of math in half the time, switching to 256-bit operations might be worthwhile for your title.

Consider the following tests in which several operations were performed on a sequential list of vectors. The 256-bit version performed half the number of passes through the loop, working on two vectors at the same time.

The definitions for the tests shown in table 12 are as follows.

- **Vector multiply:** Multiply two vectors by using `\_mm256\_mul\_ps` or `\_mm\_mul\_ps`.
- **Vector transform:** Multiply a vector by a 4-by-4 matrix.

**Table 12.   Comparison of vector operations on Jaguar and Hercules processors, with times in microseconds.**

| Operation | Xbox One&nbsp;X | Xbox Series X |
|---|---:|---:|
| Vector multiply 128-bit | 52.37 | 19.75 |
| Vector multiply 256-bit | 52.35 | 9.88 |
| Vector transform 128-bit | 42.68 | 11.01 |
| Vector transform 256-bit | 36.07 | 5.66 |

The differences in the vector transform operation can be attributed to two factors.

- Fewer iterations of the loop are needed. The surrounding code is executed half as many times.
- Out-of-order execution increases opportunities for interleaving instructions. Adjacent 256-bit multiply/add instructions require only three operations, not four.
   1. Multiply lower half.
   1. Multiply upper half and add lower half simultaneously.
   1. Add upper half.

In the previous section ([AVX vs. AVX2](#avx-vs-avx2)), you might have noticed minimal difference between 128-bit and 256-bit operations for matrix multiplication. The reason is that the test is dominated by load times. It's a loop in which almost every other instruction is a load, in many cases from L3. The processor can transfer 256 bits at a time between cache layers, enough for the entire cache line. This means it's mostly a test of cache load times, not the FPU.

 [Return to the top of this topic.](./XboxOne-vs-ProjectScarlett.md)

<a id="thread-synchronization"></a>
## Thread synchronization

---

Between Jaguar and Hercules, how communication works between processor cores changed. Because of these changes, costs for the various thread-synchronization primitives have changed. These costs include the time needed for a thread to release or acquire a locking primitive and to resume after the primitive it was waiting on becomes available.

Figure 3 shows two threads contending to lock the same primitive.

**Figure 3.   Thread-synchronization acquisition pattern.**

| Operation | Thread A | Thread B |
|---|---|---|
| 1 | Acquire lock |   |
| 2 |   | Attempt to acquire lock and suspend while waiting to acquire |
| 3 | Release lock |   |
| 4 |   | Resume after acquiring lock |

The numbers in table 13 are the times for a thread to start running after it can acquire the primitive (between operations 3 and 4 in figure 3).

The definitions for the tests shown in table 13 are as follows.

- **Kernel:** The three major kernel locking primitives, Semaphore, Event, and Mutex
- **SRW:** Slim reader/writer locks
- **CRITICAL\_SECTION:** A Windows critical section
- **WaitOnAddress:** The `WaitOnAddress` function
- **Condition:** Windows condition variables for `CRITICAL\_SECTION` and `SRW`

**Table 13.   Microseconds needed to acquire locking primitive with contention.**

| Test | Jaguar<br>(same physical core) | Jaguar<br>same cluster, separate physical cores) | Jaguar<br>(separate clusters) | Hercules<br>(same physical core) | Hercules<br>(same cluster, separate physical cores) | Hercules<br>(separate clusters) |
|---|:---:|:---:|:---:|:---:|:---:|:---:|
| Kernel | 0.46 | 13.48 | 16.82 | 0.17 | 3.55 | 14.20 |
| SRW | 0.04 | 13.68 | 17.16 | 0.02 | 4.11 | 14.63 |
| CRITICAL_SECTION | 0.04 | 13.35 | 17.21 | 0.02 | 3.61 | 14.24 |
| WaitOnAddress | 0.09 | 12.72 | 16.28 | 0.04 | 3.52 | 14.01 |
| Condition | 0 | 13.39 | 16.98 | 0 | 3.57 | 14.25 |

An Xbox One&nbsp;X generated the Jaguar numbers, and an Xbox Series X with SMT enabled generated the Hercules numbers. Within a processor family, the times scale based on CPU speed. For example, because the Jaguar numbers are from an Xbox One&nbsp;X, the times for Xbox One would be approximately 1.3 times greater.

For more details, see [Costs for synchronization primitives](./Costs_for_Synchronization_Primitives.md).

 [Return to the top of this topic.](./XboxOne-vs-ProjectScarlett.md)

<a id="smt-and-non-smt"></a>
## SMT and non-SMT

---

The choice to use or not use SMT is title dependent and based on a variety of questions. Can the job system scale to a larger number of cores? How effectively do various threads use the physical core resources? How does the difference in clock frequency affect frame-critical threads?

If the job system scales well across cores, the next question involves the type of work being done on each logical core. Having both threads using the ALUs yields less gain than having one thread use the ALUs while the other thread uses the FPUs.

In table 14, the number in a cell represents the amount of time for logical core A to run the row job while logical core B runs the column job, normalized against the single-core job (the "SMT off" column). For example, if logical core A is performing integer work and logical core B is performing vector work, logical core B takes 1.39 times as long as a single physical core in non-SMT mode does.

In the single-core tests, SMT is disabled, so the processor runs at 3.8 GHz. In the test combinations, SMT is enabled, so the processor runs at 3.6 GHz. In all tests, each logical core is operating on its own memory block.

**Table 14.   Times for various operations between two threads on one physical core, normalized against single non-SMT threads.**

| Core A | SMT off | Core B integer | Core B vector | Core B copy | Core B WC | Core B CAS |
|:---:|:---:|:---:|:---:|:---:|:---:|:---:|
| Integer | 1.0 | 1.88 | 1.39 | 1.39 | 1.35 | 1.50 |
| Vector | 1.0 | 1.16 | 1.25 | 1.17 | 1.13 | 1.14 |
| Copy | 1.0 | 1.08 | 1.07 | 2.11 | 2.13 | 1.86 |
| WC | 1.0 | 1.08 | 1.07 | 1.96 | 2.11 | 1.76 |
| CAS | 1.0 | 1.15 | 1.10 | 1.88 | 1.93 | 1.66 |

Table 15 presents the data in a different way: the total amount of work performed on the entire physical core based on the work being done on logical core A and logical core B. It's presented as the core equivalent to performing the work with SMT disabled. For example, performing vector and integer work on one physical core with SMT enabled would require the equivalent of 1.58 physical cores with SMT disabled.

**Table 15: Core equivalents for two logical cores at 3.6 GHz, normalized against one physical core at 3.8 GHz.**

| Core A | SMT off | Core B integer | Core B vector | Core B copy | Core B WC | Core B CAS |
|:---:|:---:|:---:|:---:|:---:|:---:|:---:|
| Integer | 1.0 | 1.06 |   |   |   |   |
| Vector | 1.0 | 1.58 | 1.60 |   |   |   |
| Copy | 1.0 | 1.64 | 1.79 | 0.95 |   |   |
| WC | 1.0 | 1.67 | 1.82 | 0.98 | 0.95 |   |
| CAS | 1.0 | 1.54 | 1.79 | 1.07 | 1.09 | 1.20 |

The important takeaway from this data is that each physical core can perform more work even if each single thread is performing less work within the same amount of time. These numbers are purely for baseline reference when considering how to lay out your threads. Each title and point in time during the frame has unique characteristics that use all of these operations.

Due to Amdahl's Law, you might want to give a critical thread the entire physical core during parts of the frame. Consider an engine architecture that has two main threads (Simulation and Render) and general worker threads. The Simulation and Render threads need 100 percent of the physical core resources; the worker threads can use both logical cores. One recommendation is to use [SetProcessAffinityMask](/windows/win32/api/winbase/nf-winbase-setprocessaffinitymask) to mask the second logical core on the critical-thread cores. Doing so helps ensure that none of the title threads run on the critical-thread cores.

 [Return to the top of this topic.](./XboxOne-vs-ProjectScarlett.md)

<a id="summary"></a>
## Summary

---

The Xbox Series consoles are a generational improvement over the Xbox One family, but the core pieces of the hardware function in a similar way. The patterns that you use to optimize your title on the Xbox One family apply to Xbox Series X&#124;S. Titles that are heavily optimized for the Xbox One family are already well on their way to being fully optimized for Xbox Series consoles.

Focus on the following three areas for further optimization opportunities on Xbox Series X&#124;S.

- Enable AVX2.
   - You can improve performance 3 to 5 percent by setting a single compiler option.
   - Change compiler option `/arch:AVX` to `/arch:AVX2` in your build.
- Convert inner loops to 256-bit floating point.
   - 256-bit floating-point operations aren't divided into two 128-bit macro-ops.
   - This change can double performance.
- Enable SMT.
   - Hercules has twice the number of integer units and FPUs, and they're not always used to their fullest extent every cycle.
   - By enabling SMT, a title can use idle pieces of the processor during every cycle.
   - This change can improve performance by 10 to 50 percent.

 [Return to the top of this topic.](./XboxOne-vs-ProjectScarlett.md)

<a id="appendix-code"></a>
<a id="rdtscp-frequency-query"></a>
## Code example: \_\_rdtscp frequency query

---
This function calculates the frequency of the time-stamp counter that's queried through `\_\_rdtscp`. It does this by counting the number of ticks when the processor is idle and when it's spinning at 100 percent. With modern processors, both of these numbers will be the same, regardless of processor frequency changes.

```cpp
void CalcRDTSCPFrequency()
{
    const uint32_t msDuration = 1000;
    LARGE_INTEGER qpcTempRate;
    QueryPerformanceFrequency(&qpcTempRate);
    const double qpcRate = (double)qpcTempRate.QuadPart;
    double rdtscFrequencyIdle;
    double rdtscFrequencyLoad;
    uint32_t tempAux;
    
    uint32\_t currentPriority = GetThreadPriority(GetCurrentThread());
    SetThreadPriority(GetCurrentThread(), THREAD_PRIORITY_TIME_CRITICAL);
    uint64_t oldAffinityMask = SetThreadAffinityMask(GetCurrentThread(), 0x04); 
    // Don't use the first core. If this call fails, the code still works. 
    // This call is an extra forcing value just in case. 
    
    // Measure __rdtscp() when the machine is mostly idle. 
    {
        int64_t rdtscStart = __rdtscp(&tempAux); 
        QueryPerformanceCounter(&qpcTempRate); 
        int64_t qpcStart = qpcTempRate.QuadPart; 
        Sleep(msDuration); 
        int64_t rdtscElapsed = __rdtscp(&tempAux) - rdtscStart; 
        QueryPerformanceCounter(&qpcTempRate); 
        int64_t qpcElapsed = qpcTempRate.QuadPart - qpcStart; 
        rdtscFrequencyIdle = rdtscElapsed / (qpcElapsed / qpcRate); 
    }
     
    // Measure __rdtscp() when the machine is busy. 
    {
        int64_t rdtscStart = __rdtscp(&tempAux); 
        QueryPerformanceCounter(&qpcTempRate); 
        int64_t qpcStart = qpcTempRate.QuadPart; 
        uint32_t startTick = GetTickCount(); 
        for (;;) 
        {
            uint32_t tickDuration = GetTickCount() - startTick; 
            if (tickDuration >= msDuration) 
                break; 
        }
        int64_t rdtscElapsed = __rdtscp(&tempAux) - rdtscStart; 
        QueryPerformanceCounter(&qpcTempRate); 
        int64_t qpcElapsed = qpcTempRate.QuadPart - qpcStart; 
        rdtscFrequencyLoad = rdtscElapsed / (qpcElapsed / qpcRate); 
    }
     
    if (oldAffinityMask != 0) 
        SetThreadAffinityMask(GetCurrentThread(), oldAffinityMask); 
    SetThreadPriority(GetCurrentThread(), currentPriority); 
    
    g_rdtscpFrequencySeconds = (rdtscFrequencyIdle + rdtscFrequencyLoad) / 2.0; 
    // The numbers should be close to identical, so simply average them.
}
```

 [Return to the top of this topic.](./XboxOne-vs-ProjectScarlett.md)

