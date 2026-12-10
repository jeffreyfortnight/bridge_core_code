---
author: aablackm
title: "Analyzing CPU performance (contents)"
description: "Describes the features and capture types in PIX to help you solve CPU performance issues."
kindex:
- PIX, pixcpu
- PIX, CPU Performance
- CPU Performance (PIX)
ms.author: stevenpr
ms.topic: article
edited: '08/29/2019'
ms.date: '08/01/2022'
permissioned-type: private
---

# Analyzing CPU performance

PIX includes several features and capture types for helping you solve CPU performance issues. The capture type or feature you use depends on the problem you're trying to solve.

The built-in counters provided by [System Monitor](./pix.md) include CPU-related counters, such as CPU Busy %. These counters give you a high-level picture of what's happening on the CPUs system-wide.

[Timing Captures](./new-timing-captures.md) help you see when individual pieces of CPU and GPU work are occurring for each frame. For example, use Timing Captures to understand dependencies between GPU and CPU work, see how fully you're loading the CPU cores, and view when context switches occur. By default, Timing Captures display and analyze data corresponding to the instrumentation you provided using the [PIX APIs](../../../reference/tools/pix3/pix3_members.md).  Timing Captures can also be configured to collect and analyze data from the system, such as CPU samples, memory allocations, file accesses and counter data.

[Instruction Trace Captures](./pix.md) help you understand how efficiently your title is making use of the L1 and L2 memory caches. PIX displays statistics that describe which functions incur the most cache misses by running all memory loads and stores through a cache simulation. Information describing which functions touched each cache line, and the data types that were allocated in each line, are also provided.

Before using any of the CPU capture types, you'll want to configure PIX so that it can access the Program Database (PDB) files for both your title's binaries and the binaries for the Game OS itself as described in [Configuring PIX to access PDBs for CPU captures](./pix.md).

## In this section

[System Monitor](./pix.md)  

Describes how to monitor CPU-related counters, such as CPU Busy % for each core.

[Timing Captures](./new-timing-captures.md)  

Describes how to visualize how work is distributed across CPU cores, the latency between graphics work being submitted by the CPU and executed by the GPU, and how GPU rendering workloads are overlapping with async compute.

[The Timing Capture Metrics View](./pix.md)  

Describes the Metrics View in Timing Captures.  The Metrics View is a graphical tool that helps you analyze large volumes of data to quickly find areas of interest as they relate to performance, such as outliers in frame time or correlations between different portions of your title.

[Timing Capture Comparison Features](./pix.md)  

Describes the features in Timing Captures used to performance a statistical comparison between two regions of time.

[Opening programmatic Timing Captures](./open-offline-timing-captures.md)  

Describes how to convert captures taken with [PIXBeginCapture](../../../reference/tools/pix3/functions/pixbegincapture.md) so they can be viewed in PIX.

[Converting previous versions of Timing Captures](./pix.md)  

Describes how to convert Timing Captures taken with previous versions of PIX so they can be opened with the most recent version.

[Converting etl files to Timing Captures](./pix.md)  

Describes how to convert etl files to Timing Captures so they can be viewed in PIX.

[Analyzing stalls and context switches](./pix.md)  

Describes how to analyze CPU stalls and context switches using Timing Captures.

[Analyzing CPU samples](./pix.md)  

Describes how to analyze CPU samples in Timing Captures.

[Analyzing the critical path for a PIX event using Timing Captures](./pix.md)  

Describes how to analyze the critical path for a PIX event using Timing Captures.

[Instruction Trace Captures](./pix.md)  

Describes how to trace all CPU instructions for a given function or globally for a specified number of instructions. Instruction trace data enables low-level performance optimizations, such as tuning your title to make optimal use of the system's memory caches.

## Reference API documentation

- [Pix3 (API contents)](../../../reference/tools/pix3/pix3_members.md)
  - Functions
    - [PIXBeginCapture](../../../reference/tools/pix3/functions/pixbegincapture.md)
## See also
[PIX](../tools\tools-console\pix\gpu/pix-gpu-resources.md)


