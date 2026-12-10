---
author: M-Stahl
title: "XMEM_TRANSFER_TYPE"
description: "Indicates where to transfer memory to and from."
kindex: XMEM_TRANSFER_TYPE
ms.author: mikester
ms.topic: reference
edited: '08/28/2020'
ms.date: '08/01/2022'
permissioned-type: private
---

# XMEM_TRANSFER_TYPE
  
Indicates where to transfer memory to and from.  
  
<a id="syntaxSection"></a>
  
## Syntax
  
```cpp
typedef enum _XMEM_TRANSFER_TYPE  
{  
    XMemTransferTitleToSystem,  
    XMemTransferToolsToSystem,  
    XMemTransferToolsToTitle  
} XMEM_TRANSFER_TYPE  
```  
  
<a id="constantsSection"></a>
  
## Constants
  
| Constant | Description |  
| --- | --- |  
| `XMemTransferTitleToSystem` | Transfer memory from the title partition to the system partition. |  
| `XMemTransferToolsToSystem` | Transfer memory from the tools partition to the system partition |  
| `XMemTransferToolsToTitle` | Transfer memory from the tools partition to the title partition |  
  
<a id="remarksSection"></a>
  
## Remarks
  
This enumeration is used when invoking [XMemTransferMemory](../functions/xmemtransfermemory.md), to indicate the source and destination memory partitions for the transfer. The memory is transferred using 2-MB pages, with the requested size rounded up to the next 2-MB page boundary. Memory transferred to the system partition increases the size of the kernel pool.  
  
On configurations with multiple memory bandwidths, memory transferred to the system partition is always standard bandwidth memory and memory transferred to the title partition is always GPU optimal bandwidth memory.  
  
<a id="requirementsSection"></a>
  
## Requirements
  
**Header:** xmem.h  
  
**Supported Platforms**: Xbox One family consoles and Xbox Series consoles  
  
<a id="seealsoSection"></a>
  
## See also
  
[Memory](../features\console\memory/system-memory-overview.md)  
[XMem](../reference\system\xmem/xmem_members.md)  
  


