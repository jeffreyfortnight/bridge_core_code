---
author: aablackm
title: "Analyzing memory usage and performance (contents)"
description: "Describes the variety of features and capture types in PIX to help you diagnose issues that are related to memory usage and performance."
kindex:
- PIX, pixmemory
- PIX, Memory Usage
- PIX, Memory Performance
- PIX, Memory Usage and Performance
- Memory Usage and Performance (PIX)
ms.author: stevenpr
ms.topic: article
edited: '09/22/2020'
ms.date: '08/01/2022'
permissioned-type: private
---

# Analyzing memory usage and performance

PIX includes a variety of features and capture types to help you diagnose issues that are related to memory usage and performance. The feature or capture that you use depends on the problem that you're trying to solve.

[System Monitor](./pix.md) graphs various memory-related counters in real time. For example, use these counters to quickly determine how much memory is currently available and how much memory has been allocated by the system versus your title. To view the available memory counters, expand the **Title Memory** section (shown in the following screenshot) and the **Tooling Memory** section in the **Counters** list.

![Screenshot of System Monitor memory with Title Memory expanded in the Counters list](pix-sysmon-memory.png)   

Timing Captures include options to [record information on the memory allocations and frees](./pix.md) that are made while the capture is running. This memory data is used to compute a set of memory-related counters that can be graphed in the **Metrics View**, to build an allocation stack tree in the **Range Details** view and to display a graph of title memory used in the **Timeline**. The combination of the memory counters, the allocation tree, and the title memory-used lane can help you analyze your title's memory usage and to find memory leaks.

![Screenshot of the Allocation Stack Tree in Range Details](pix-timing-capture-memory-allocation-tree.png)

Use [Instruction Trace Captures](./pix.md) to help you understand how efficiently your title is using the L1 and L2 memory caches. PIX shows statistics that describe the functions that incur the most cache misses by running all memory loads and stores through a cache simulation. In addition, information is provided to describe the functions that touched each cache line and the data types that were allocated in each line as shown in the following screenshot.

![Screenshot of Instruction Trace Captures in Byte Access Map](pix-itrace-byte-map.png)

## In this section

[System Monitor](./pix.md)

Describes how to view memory-related counters in real time, such as the total memory that's available and the memory that's used by category.

[Analyzing memory usage and performance in Timing Captures](./pix.md)

Describes how to find memory leaks or unintended allocations by using PIX Timing Captures.

[Analyzing D3D API object usage in Timing Captures](./pix.md)

Describes how analyze a title's use of D3D API objects using PIX Timing Captures.

[PIX custom memory allocators](./pix.md)

Describes how to instrument your custom memory allocation routines so that their allocations and frees appear in PIX Timing Captures.

[Instruction Trace Captures](./pix.md)

Describes how the memory performance features in Instruction Trace Captures give you a detailed picture of how efficiently your title is using the system's memory caches.

## See also

[PIX](../tools\tools-console\pix\gpu/pix-gpu-resources.md)


