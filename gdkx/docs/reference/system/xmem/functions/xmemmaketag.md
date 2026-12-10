---
author: M-Stahl
title: "XMemMakeTag"
description: "Creates a 24-bit tag based on a four-character code."
kindex: XMemMakeTag
ms.author: mikester
ms.topic: reference
edited: '08/28/2020'
ms.date: '08/01/2022'
permissioned-type: private
---

# XMemMakeTag
  
Creates a 24-bit tag based on a four-character code.  
  
<a id="syntaxSection"></a>
  
## Syntax
  
```cpp
ULONGLONG XMemMakeTag(  
         UINT32 Tag  
)  
```  
  
<a id="parametersSection"></a>
  
### Parameters
  
*Tag* &nbsp;&nbsp;\_In\_  
Type: UINT32  
  
The four-character code used to create the 24-bit tag. The code supports lowercase and uppercase letters (a-z and A-Z), digits (0-9), and the dollar symbol ($). An invalid character input is read back as an asterisk (*).  
  
<a id="retvalSection"></a>
  
### Return value
  
Type: ULONGLONG  
  
24-bit tag code, placed in the upper 24 bits of a 64-bit ULONGLONG.  
  
<a id="remarksSection"></a>
  
## Remarks
  
This function is a helper function that you can use to incorporate an optional 4-character tag, using a bitwise-OR combination, into the `XMemFlags` parameter for the [XMemAllocatePhysicalPages](./xmemalloc.md) and [XMemVirtualAlloc](./xmemvirtualalloc.md) functions. The optional 4-character tag is applied to the range of pages identified by these functions. You can retrieve that tag as part of the `XMemFlags` member in the [XMEM_BASIC_INFORMATION](../structs/xmem_basic_information.md) structure, returned by [XMemVirtualQuery](./xmemvirtualquery.md). For more information about working with the memory manager, see [Working with the Microsoft GDK Game OS memory manager](../features\console\memory/system-memory-working.md).  
  
<a id="requirementsSection"></a>
  
## Requirements
  
**Header:** xmem.h  
  
**Library:** xmem.lib  
  
**Supported platforms:** Xbox One family consoles and Xbox Series consoles  
  
<a id="seealsoSection"></a>
  
## See also
  
[Memory](../features\console\memory/system-memory-overview.md)  
[XMem](../reference\system\xmem/xmem_members.md)  
  


