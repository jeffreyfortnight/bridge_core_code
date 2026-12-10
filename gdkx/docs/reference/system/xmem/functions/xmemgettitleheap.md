---
author: M-Stahl
title: "XMemGetTitleHeap"
description: "Returns a pointer to the title heap."
kindex: XMemGetTitleHeap
ms.author: mikester
ms.topic: reference
edited: 06/04/2020
ms.date: '08/01/2022'
permissioned-type: private
---

# XMemGetTitleHeap
  
Returns a pointer to the title heap.  
  
<a id="syntaxSection"></a>
  
## Syntax
  
```cpp
PVOID XMemGetTitleHeap(  
)  
```  
  
<a id="parametersSection"></a>
  
### Parameters
  
None.  
  
<a id="retvalSection"></a>
  
### Return value
  
Type: PVOID  
  
A pointer to the title heap, if successful; otherwise, `NULL` if no heap memory is allocated.  
  
<a id="remarksSection"></a>
  
## Remarks
  
This function returns the pointer to the title heap previously allocated from the title partition by calling `HeapAlloc`. If your title hasn't allocated memory from the title heap, this function returns `NULL`. For more information about the title partition and title heap memory, see [Memory](../features\console\memory/system-memory-overview.md).
  
<a id="requirementsSection"></a>
  
## Requirements
  
**Header:** xmem.h  
  
**Library:** xmem.lib  
  
**Supported platforms:** Xbox One family consoles and Xbox Series consoles  
  
<a id="seealsoSection"></a>
  
## See also
  
[Diagnostics and memory tracking](../features\console\memory/system-memory-diagnostics.md)  
[XMem](../reference\system\xmem/xmem_members.md)  
  


