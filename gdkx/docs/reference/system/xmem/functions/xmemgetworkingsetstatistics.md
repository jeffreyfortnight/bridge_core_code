---
author: M-Stahl
title: "XMemGetWorkingSetStatistics"
description: "Provides details of the exact usage of the memory in a title process."
kindex: XMemGetWorkingSetStatistics
ms.author: dannych
ms.topic: reference
edited: '08/28/2020'
quality: good
ms.date: '08/01/2022'
permissioned-type: private
---

# XMemGetWorkingSetStatistics
  
Provides details of the exact usage of the memory in a title process.  
  
<a id="syntaxSection"></a>
  
## Syntax
  
```cpp
WINAPI
XMemGetWorkingSetStatistics(
  _In_ DWORD WorkingSetFlags,
  _Out_ PXMEM_WORKING_SET_STATISTICS Statistics
  );
```  
  
<a id="parametersSection"></a>
  
### Parameters
  
*WorkingSetFlags* &nbsp;&nbsp;\_In\_  
Type: DWORD  
  
A bitwise-OR combination of flags that represent the partitions included in the usage statistics.  
  
| Flag | Description |  
| ---- | ----------- |  
| XMEM_WORKING_SET_TITLE | Title partition |  
| XMEM_WORKING_SET_TOOLS | Tools partition |  
| XMEM_WORKING_SET_STACK | Thread stack |  
| XMEM_WORKING_SET_KERNEL_POOL | Kernel pool |
| XMEM_WORKING_SET_CPU_PTE | CPU page table size |
| XMEM_WORKING_SET_ALL | All<br/>This flag represents a bitwise-OR combination of XMEM_WORKING_SET_TITLE, XMEM_WORKING_SET_TOOLS, XMEM_WORKING_SET_STACK,  XMEM_WORKING_SET_KERNEL_POOL, and XMEM_WORKING_SET_CPU_PTE |  
  
*Statistics* &nbsp;&nbsp;\_Out\_  
Type: PXMEM_WORKING_SET_STATISTICS  
  
The address of an [XMEM_WORKING_SET_STATISTICS](../structs/xmem_working_set_statistics.md) structure to receive memory usage information.  
  
<a id="retvalSection"></a>
  
### Return value
  
Type: BOOL  
  
Returns `TRUE` if successful; otherwise, returns `FALSE`. To get extended error information, call <a href="https://msdn.microsoft.com/library/windows/desktop/ms679360(v=vs.85).aspx">GetLastError</a>.  
  
<a id="remarksSection"></a>
  
## Remarks
  
This function retrieves statistics about memory utilization, depending on the flags specified in `WorkingSetFlags`, as an `XMEM_WORKING_SET_STATISTICS` structure. The structure provides information about the total size & usage of memory configured for the title process. For more information about configuring memory for your title, see [Configuring memory for your title and dev kit](../features\console\memory/system-memory-tooling.md).
<br/><br/>
> [!NOTE]
> XMemGetWorkingSetStatistics is intended as a diagnostics function and, in general, provides no performance guarentees about the running time required to retrieve the requested data.  The only exception to this policy is for XMEM_WORKING_SET_TITLE which is specifically designed to be usable in performance sensitive scenarios.
  
<a id="requirementsSection"></a>
  
## Requirements  
  
**Header:** xmem.h  
  
**Library:** xmem.lib  
  
**Supported platforms:** Xbox One family consoles and Xbox Series consoles  
  
<a id="seealsoSection"></a>
  
## See also
  
[Memory](../features\console\memory/system-memory-overview.md)  
[XMEM_WORKING_SET_STATISTICS](../structs/xmem_working_set_statistics.md)  
[XMem](../reference\system\xmem/xmem_members.md)  
  


