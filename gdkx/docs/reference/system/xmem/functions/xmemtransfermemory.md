---
author: M-Stahl
title: "XMemTransferMemory"
description: "Transfers memory between partitions."
kindex: XMemTransferMemory
ms.author: mikester
ms.topic: reference
edited: '08/28/2020'
ms.date: '08/01/2022'
permissioned-type: private
---

# XMemTransferMemory
  
Transfers memory between partitions.  
  
<a id="syntaxSection"></a>
  
## Syntax
  
```cpp
BOOL XMemTransferMemory(  
         XMEM_TRANSFER_TYPE TransferType,  
         SIZE_T TransferSize  
)  
```  
  
<a id="parametersSection"></a>
  
### Parameters
  
*TransferType* &nbsp;&nbsp;\_In\_  
Type: [XMEM_TRANSFER_TYPE](../enums/xmem_transfer_type.md)  
  
Specifies the source and destination partitions for the memory to be transferred.  
  
*TransferSize* &nbsp;&nbsp;\_In\_  
Type: SIZE_T  
  
The amount of memory to transfer between partitions, in byte. The value is rounded up to the next 2-MB boundary. If this value is set to zero, no memory is transferred.  
  
<a id="retvalSection"></a>
  
### Return value
  
Type: BOOL  
  
Returns `TRUE` if the memory was successfully transferred between partitions or if `TransferSize` was set to zero; otherwise, `FALSE`. To get extended error information, call <a href="https://msdn.microsoft.com/library/windows/desktop/ms679360(v=vs.85).aspx">GetLastError</a>.  
  
<a id="remarksSection"></a>
  
## Remarks
  
This function transfers memory, in 2-MB pages, between partitions. If `TransferSize` is set to a value greater than zero, the value is rounded up to the next 2-MB boundary. If the value is set to zero, no memory is transferred and the function returns `TRUE`.  
 
When using the Advanced memory mode for either the Xbox Series X console family or the Xbox Series X&#124;S console family in AnacondaProfiling mode, the following additional constraints apply:  
  
- `XMemTransferToolsToTitle` transfers only GPU Optimal Bandwidth memory.  This functionality is similar to the `ExtraTitleMemory` option in the Configuration (xbconfig.exe) tool included with the Xbox Tools Framework (XTF). For more information, see [Confirguration (xbconfig.exe)](../tools\tools-console\commandlinetools/xbconfig.md).  
- `XMemTransferToolsToSystem` and `XMemTransferTitleToSystem` transfers only Standard Bandwidth memory.  

When using Lockhart Profiling Mode `XMemTransferToolsToTitle` is not supported. 

For more information about console family memory configurations, see [Configuring memory for your title and dev kit](../features\console\memory/system-memory-tooling.md).  

> [!NOTE]
> Memory transferred to the system is persisted across calls to [XLaunchNewGame](../../xgame/functions/xlaunchnewgame.md). 
  
<a id="requirementsSection"></a>
  
## Requirements
  
**Header:** xmem.h  
  
**Library:** xmem.lib  
  
**Supported Platforms**: Xbox One family consoles and Xbox Series consoles  
  
<a id="syntaxSection"></a>
  
## See also
  
[Memory](../features\console\memory/system-memory-overview.md)  
[XMem](../reference\system\xmem/xmem_members.md)  
  


