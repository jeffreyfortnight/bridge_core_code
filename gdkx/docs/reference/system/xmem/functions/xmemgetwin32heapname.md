---
author: dannych
title: "XMemGetWin32HeapName"
description: "XMemGetWin32HeapName API documentation"
kindex: XMemGetWin32HeapName
ms.author: mikester
ms.topic: reference
edited: 00/00/0000
ms.date: '08/01/2022'
permissioned-type: private
---

# XMemGetWin32HeapName  

Retrieves the name of a Win32 heap

## Syntax  

```cpp
BOOL XMemGetWin32HeapName(
  HANDLE Heap,
  PSTR Buffer,
  SIZE_T SizeOfBuffer,
  PSIZE_T ReturnLength
)
```

### Parameters  

*Heap* &nbsp;&nbsp;\_In\_  
Type: HANDLE  

Heap Handle

*Buffer* &nbsp;&nbsp;\_Out\_  
Type: PCSTR  

Buffer to return the heap name in

*SizeOfBuffer* &nbsp;&nbsp;\_In\_  
Type: SIZE_T  

Size in bytes of Buffer

*ReturnLength* &nbsp;&nbsp;\_Out\_opt\_  
Type: PSIZE_T  

Number of bytes returned including the NULL terminator

### Return value
Type: BOOL
  
On success XMemGetWin32HeapName returns TRUE. If the function fails, the return value is FALSE.  To get extended error information, call <a href="https://msdn.microsoft.com/library/windows/desktop/ms679360(v=vs.85).aspx">GetLastError</a>.  

## Remarks  

The heap name is limited to 8 characters not including the NULL terminator.  XMemGetWin32HeapName will always NULL terminate the supplied buffer upon success.  To ensure the full name is retrieved, supply a buffer that is at least 9 bytes.

## Requirements
  
**Header:** xmem.h  
  
**Library:** xmem.lib  
  
**Supported platforms:** Xbox One family consoles and Xbox Series consoles  

## See also  

[xmem members](../reference\system\xmem/xmem_members.md)  

