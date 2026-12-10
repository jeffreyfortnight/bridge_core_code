---
author: M-Stahl
title: "Xbox One Occupancy Quick Reference"
description: "This paper provides an easy reference to factors influencing occupancy and also documents LDS bank conflicts. A thorough understanding of how occupancy works is essential in undertaking effective GPU optimization work."
kindex:
- Xbox One Occupancy Quick Reference
- Occupancy Quick Reference
- Occupancy Quick Reference, Xbox One
ms.author: mafuller
ms.topic: article
edited: 00/00/0000
ms.date: '08/01/2022'
permissioned-type: private
---

# Xbox One Occupancy Quick Reference



## In this topic

* [Overview of a compute unit](#overview-of-a-compute-unit)  
* [Local data store](#local-data-store)  
* [Cheat sheets](#cheat-sheets)  
* [Bank conflicts](#bank-conflicts)  
* [Summary](#summary)  
* [Related articles](#related-articles)  

<a id="overview-of-a-compute-unit"></a>  
## Overview of a compute unit 

The Xbox One GPU is comprised of two shader engines, each with six compute units (CUs).
 - Each CU is comprised of:
     - Four SIMD units, each processing waves 64 threads wide.
     - 64 KB of LDS, allocated in multiples of 256 bytes.
     - 16 KB of four-way set associative DCache and a number of other units not relevant to occupancy considerations (such as the TA and SQ).

 - Each SIMD:
     - Can host up to 10 waves, depending on available resources (registers and LDS).
     - Has 256 vector registers (VGPRs) and 512 scalar registers (SGPRs).
         - VGPRs are 64 elements wide, one per thread.
         - SGPRs hold thread invariant data, including descriptors.
         - Some SGPRs are reserved, and the maximum the user can require is 104.
         - VGPRs are allocated in multiples of four, SGPRs in multiples of eight.
    - Requires a minimum of four cycles to complete each instruction.

 - Each CU can execute a maximum of five instructions per clock; each must be a different type and issued to a different wave on the same SIMD. The seven types are:
     - Vector ALU
     - Vector memory operation
     - Scalar ALU or scalar load
     - Branch
     - Any two of 
         - Export
         - GDS (read/write/atomic) 
         - LDS (read/write/atomic)
     - Specials (nop, sleep, waitcnt, barrier, setprio, setvskip, halt)

Because the fastest instruction takes a SIMD four cycles to complete, and there are four SIMDs per CU, each CU can issue a vector ALU operation per cycle. Waves per SIMD is known as *occupancy*. Typically, engineers should aim for an occupancy of at least 3, preferably 4 or greater.

<a id="local-data-store"></a>  
## Local data store

When a shader uses LDS, all waves in a threadgroup must execute on the same CU. Although each CU has 64 KB of LDS, we prohibit allocating more than 32 KB per threadgroup. 

In the event that there is just one wave per threadgroup (<= 64 threads issued) and that group requires 32 KB of LDS, the CU is only able to run two waves concurrently, meaning that half the SIMDs are unused. This is a catastrophic performance issue. 

<a id="cheat-sheets"></a>  
## Cheat sheets

| Max occupancy per SIMD | Max instructions per clock | Max SGPRs<br />(align 8) | Max VGPRs<br />(align 4) | 
| ---------------------- | -------------------------- | ------------------------ | ---------- |
***1*** | ***1*** | 104 | 256 |
*2* | *2* | 104 | 128 |
3 | 3 | 104 | 84 |
4 | 4 | 104 | 64 |
5 | 5 | 96 | 48 |
6 | 5 | 80 | 40 |
7 | 5 | 72 | 36 |
8 | 5 | 64 | 32 |
9 | 5 | 56 | 28 |
10 | 5 | 48 | 24 |

**LDS per threadgroup (KB, aligned to 256 bytes)**

| Max occupancy per SIMD | Threadgroup<br />= 1 wave | Threadgroup<br />= 2 waves | Threadgroup<br />= 4 waves | 
| --------------| ------------------ | -------------------| ------------------- |
| ***1*** | 16 | 32 | - |
| *2* | 8 | 16 | 32 |
| 3 | 5.25 | 10.5 |	21.25 |
| 4 | 4 | 8 | 16 |
| 5 | 3 | 6.25 | 12.75 |
| 6 | 2.5 | 5.25 | 10.5 |
| 7 | 2.25 | 4.5 | 9 |
| 8 | 2 | 4 | 8 |
| 9 | 1.75 | 3.5 | 7 |
| 10 | 1.5 | 3 | 6.25 |

The maximum LDS allocation in bytes for each occupancy tipping point is given by:

```cpp
  floor(((65536 / (maxWavesPerSIMD * 4)) * ThreadsPerGroup) / 256) * 256
```

<a id="bank-conflicts"></a>  
## Bank conflicts

LDS is arranged into 32 banks of 2 KB each. Each bank has a 32-bit wide bus, providing a maximum bandwidth of 128 bytes per cycle per CU. An LDS instruction is split into two operations, one for the low 32 threads and one for the high 32. For conflicts, we only need to consider one of these 32-bit wide accesses.

Of the 16-bit address, the most significant 9 bits select the address within the bank, the next 5 bits select the bank, and the least significant 2 bits select the byte within the 32-bit wide address. (However, currently we only expose 32-bit access.)

A bank conflict is generated when:

 - Two or more threads in the same high or low 32 threads access the same bank.
 - Except in the case of reads, a bank conflict may be avoided only when all reads from the same bank access the same 32 bits, in which case the value is broadcast. 

In the case of a bank conflict, the memory operation will be N times slower, where N is the highest number of threads accessing the same bank. For example:

 - The worst case occurs when writing to LDS with a per thread stride of 32 floats/dwords. This causes every thread to access the same bank and results in a 32x slowdown.
 - With a stride of just 2 floats, half the threads will hit on the same bank, causing a 2x slowdown. 
 - Not all strides > 1 are bad however; for example, the following stride of three generates no conflicts:
     - The first 11 threads will access banks 0,3,6,9,12. . . 30
     - The second 11 threads will access banks 1,4,7,10,13. . .31 
     - The third 10 threads will access banks 2,5,8,11,14. . . 29

The advice is therefore to avoid writing to LDS with strides that are a power of 2.

There is no penalty if threads in the high 32 threads access the same banks as threads in the low 32 threads.

> 1. Greater than zero of course

<a id="summary"></a>  
## Summary

This paper provides a quick reference that you can use when optimizing for occupancy. While register allocation is relatively straight forward, effective LDS optimization is dependent not only on occupancy, but also on ensuring that waves do not generate bank conflicts.

<a id="related-articles"></a>  
## Related articles

 - [Xbox One GPU Overview](xbox-one-gpu-overview.md)  
 - [Xbox One GPU Compute Units](./xbox-one-gpu-compute-units.md)  

