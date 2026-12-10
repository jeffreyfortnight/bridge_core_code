---
author: M-Stahl
title: "XMEM_WORKING_SET_STATISTICS"
description: "Contains details of the exact usage of the memory in a game title process."
kindex: XMEM_WORKING_SET_STATISTICS
ms.author: dannych
ms.topic: reference
edited: 06/04/2020
ms.date: '08/01/2022'
permissioned-type: private
---

# XMEM_WORKING_SET_STATISTICS
  
Contains details of the exact usage of the memory in a game title process.  
  
<a id="syntaxSection"></a>
  
## Syntax
  
```cpp
typedef struct _XMEM_WORKING_SET_STATISTICS {
  SIZE_T GameLimit;
  SIZE_T GameUsed;
  SIZE_T ToolsLimit;
  SIZE_T ToolsUsed;
  UINT32 StackUsed;
  UINT32 GameAllocatedPhysicalPageCount;
  SIZE_T GpuOptimalBandwidthLimit;
  SIZE_T GpuOptimalBandwidthUsed;
  SIZE_T ToolsGpuOptimalBandwidthLimit;
  SIZE_T ToolsGpuOptimalBandwidthUsed;
  UINT32 KernelPoolUsed;
  UINT32 KernelPoolLimit;
  UINT32 DirectStorageUsed;
  UINT32 FramePreserveBufferSize;
  SIZE_T GameUsedPeak;
  UINT32 GpuPageTableSize;
  UINT32 CpuPageTableSize;
  SIZE_T reserved1[2];
} XMEM_WORKING_SET_STATISTICS, *PXMEM_WORKING_SET_STATISTICS;
```
  
<a id="membersSection"></a>
  
### Members
  
*GameLimit*  
Type: SIZE_T  
  
The total title memory size, in bytes.  
  
*GameUsed*  
Type: SIZE_T  
  
The total title memory usage, in bytes.  
  
*ToolsLimit*  
Type: SIZE_T  
  
The tooling memory size, in bytes.  
  
*ToolsUsed*  
Type: SIZE_T  
  
The tooling memory usage, in bytes.  
  
*StackUsed*  
Type: UINT32  
  
The stack memory usage, in bytes.  
  
*GameAllocatedPhysicalPageCount*  
Type: UINT32  
  
The number of physical pages current allocated through XMemAllocatePhysicalPages.  Each page is 64KB.
  
*GpuOptimalBandwidthLimit*  
Type: SIZE_T  
  
The total GPU optimal bandwidth title memory size, in bytes.  
  
*GpuOptimalBandwidthUsed*  
Type: SIZE_T  
  
The GPU optimal bandwidth title memory usage, in bytes.  
  
*ToolsGpuOptimalBandwidthLimit*  
Type: SIZE_T  
  
The total GPU optimal bandwidth tooling memory size, in bytes.  
  
*ToolsGpuOptimalBandwidthUsed*  
Type: SIZE_T  
  
The GPU optimal bandwidth tooling memory usage, in bytes.  

*KernelPoolUsed*  
Type: UINT32  
  
The current amount of kernel pool in use.  

*KernelPoolLimit*  
Type: UINT32  
  
The current quota limit for title kernel pool usage.

*DirectStorageUsed*  
Type: UINT32  

The total memory used by Direct Storage, in bytes.

*FramePreserveBufferSize*  
Type: UINT32  

TBD  

*GameUsedPeak*  
Type: SIZE_T  

Peak amount of memory used by the title, in bytes.  

*GpuPageTableSize*  
Type: UINT32  

TBD  

*CpuPageTableSize*  
Type: UINT32  

TBD  

*reserved1*  
Type: SIZE_T[2]  

Reserved for future use.  


<a id="remarksSection"></a>
  
## Remarks
  
This structure is used by [XMemGetWorkingSetStatistics](../functions/xmemgetworkingsetstatistics.md) to retrieve details of the exact usage of the memory in a game title process. The structure provides information about title memory, tooling memory, and stack memory. For more information about the various kinds of memory available to your title, see [Memory](../features\console\memory/system-memory-overview.md).  
  
It also includes details about the GPU optimal bandwidth title and tooling memory used by your title. For more information about GPU optimal bandwidth memory, see [Configuring memory for your title and dev kit](../features\console\memory/system-memory-tooling.md).  
  
<a id="requirementsSection"></a>
  
## Requirements
  
**Header:** xmem.h  
  
**Supported platforms:** Xbox One family consoles and Xbox Series consoles  
  
<a id="seealsoSection"></a>
  
## See also
  
[XMemGetWorkingSetStatistics](../functions/xmemgetworkingsetstatistics.md)  
[XMem](../reference\system\xmem/xmem_members.md)  
  


